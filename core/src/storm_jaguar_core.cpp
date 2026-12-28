#include "storm_jaguar_core.h"
#include "storm_internal.hpp"
#include "storm_multiplayer.hpp"
#include "StormAudioStereoPanorama.hpp"

extern "C" {
#include "libretro.h"
#include "rc_hash.h"
#include "rc_consoles.h"
#include "rc_api_user.h"
#include "rc_api_runtime.h"
}

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
using DynLib = HMODULE;
static DynLib storm_dlopen(const char* name) {
    if (!name || !name[0]) return nullptr;
    int wlen = MultiByteToWideChar(CP_UTF8, 0, name, -1, nullptr, 0);
    if (wlen <= 0) return nullptr;
    std::wstring wp(static_cast<size_t>(wlen), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, name, -1, &wp[0], wlen);
    if (!wp.empty() && wp.back() == L'\0') wp.pop_back();
    if (DynLib h = LoadLibraryW(wp.c_str())) return h;
    HMODULE self = nullptr;
    if (GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(&storm_dlopen),
            &self) && self) {
        wchar_t mod_path[MAX_PATH] = {};
        DWORD n = GetModuleFileNameW(self, mod_path, MAX_PATH);
        if (n > 0 && n < MAX_PATH) {
            std::wstring full(mod_path, n);
            size_t slash = full.find_last_of(L"\\/");
            if (slash != std::wstring::npos) {
                full.resize(slash + 1);
                full += wp;
                if (DynLib h = LoadLibraryExW(full.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH)) return h;
                if (DynLib h = LoadLibraryW(full.c_str())) return h;
            }
        }
    }
    return nullptr;
}
static void* storm_dlsym(DynLib h, const char* sym) {
    return h ? reinterpret_cast<void*>(GetProcAddress(h, sym)) : nullptr;
}
static void storm_dlclose(DynLib h) {
    if (h) FreeLibrary(h);
}
#else
#include <dlfcn.h>
using DynLib = void*;
static DynLib storm_dlopen(const char* name) { return name ? dlopen(name, RTLD_NOW | RTLD_LOCAL) : nullptr; }
static void* storm_dlsym(DynLib h, const char* sym) { return h ? dlsym(h, sym) : nullptr; }
static void storm_dlclose(DynLib h) { if (h) dlclose(h); }
#endif

namespace {

enum JaguarBackend {
    BACKEND_NONE  = 0,
    BACKEND_VJ    = 1, /* Virtual Jaguar (Atari Jaguar, Jaguar CD, Cojag) */
    BACKEND_HANDY = 2, /* Handy (Atari Lynx) */
};

struct LibretroApi {
    DynLib handle = nullptr;
    void (*retro_init)(void) = nullptr;
    void (*retro_deinit)(void) = nullptr;
    void (*retro_reset)(void) = nullptr;
    void (*retro_run)(void) = nullptr;
    bool (*retro_load_game)(const struct retro_game_info*) = nullptr;
    void (*retro_unload_game)(void) = nullptr;
    void (*retro_get_system_av_info)(struct retro_system_av_info*) = nullptr;
    size_t (*retro_serialize_size)(void) = nullptr;
    bool (*retro_serialize)(void*, size_t) = nullptr;
    bool (*retro_unserialize)(const void*, size_t) = nullptr;
    void* (*retro_get_memory_data)(unsigned) = nullptr;
    size_t (*retro_get_memory_size)(unsigned) = nullptr;
    void (*retro_set_environment)(retro_environment_t) = nullptr;
    void (*retro_set_video_refresh)(retro_video_refresh_t) = nullptr;
    void (*retro_set_audio_sample)(retro_audio_sample_t) = nullptr;
    void (*retro_set_audio_sample_batch)(retro_audio_sample_batch_t) = nullptr;
    void (*retro_set_input_poll)(retro_input_poll_t) = nullptr;
    void (*retro_set_input_state)(retro_input_state_t) = nullptr;
    void (*retro_set_controller_port_device)(unsigned, unsigned) = nullptr;
    void (*retro_cheat_reset)(void) = nullptr;
    void (*retro_cheat_set)(unsigned, bool, const char*) = nullptr;
    void (*vj_storm_set_keypad)(int, uint16_t) = nullptr;
    void (*vj_storm_set_lightgun)(float, float, int, int) = nullptr;

    bool load(const char* lib_name) {
        close();
        handle = storm_dlopen(lib_name);
        if (!handle) return false;
        retro_init = reinterpret_cast<decltype(retro_init)>(storm_dlsym(handle, "retro_init"));
        retro_deinit = reinterpret_cast<decltype(retro_deinit)>(storm_dlsym(handle, "retro_deinit"));
        retro_reset = reinterpret_cast<decltype(retro_reset)>(storm_dlsym(handle, "retro_reset"));
        retro_run = reinterpret_cast<decltype(retro_run)>(storm_dlsym(handle, "retro_run"));
        retro_load_game = reinterpret_cast<decltype(retro_load_game)>(storm_dlsym(handle, "retro_load_game"));
        retro_unload_game = reinterpret_cast<decltype(retro_unload_game)>(storm_dlsym(handle, "retro_unload_game"));
        retro_get_system_av_info = reinterpret_cast<decltype(retro_get_system_av_info)>(storm_dlsym(handle, "retro_get_system_av_info"));
        retro_serialize_size = reinterpret_cast<decltype(retro_serialize_size)>(storm_dlsym(handle, "retro_serialize_size"));
        retro_serialize = reinterpret_cast<decltype(retro_serialize)>(storm_dlsym(handle, "retro_serialize"));
        retro_unserialize = reinterpret_cast<decltype(retro_unserialize)>(storm_dlsym(handle, "retro_unserialize"));
        retro_get_memory_data = reinterpret_cast<decltype(retro_get_memory_data)>(storm_dlsym(handle, "retro_get_memory_data"));
        retro_get_memory_size = reinterpret_cast<decltype(retro_get_memory_size)>(storm_dlsym(handle, "retro_get_memory_size"));
        retro_set_environment = reinterpret_cast<decltype(retro_set_environment)>(storm_dlsym(handle, "retro_set_environment"));
        retro_set_video_refresh = reinterpret_cast<decltype(retro_set_video_refresh)>(storm_dlsym(handle, "retro_set_video_refresh"));
        retro_set_audio_sample = reinterpret_cast<decltype(retro_set_audio_sample)>(storm_dlsym(handle, "retro_set_audio_sample"));
        retro_set_audio_sample_batch = reinterpret_cast<decltype(retro_set_audio_sample_batch)>(storm_dlsym(handle, "retro_set_audio_sample_batch"));
        retro_set_input_poll = reinterpret_cast<decltype(retro_set_input_poll)>(storm_dlsym(handle, "retro_set_input_poll"));
        retro_set_input_state = reinterpret_cast<decltype(retro_set_input_state)>(storm_dlsym(handle, "retro_set_input_state"));
        retro_set_controller_port_device = reinterpret_cast<decltype(retro_set_controller_port_device)>(storm_dlsym(handle, "retro_set_controller_port_device"));
        retro_cheat_reset = reinterpret_cast<decltype(retro_cheat_reset)>(storm_dlsym(handle, "retro_cheat_reset"));
        retro_cheat_set = reinterpret_cast<decltype(retro_cheat_set)>(storm_dlsym(handle, "retro_cheat_set"));
        vj_storm_set_keypad = reinterpret_cast<decltype(vj_storm_set_keypad)>(storm_dlsym(handle, "vj_storm_set_keypad"));
        vj_storm_set_lightgun = reinterpret_cast<decltype(vj_storm_set_lightgun)>(storm_dlsym(handle, "vj_storm_set_lightgun"));
        return retro_init && retro_run && retro_load_game && retro_set_environment &&
               retro_set_video_refresh && retro_set_input_poll && retro_set_input_state;
    }

    void close() {
        if (handle) {
            storm_dlclose(handle);
        }
        *this = LibretroApi{};
    }
};

static std::string to_lower_str(const char* s) {
    std::string out = s ? s : "";
    for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

static std::string to_lower_ext(const char* path) {
    std::string s = to_lower_str(path);
    auto dot = s.rfind('.');
    return dot == std::string::npos ? std::string() : s.substr(dot);
}

static bool read_file_bytes(const char* path, std::vector<uint8_t>& out) {
    if (!path || !path[0]) return false;
#ifdef _WIN32
    int wlen = MultiByteToWideChar(CP_UTF8, 0, path, -1, nullptr, 0);
    FILE* f = nullptr;
    if (wlen > 0) {
        std::wstring wp(static_cast<size_t>(wlen), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, path, -1, &wp[0], wlen);
        f = _wfopen(wp.c_str(), L"rb");
    }
    if (!f) f = std::fopen(path, "rb");
#else
    FILE* f = std::fopen(path, "rb");
#endif
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    if (sz <= 0) {
        std::fclose(f);
        return false;
    }
    std::fseek(f, 0, SEEK_SET);
    out.resize(static_cast<size_t>(sz));
    size_t got = std::fread(out.data(), 1, out.size(), f);
    std::fclose(f);
    out.resize(got);
    return got > 0;
}

static bool write_file_bytes(const char* path, const void* data, size_t size) {
    if (!path || !path[0] || !data) return false;
#ifdef _WIN32
    int wlen = MultiByteToWideChar(CP_UTF8, 0, path, -1, nullptr, 0);
    FILE* f = nullptr;
    if (wlen > 0) {
        std::wstring wp(static_cast<size_t>(wlen), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, path, -1, &wp[0], wlen);
        f = _wfopen(wp.c_str(), L"wb");
    }
    if (!f) f = std::fopen(path, "wb");
#else
    FILE* f = std::fopen(path, "wb");
#endif
    if (!f) return false;
    size_t wr = std::fwrite(data, 1, size, f);
    std::fclose(f);
    return wr == size;
}

static int detect_platform_and_backend(const char* name, const uint8_t* data, size_t size, int& out_backend) {
    std::string ext = to_lower_ext(name);
    std::string low = to_lower_str(name);
    if (ext == ".lnx" || ext == ".lyx" || ext == ".o") {
        out_backend = BACKEND_HANDY;
        return 4;
    }
    if (size >= 4 && data && std::memcmp(data, "LYNX", 4) == 0) {
        out_backend = BACKEND_HANDY;
        return 4;
    }
    if (ext == ".cdi" || ext == ".chd" || ext == ".cue" || ext == ".iso" || ext == ".ccd" || ext == ".img" || ext == ".mds" || ext == ".mdf" || ext == ".m3u") {
        out_backend = BACKEND_VJ;
        return 2;
    }
    if (low.find("cojag") != std::string::npos) {
        out_backend = BACKEND_VJ;
        return 3;
    }
    out_backend = BACKEND_VJ;
    return 1;
}

static int ra_console_for_platform(int platform) {
    switch (platform) {
        case 2: return RC_CONSOLE_ATARI_JAGUAR_CD;
        case 4: return RC_CONSOLE_ATARI_LYNX;
        default: return RC_CONSOLE_ATARI_JAGUAR;
    }
}

static std::string dir_of(const std::string& p) {
    auto slash = p.find_last_of("/\\");
    return slash == std::string::npos ? std::string(".") : p.substr(0, slash);
}

static std::string base_name_of(const std::string& p) {
    auto slash = p.find_last_of("/\\");
    return slash == std::string::npos ? p : p.substr(slash + 1);
}

} // namespace

struct StormJaguarContext {
    mutable std::recursive_mutex mtx;
    StormJaguarConfig cfg{};
    StormJaguarAudioConfig audio_cfg{};
    StormJaguarRomInfo rom_info{};
    std::vector<uint8_t> rom_bytes;
    std::string rom_path;
    std::string system_dir;
    std::string save_dir;
    char ra_hash[33] = {};
    int backend = BACKEND_NONE;
    bool loaded = false;
    bool sram_dirty = false;
    bool hardcore = false;
    LibretroApi api;
    int pixel_format = RETRO_PIXEL_FORMAT_0RGB1555;
    int video_w = 320;
    int video_h = 240;
    float video_fps = 60.0f;
    double sample_rate = 48000.0;
    std::vector<uint32_t> frame_rgba;
    std::vector<uint32_t> upscale_scratch;
    std::vector<uint8_t> rewind_scratch;
    int upscale_scale = 1;
    int upscale_mode = STORM_UPSCALE_NONE;
    int cpu_overclock_pct = 100;
    int frame_skip = 0;
    int opt_profile = STORM_OPT_BALANCED;
    int compiler_enabled = 1;
    int compiler_mode = STORM_COMPILER_AUTO;
    float ff_mult = 1.0f;
    uint32_t keys[4] = {};
    uint16_t keypad_masks[2] = {};
    bool lightgun_enabled = false;
    float lightgun_x = 0.5f;
    float lightgun_y = 0.5f;
    int lightgun_trigger = 0;
    int lightgun_offscreen = 1;
    uint32_t cheat_idx = 0;
    double avg_frame_us = 0.0;
    uint64_t zero_copy_frames = 0;
    uint64_t simd_frames = 0;
    uint64_t rewind_blocks = 0;
    storm::AudioDsp audio_dsp;
    float rewind_accum = 0.0f;
    storm::RewindRingBuffer rewind;
    storm::VideoPostProcessor vpp;
    storm::MemSearchSession mem_search;
    storm::MultiplayerManager multiplayer;
    storm::StormNetplayTransport netplay;
    storm::StormRaState* ra_state = nullptr;
};

static thread_local StormJaguarContext* tls_ctx = nullptr;

static void lr_log(enum retro_log_level, const char*, ...) {}

static bool lr_env(unsigned cmd, void* data) {
    auto* ctx = tls_ctx;
    if (!ctx) return false;
    switch (cmd) {
        case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
            if (data) { ctx->pixel_format = *static_cast<const int*>(data); return true; }
            return false;
        case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
            if (data) { *static_cast<const char**>(data) = ctx->system_dir.empty() ? "." : ctx->system_dir.c_str(); return true; }
            return false;
        case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
            if (data) { *static_cast<const char**>(data) = ctx->save_dir.empty() ? "." : ctx->save_dir.c_str(); return true; }
            return false;
        case RETRO_ENVIRONMENT_GET_VARIABLE: {
            auto* var = static_cast<struct retro_variable*>(data);
            if (!var || !var->key) return false;
            if (std::strcmp(var->key, "virtualjaguar_usefastblitter") == 0) { var->value = "enabled"; return true; }
            if (std::strcmp(var->key, "virtualjaguar_bios") == 0) { var->value = "enabled"; return true; }
            if (std::strcmp(var->key, "virtualjaguar_doom_res_hack") == 0) { var->value = "disabled"; return true; }
            if (std::strcmp(var->key, "handy_rot") == 0) { var->value = "None"; return true; }
            if (std::strcmp(var->key, "handy_lcd_ghosting") == 0) { var->value = "disabled"; return true; }
            return false;
        }
        case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE:
            if (data) *static_cast<bool*>(data) = false;
            return true;
        case RETRO_ENVIRONMENT_GET_CAN_DUPE:
            if (data) { *static_cast<bool*>(data) = true; return true; }
            return false;
        case RETRO_ENVIRONMENT_GET_LOG_INTERFACE:
            if (data) { static_cast<struct retro_log_callback*>(data)->log = lr_log; return true; }
            return false;
        case RETRO_ENVIRONMENT_SET_SUPPORT_NO_GAME:
            return true;
        default:
            return false;
    }
}

static void lr_video(const void* data, unsigned width, unsigned height, size_t pitch) {
    auto* ctx = tls_ctx;
    if (!ctx || !data || width == 0 || height == 0) return;
    ctx->video_w = static_cast<int>(width);
    ctx->video_h = static_cast<int>(height);
    ctx->frame_rgba.resize(static_cast<size_t>(width) * height);
    const auto* src_bytes = static_cast<const uint8_t*>(data);
    for (unsigned y = 0; y < height; ++y) {
        uint32_t* dst = ctx->frame_rgba.data() + static_cast<size_t>(y) * width;
        const uint8_t* row = src_bytes + static_cast<size_t>(y) * pitch;
        if (ctx->pixel_format == RETRO_PIXEL_FORMAT_XRGB8888) {
            const auto* p = reinterpret_cast<const uint32_t*>(row);
            for (unsigned x = 0; x < width; ++x) {
                uint32_t v = p[x];
                dst[x] = 0xFF000000u | ((v & 0xFFu) << 16) | (v & 0x0000FF00u) | ((v >> 16) & 0xFFu);
            }
        } else if (ctx->pixel_format == RETRO_PIXEL_FORMAT_RGB565) {
            const auto* p = reinterpret_cast<const uint16_t*>(row);
            for (unsigned x = 0; x < width; ++x) {
                uint16_t v = p[x];
                uint32_t r = ((v >> 11) & 0x1Fu) * 255u / 31u;
                uint32_t g = ((v >> 5) & 0x3Fu) * 255u / 63u;
                uint32_t b = (v & 0x1Fu) * 255u / 31u;
                dst[x] = 0xFF000000u | (b << 16) | (g << 8) | r;
            }
        } else {
            const auto* p = reinterpret_cast<const uint16_t*>(row);
            for (unsigned x = 0; x < width; ++x) {
                uint16_t v = p[x];
                uint32_t r = ((v >> 10) & 0x1Fu) * 255u / 31u;
                uint32_t g = ((v >> 5) & 0x1Fu) * 255u / 31u;
                uint32_t b = (v & 0x1Fu) * 255u / 31u;
                dst[x] = 0xFF000000u | (b << 16) | (g << 8) | r;
            }
        }
    }
}

static size_t lr_audio_batch(const int16_t* data, size_t frames) {
    auto* ctx = tls_ctx;
    if (!ctx || !data || frames == 0) return 0;
    ctx->audio_dsp.push_source_frames(data, static_cast<int>(frames), ctx->sample_rate, ctx->audio_cfg);
    return frames;
}
static void lr_audio_sample(int16_t left, int16_t right) { int16_t pair[2] = {left, right}; lr_audio_batch(pair, 1); }
static void lr_input_poll(void) {}
static int16_t lr_input_state(unsigned port, unsigned device, unsigned, unsigned id) {
    auto* ctx = tls_ctx;
    if (!ctx || port >= 4) return 0;
    if (device == RETRO_DEVICE_LIGHTGUN) {
        if (port != 0) return 0;
        switch (id) {
            case RETRO_DEVICE_ID_LIGHTGUN_SCREEN_X: {
                const float clamped = std::clamp(ctx->lightgun_x, 0.0f, 1.0f);
                return static_cast<int16_t>(std::lround((clamped * 2.0f - 1.0f) * 32767.0f));
            }
            case RETRO_DEVICE_ID_LIGHTGUN_SCREEN_Y: {
                const float clamped = std::clamp(ctx->lightgun_y, 0.0f, 1.0f);
                return static_cast<int16_t>(std::lround((clamped * 2.0f - 1.0f) * 32767.0f));
            }
            case RETRO_DEVICE_ID_LIGHTGUN_TRIGGER:
                return (ctx->lightgun_trigger != 0 && ctx->lightgun_offscreen == 0) ? 1 : 0;
            case RETRO_DEVICE_ID_LIGHTGUN_IS_OFFSCREEN:
                return ctx->lightgun_offscreen != 0 ? 1 : 0;
            default:
                return 0;
        }
    }
    if (device != RETRO_DEVICE_JOYPAD) return 0;
    uint32_t m = ctx->keys[port];
    int16_t bits = 0;
    if (m & STORM_KEY_A)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_A);
    if (m & STORM_KEY_B)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_B);
    // VirtualJaguar maps JOYPAD_Y -> BUTTON_C (X is Numpad 0), Handy ignores Y.
    if (m & STORM_KEY_C)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_Y);
    if (m & STORM_KEY_SELECT) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_SELECT);
    if (m & STORM_KEY_START)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_START);
    if (m & STORM_KEY_UP)     bits |= (1 << RETRO_DEVICE_ID_JOYPAD_UP);
    if (m & STORM_KEY_DOWN)   bits |= (1 << RETRO_DEVICE_ID_JOYPAD_DOWN);
    if (m & STORM_KEY_LEFT)   bits |= (1 << RETRO_DEVICE_ID_JOYPAD_LEFT);
    if (m & STORM_KEY_RIGHT)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_RIGHT);
    if (m & STORM_KEY_L)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L);
    if (m & STORM_KEY_R)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_R);
    if (id == RETRO_DEVICE_ID_JOYPAD_MASK) return bits;
    if (id >= 16u) return 0;
    return (bits & (1 << id)) ? 1 : 0;
}

namespace storm {
StormRaState* ra_state_from_ctx(const StormJaguarContext* ctx) { return ctx ? ctx->ra_state : nullptr; }
std::recursive_mutex& core_mutex_from_ctx(const StormJaguarContext* ctx) {
    static std::recursive_mutex fallback;
    return ctx ? ctx->mtx : fallback;
}
bool is_hardcore_from_ctx(const StormJaguarContext* ctx) { return ctx && ctx->hardcore; }
uint32_t ra_peek_core_memory(const StormJaguarContext* ctx, uint32_t address, uint8_t* buffer, uint32_t num_bytes) {
    if (!ctx || !buffer || num_bytes == 0 || !ctx->loaded || !ctx->api.retro_get_memory_data) return 0;
    auto* mem = static_cast<const uint8_t*>(ctx->api.retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM) : 0;
    if (!mem || address >= sz) return 0;
    uint32_t n = static_cast<uint32_t>(std::min<size_t>(num_bytes, sz - address));
    std::memcpy(buffer, mem + address, n);
    return n;
}
} // namespace storm

static bool init_backend_for_platform(StormJaguarContext* ctx, int backend) {
#ifdef _WIN32
    const char* lib_name = (backend == BACKEND_HANDY) ? "storm_jaguar_handy.dll" : "storm_jaguar_vj.dll";
#else
    const char* lib_name = (backend == BACKEND_HANDY) ? "libstorm_jaguar_handy.so" : "libstorm_jaguar_vj.so";
#endif
    if (!ctx->api.load(lib_name)) return false;
    tls_ctx = ctx;
    ctx->api.retro_set_environment(lr_env);
    ctx->api.retro_set_video_refresh(lr_video);
    ctx->api.retro_set_audio_sample(lr_audio_sample);
    ctx->api.retro_set_audio_sample_batch(lr_audio_batch);
    ctx->api.retro_set_input_poll(lr_input_poll);
    ctx->api.retro_set_input_state(lr_input_state);
    ctx->api.retro_init();
    if (ctx->api.retro_set_controller_port_device) {
        ctx->api.retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
        ctx->api.retro_set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
    }
    ctx->backend = backend;
    return true;
}

extern "C" {

const char* storm_jaguar_version(void) { return STORM_JAGUAR_VERSION_STRING; }

StormJaguarContext* storm_jaguar_create(void) {
    auto* ctx = new StormJaguarContext();
    storm_jaguar_get_default_config(&ctx->cfg);
    ctx->audio_cfg.highpass_mode = STORM_AUDIO_HIGHPASS_OFF;
    ctx->audio_cfg.interp_mode = STORM_AUDIO_INTERP_LINEAR;
    ctx->audio_cfg.master_volume = 1.0f;
    ctx->audio_cfg.target_sample_rate = 48000;
    ctx->audio_cfg.audio_latency_ms = 48;
    ctx->ra_state = storm::ra_create();
    ctx->rewind.configure(true, 16, 1);
    return ctx;
}

void storm_jaguar_destroy(StormJaguarContext* ctx) {
    if (!ctx) return;
    storm_jaguar_unload_rom(ctx);
    storm::ra_destroy(ctx->ra_state);
    ctx->ra_state = nullptr;
    delete ctx;
}

void storm_jaguar_reset(StormJaguarContext* ctx) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    if (ctx->loaded && ctx->api.retro_reset) { tls_ctx = ctx; ctx->api.retro_reset(); }
    ctx->audio_dsp.reset();
    ctx->rewind.reset();
    storm_jaguar_ra_reset(ctx);
}

void storm_jaguar_get_default_config(StormJaguarConfig* out_cfg) {
    if (!out_cfg) return;
    std::memset(out_cfg, 0, sizeof(*out_cfg));
    out_cfg->master_volume = 1.0f;
    for (int i = 0; i < 6; ++i) out_cfg->channel_volumes[i] = 1.0f;
    out_cfg->rewind_enabled = 1;
    out_cfg->rewind_buffer_mb = 16;
    out_cfg->rewind_interval = 1;
    out_cfg->audio_latency_ms = 48;
    out_cfg->audio_stereo_panorama = 0;
    out_cfg->dynamic_rate_control = 1;
    out_cfg->drc_max_skew = 0.005f;
    out_cfg->audio_interp_mode = STORM_AUDIO_INTERP_HERMITE;
}

int storm_jaguar_set_config(StormJaguarContext* ctx, const StormJaguarConfig* cfg) {
    if (!ctx || !cfg) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    ctx->cfg = *cfg;
    if (cfg->bios_lynx2_path[0]) ctx->system_dir = dir_of(cfg->bios_lynx2_path);
    ctx->audio_cfg.highpass_mode = cfg->audio_highpass_mode;
    ctx->audio_cfg.interp_mode = cfg->audio_interp_mode;
    ctx->audio_cfg.master_volume = cfg->master_volume;
    ctx->audio_cfg.dynamic_rate_control = cfg->dynamic_rate_control;
    ctx->audio_cfg.drc_max_skew = cfg->drc_max_skew;
    ctx->audio_cfg.audio_latency_ms = cfg->audio_latency_ms;
    ctx->audio_cfg.audio_stereo_panorama = cfg->audio_stereo_panorama;
    ctx->audio_dsp.set_audio_latency_ms(cfg->audio_latency_ms);
    ctx->audio_dsp.set_stereo_panorama(cfg->audio_stereo_panorama);
    ctx->rewind.configure(cfg->rewind_enabled != 0, cfg->rewind_buffer_mb, cfg->rewind_interval);
    return 0;
}

int storm_jaguar_set_lynx_config(StormJaguarContext* ctx, const char* bios_path, int) {
    if (!ctx) return -1;
    if (bios_path && bios_path[0]) ctx->system_dir = dir_of(bios_path);
    return 0;
}

int storm_jaguar_set_audio_config(StormJaguarContext* ctx, const StormJaguarAudioConfig* cfg) {
    if (!ctx || !cfg) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    ctx->audio_cfg = *cfg;
    ctx->audio_dsp.set_audio_latency_ms(cfg->audio_latency_ms);
    ctx->audio_dsp.set_stereo_panorama(cfg->audio_stereo_panorama);
    return 0;
}

static int load_rom_common(StormJaguarContext* ctx, const uint8_t* data, size_t size, const char* path_or_name, bool is_file) {
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    storm_jaguar_unload_rom(ctx);
    int backend = BACKEND_VJ;
    int platform = detect_platform_and_backend(path_or_name, data, size, backend);
    ctx->rom_path = path_or_name ? path_or_name : "";
    if (ctx->system_dir.empty() && is_file && !ctx->rom_path.empty()) ctx->system_dir = dir_of(ctx->rom_path);
    if (ctx->save_dir.empty() && is_file && !ctx->rom_path.empty()) ctx->save_dir = dir_of(ctx->rom_path);
    std::memset(&ctx->rom_info, 0, sizeof(ctx->rom_info));
    ctx->rom_info.platform = platform;
    std::string bn = base_name_of(ctx->rom_path);
    std::strncpy(ctx->rom_info.title, bn.c_str(), sizeof(ctx->rom_info.title) - 1);
    ctx->rom_info.rom_size = static_cast<uint32_t>(size);
    ctx->rom_info.crc32 = data && size ? storm::calc_crc32(data, size) : 0u;
    std::strncpy(ctx->rom_info.active_core, backend == BACKEND_HANDY ? "handy" : "virtualjaguar", sizeof(ctx->rom_info.active_core) - 1);
    if (data && size) {
        ctx->rom_bytes.assign(data, data + size);
        rc_hash_generate_from_buffer(ctx->ra_hash, static_cast<uint32_t>(ra_console_for_platform(platform)), data, size);
        std::strncpy(ctx->rom_info.md5, ctx->ra_hash, sizeof(ctx->rom_info.md5) - 1);
    }
    if (!init_backend_for_platform(ctx, backend)) return -2;
    struct retro_game_info info{};
    info.path = ctx->rom_path.c_str();
    info.data = ctx->rom_bytes.empty() ? nullptr : ctx->rom_bytes.data();
    info.size = ctx->rom_bytes.size();
    tls_ctx = ctx;
    if (!ctx->api.retro_load_game(&info)) {
        if (ctx->api.retro_deinit) { tls_ctx = ctx; ctx->api.retro_deinit(); }
        ctx->api.close();
        return -3;
    }
    if (ctx->api.retro_get_system_av_info) {
        struct retro_system_av_info av{};
        ctx->api.retro_get_system_av_info(&av);
        if (av.geometry.base_width > 0) ctx->video_w = static_cast<int>(av.geometry.base_width);
        if (av.geometry.base_height > 0) ctx->video_h = static_cast<int>(av.geometry.base_height);
        if (av.timing.fps > 1.0) ctx->video_fps = static_cast<float>(av.timing.fps);
        if (av.timing.sample_rate > 1000.0) ctx->sample_rate = av.timing.sample_rate;
    }
    ctx->frame_rgba.assign(static_cast<size_t>(ctx->video_w) * ctx->video_h, 0xFF000000u);
    if (ctx->api.retro_set_controller_port_device) {
        ctx->api.retro_set_controller_port_device(0, ctx->lightgun_enabled ? RETRO_DEVICE_LIGHTGUN : RETRO_DEVICE_JOYPAD);
        ctx->api.retro_set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
    }
    if (ctx->api.vj_storm_set_keypad) {
        ctx->api.vj_storm_set_keypad(0, ctx->keypad_masks[0]);
        ctx->api.vj_storm_set_keypad(1, ctx->keypad_masks[1]);
    }
    if (ctx->lightgun_enabled && ctx->api.vj_storm_set_lightgun) {
        ctx->api.vj_storm_set_lightgun(ctx->lightgun_x, ctx->lightgun_y, ctx->lightgun_trigger, ctx->lightgun_offscreen);
    }
    ctx->loaded = true;
    return 0;
}

int storm_jaguar_load_rom_file(StormJaguarContext* ctx, const char* rom_path) {
    if (!ctx || !rom_path || !rom_path[0]) return -1;
    std::vector<uint8_t> bytes;
    if (!read_file_bytes(rom_path, bytes)) return -1;
    return load_rom_common(ctx, bytes.data(), bytes.size(), rom_path, true);
}

int storm_jaguar_load_rom_buffer(StormJaguarContext* ctx, const void* data, size_t size, const char* virtual_name) {
    if (!ctx || !data || size == 0) return -1;
    return load_rom_common(ctx, static_cast<const uint8_t*>(data), size, virtual_name ? virtual_name : "game.j64", false);
}

void storm_jaguar_unload_rom(StormJaguarContext* ctx) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    if (ctx->loaded && ctx->api.retro_unload_game) { tls_ctx = ctx; ctx->api.retro_unload_game(); }
    if (ctx->api.retro_deinit) { tls_ctx = ctx; ctx->api.retro_deinit(); }
    ctx->api.close();
    ctx->audio_dsp.reset();
    ctx->rewind.reset();
    ctx->loaded = false;
    ctx->backend = BACKEND_NONE;
    ctx->rom_bytes.clear();
}

int storm_jaguar_inspect_rom_file(const char* rom_path, StormJaguarRomInfo* out_info) {
    if (!rom_path || !out_info) return -1;
    std::vector<uint8_t> bytes;
    if (!read_file_bytes(rom_path, bytes)) return -1;
    return storm_jaguar_inspect_rom_buffer(bytes.data(), bytes.size(), rom_path, out_info);
}

int storm_jaguar_inspect_rom_buffer(const void* data, size_t size, const char* virtual_name, StormJaguarRomInfo* out_info) {
    if (!data || size == 0 || !out_info) return -1;
    std::memset(out_info, 0, sizeof(*out_info));
    int backend = BACKEND_VJ;
    const auto* b = static_cast<const uint8_t*>(data);
    int platform = detect_platform_and_backend(virtual_name, b, size, backend);
    out_info->platform = platform;
    std::string bn = base_name_of(virtual_name ? virtual_name : "game.j64");
    std::strncpy(out_info->title, bn.c_str(), sizeof(out_info->title) - 1);
    out_info->rom_size = static_cast<uint32_t>(size);
    out_info->crc32 = storm::calc_crc32(b, size);
    std::strncpy(out_info->active_core, backend == BACKEND_HANDY ? "handy" : "virtualjaguar", sizeof(out_info->active_core) - 1);
    rc_hash_generate_from_buffer(out_info->md5, static_cast<uint32_t>(ra_console_for_platform(platform)), b, size);
    return 0;
}

int storm_jaguar_get_rom_info(const StormJaguarContext* ctx, StormJaguarRomInfo* out_info) {
    if (!ctx || !out_info) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    *out_info = ctx->rom_info;
    return ctx->loaded ? 0 : -1;
}

int storm_jaguar_apply_patch_file(StormJaguarContext* ctx, const char* patch_path) {
    if (!ctx || !patch_path || ctx->rom_bytes.empty()) return -1;
    std::vector<uint8_t> patch;
    if (!read_file_bytes(patch_path, patch)) return -1;
    std::vector<uint8_t> out;
    if (!storm::apply_soft_patch(ctx->rom_bytes.data(), ctx->rom_bytes.size(), patch.data(), patch.size(), out)) return -1;
    return load_rom_common(ctx, out.data(), out.size(), ctx->rom_path.c_str(), false);
}

int storm_jaguar_apply_patch_buffer(const void* rom_data, size_t rom_size, const void* patch_data, size_t patch_size, uint8_t** out_patched, size_t* out_size) {
    if (!rom_data || !patch_data || !out_patched || !out_size) return -1;
    std::vector<uint8_t> out;
    if (!storm::apply_soft_patch(static_cast<const uint8_t*>(rom_data), rom_size, static_cast<const uint8_t*>(patch_data), patch_size, out)) return -1;
    auto* buf = static_cast<uint8_t*>(std::malloc(out.size()));
    if (!buf) return -1;
    std::memcpy(buf, out.data(), out.size());
    *out_patched = buf;
    *out_size = out.size();
    return 0;
}

void storm_jaguar_free_buffer(void* ptr) { std::free(ptr); }
void storm_jaguar_set_keys(StormJaguarContext* ctx, uint32_t mask) { if (ctx) ctx->keys[0] = mask; }
void storm_jaguar_set_player_keys(StormJaguarContext* ctx, int port, uint32_t mask) { if (ctx && port >= 0 && port < 4) ctx->keys[port] = mask; }
void storm_jaguar_set_keypad(StormJaguarContext* ctx, int port, uint16_t key_mask) {
    if (!ctx || port < 0 || port >= 2) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    ctx->keypad_masks[port] = static_cast<uint16_t>(key_mask & 0x0FFFu);
    if (ctx->backend == BACKEND_VJ && ctx->api.vj_storm_set_keypad) {
        ctx->api.vj_storm_set_keypad(port, ctx->keypad_masks[port]);
    }
}
void storm_jaguar_set_lightgun(StormJaguarContext* ctx, float norm_x, float norm_y, int trigger, int offscreen) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    ctx->lightgun_x = std::clamp(norm_x, 0.0f, 1.0f);
    ctx->lightgun_y = std::clamp(norm_y, 0.0f, 1.0f);
    ctx->lightgun_trigger = trigger != 0 ? 1 : 0;
    ctx->lightgun_offscreen = offscreen != 0 ? 1 : 0;
    ctx->lightgun_enabled = true;
    if (ctx->backend == BACKEND_VJ && ctx->api.vj_storm_set_lightgun) {
        ctx->api.vj_storm_set_lightgun(ctx->lightgun_x, ctx->lightgun_y, ctx->lightgun_trigger, ctx->lightgun_offscreen);
    } else if (ctx->loaded && ctx->api.retro_set_controller_port_device) {
        tls_ctx = ctx;
        ctx->api.retro_set_controller_port_device(0, RETRO_DEVICE_LIGHTGUN);
    }
}

int storm_jaguar_run_frame(StormJaguarContext* ctx) {
    if (!ctx || !ctx->loaded || !ctx->api.retro_run) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    auto t0 = std::chrono::steady_clock::now();
    tls_ctx = ctx;
    ctx->api.retro_run();
    if (!ctx->hardcore && ctx->rewind.enabled() && ctx->rewind.should_capture_frame() && ctx->api.retro_serialize_size && ctx->api.retro_serialize) {
        size_t sz = ctx->api.retro_serialize_size();
        if (sz > 0 && sz <= 32u * 1024u * 1024u) {
            if (ctx->rewind_scratch.size() < sz) {
                ctx->rewind_scratch.resize(sz);
            }
            if (ctx->api.retro_serialize(ctx->rewind_scratch.data(), sz)) {
                ctx->rewind.push_state(ctx->rewind_scratch.data(), sz, ctx->compiler_enabled != 0, &ctx->rewind_blocks);
            }
        }
    }
    if (ctx->ra_state) storm::ra_do_frame(ctx->ra_state, ctx);
    ctx->multiplayer.tick_frame();
    auto us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count();
    ctx->avg_frame_us = ctx->avg_frame_us <= 0.0 ? us : (ctx->avg_frame_us * 0.9 + us * 0.1);
    ++ctx->simd_frames;
    return 0;
}

void storm_jaguar_set_fast_forward(StormJaguarContext* ctx, float mult) {
    if (!ctx) return;
    ctx->ff_mult = (mult <= 0.0f) ? 16.0f : std::clamp(mult, 0.25f, 16.0f);
    ctx->audio_dsp.set_fast_forward_mult(ctx->ff_mult);
}

int storm_jaguar_get_video_info(const StormJaguarContext* ctx, int* out_w, int* out_h, float* out_fps) {
    if (!ctx) return -1;
    if (out_w) *out_w = ctx->video_w;
    if (out_h) *out_h = ctx->video_h;
    if (out_fps) *out_fps = ctx->video_fps;
    return 0;
}

int storm_jaguar_copy_frame(StormJaguarContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    for (int y = 0; y < ctx->video_h; ++y) {
        const uint32_t* src = ctx->frame_rgba.data() + static_cast<size_t>(y) * ctx->video_w;
        uint32_t* out = dst + static_cast<size_t>(y) * dst_stride_px;
        if (pixel_format == STORM_PIXEL_FORMAT_BGRA8888) {
            storm_jaguar_b2_swizzle_rgba_to_bgra(src, out, ctx->video_w, ctx->compiler_enabled);
        } else {
            std::memcpy(out, src, static_cast<size_t>(ctx->video_w) * sizeof(uint32_t));
        }
    }
    return 0;
}

int storm_jaguar_get_raw_frame_rgba(const StormJaguarContext* ctx, const uint32_t** out_ptr, int* out_w, int* out_h) {
    if (!ctx || !out_ptr || ctx->frame_rgba.empty()) return -1;
    *out_ptr = ctx->frame_rgba.data();
    if (out_w) *out_w = ctx->video_w;
    if (out_h) *out_h = ctx->video_h;
    return 0;
}

int storm_jaguar_copy_raw_frame_rgba(const StormJaguarContext* ctx, uint32_t* dst, int max_pixels, int* out_w, int* out_h) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    size_t n = ctx->frame_rgba.size();
    if (max_pixels <= 0 || static_cast<size_t>(max_pixels) < n) return -1;
    std::memcpy(dst, ctx->frame_rgba.data(), n * sizeof(uint32_t));
    if (out_w) *out_w = ctx->video_w;
    if (out_h) *out_h = ctx->video_h;
    return 0;
}

int storm_jaguar_read_audio(StormJaguarContext* ctx, int16_t* dst_interleaved, int max_frames) {
    return (ctx && dst_interleaved && max_frames > 0) ? ctx->audio_dsp.read_frames(dst_interleaved, max_frames) : 0;
}
void storm_jaguar_set_audio_buffer_level(StormJaguarContext* ctx, float fill_ratio) { if (ctx) ctx->audio_dsp.set_external_fill_ratio(fill_ratio); }
void storm_jaguar_set_audio_latency_ms(StormJaguarContext* ctx, int latency_ms) { if (ctx) ctx->audio_dsp.set_audio_latency_ms(latency_ms); }
void storm_jaguar_set_audio_stereo_panorama(StormJaguarContext* ctx, int level) { if (ctx) ctx->audio_dsp.set_stereo_panorama(level); }
void storm_jaguar_set_rewind_active(StormJaguarContext* ctx, int active) { if (ctx) ctx->audio_dsp.set_rewind_active(active != 0); }
void storm_jaguar_flush_rewind_audio(StormJaguarContext* ctx) { if (ctx) ctx->audio_dsp.flush_rewind_audio(); }

int storm_jaguar_save_state_file(StormJaguarContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->loaded || !ctx->api.retro_serialize_size || !ctx->api.retro_serialize) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    size_t sz = ctx->api.retro_serialize_size();
    if (sz == 0) return -1;
    std::vector<uint8_t> buf(sz);
    tls_ctx = ctx;
    if (!ctx->api.retro_serialize(buf.data(), sz)) return -1;
    return write_file_bytes(path, buf.data(), buf.size()) ? 0 : -1;
}

int storm_jaguar_load_state_file(StormJaguarContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->loaded || !ctx->api.retro_unserialize) return -1;
    if (ctx->hardcore) return STORM_ERR_HARDCORE_BLOCKED;
    std::vector<uint8_t> buf;
    if (!read_file_bytes(path, buf)) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    tls_ctx = ctx;
    return ctx->api.retro_unserialize(buf.data(), buf.size()) ? 0 : -1;
}

int storm_jaguar_save_state_buffer(StormJaguarContext* ctx, void* dst, size_t capacity, size_t* out_size) {
    if (!ctx || !ctx->loaded || !ctx->api.retro_serialize_size || !ctx->api.retro_serialize) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    size_t sz = ctx->api.retro_serialize_size();
    if (out_size) *out_size = sz;
    if (!dst || capacity < sz) return -2;
    tls_ctx = ctx;
    return ctx->api.retro_serialize(dst, sz) ? 0 : -1;
}

int storm_jaguar_load_state_buffer(StormJaguarContext* ctx, const void* src, size_t size) {
    if (!ctx || !src || size == 0 || !ctx->loaded || !ctx->api.retro_unserialize) return -1;
    if (ctx->hardcore) return STORM_ERR_HARDCORE_BLOCKED;
    std::lock_guard<std::recursive_mutex> lock(ctx->mtx);
    tls_ctx = ctx;
    return ctx->api.retro_unserialize(src, size) ? 0 : -1;
}

int storm_jaguar_save_sram_file(StormJaguarContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->loaded || !ctx->api.retro_get_memory_data) return -1;
    void* mem = ctx->api.retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(RETRO_MEMORY_SAVE_RAM) : 0;
    if (!mem || sz == 0) return -1;
    ctx->sram_dirty = false;
    return write_file_bytes(path, mem, sz) ? 0 : -1;
}

int storm_jaguar_load_sram_file(StormJaguarContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->loaded || !ctx->api.retro_get_memory_data) return -1;
    void* mem = ctx->api.retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(RETRO_MEMORY_SAVE_RAM) : 0;
    if (!mem || sz == 0) return -1;
    std::vector<uint8_t> buf;
    if (!read_file_bytes(path, buf)) return -1;
    std::memcpy(mem, buf.data(), std::min(sz, buf.size()));
    return 0;
}

int storm_jaguar_is_sram_dirty(const StormJaguarContext* ctx) { return ctx && ctx->sram_dirty ? 1 : 0; }
int storm_jaguar_rewind_step(StormJaguarContext* ctx) { return storm_jaguar_rewind_step_speed(ctx, 1.0f); }
int storm_jaguar_rewind_step_speed(StormJaguarContext* ctx, float speed_mult) {
    if (!ctx || !ctx->loaded || !ctx->api.retro_unserialize) return -1;
    if (ctx->hardcore) return STORM_ERR_HARDCORE_BLOCKED;
    if (!std::isfinite(speed_mult) || speed_mult <= 0.0f) speed_mult = 1.0f;
    const float clamped = std::clamp(speed_mult, 0.25f, 8.0f);
    ctx->rewind_accum += clamped;
    const int steps = static_cast<int>(ctx->rewind_accum);
    if (steps <= 0) {
        return ctx->rewind.available_frames() > 0 ? 0 : -2;
    }
    ctx->rewind_accum -= static_cast<float>(steps);
    std::vector<uint8_t> state;
    bool got = false;
    for (int i = 0; i < steps; ++i) {
        if (!ctx->rewind.pop_state(state, ctx->compiler_enabled != 0)) break;
        got = true;
    }
    if (!got) return -1;
    tls_ctx = ctx;
    return ctx->api.retro_unserialize(state.data(), state.size()) ? 0 : -1;
}
int storm_jaguar_rewind_available_frames(const StormJaguarContext* ctx) { return ctx ? ctx->rewind.available_frames() : 0; }

void storm_jaguar_set_solar_lux(StormJaguarContext*, int) {}
void storm_jaguar_set_tilt(StormJaguarContext*, float, float) {}
void storm_jaguar_set_gyro(StormJaguarContext*, float) {}
float storm_jaguar_get_rumble(const StormJaguarContext*) { return 0.0f; }
void storm_jaguar_set_rtc(StormJaguarContext*, int, int64_t) {}

void storm_jaguar_cheats_clear(StormJaguarContext* ctx) {
    if (!ctx) return;
    ctx->cheat_idx = 0;
    if (ctx->loaded && ctx->api.retro_cheat_reset) ctx->api.retro_cheat_reset();
}
int storm_jaguar_cheat_add(StormJaguarContext* ctx, const char*, const char* code, int enabled) {
    if (!ctx || !code || !ctx->loaded || !ctx->api.retro_cheat_set) return -1;
    if (ctx->hardcore) return STORM_ERR_HARDCORE_BLOCKED;
    std::string raw(code);
    size_t pos = 0;
    bool added = false;
    while (pos <= raw.size()) {
        size_t nl = raw.find('\n', pos);
        std::string line = (nl == std::string::npos) ? raw.substr(pos) : raw.substr(pos, nl - pos);
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
        size_t start = 0;
        while (start < line.size() && (line[start] == ' ' || line[start] == '\t')) ++start;
        if (start < line.size()) {
            ctx->api.retro_cheat_set(ctx->cheat_idx++, enabled != 0, line.c_str() + start);
            added = true;
        }
        if (nl == std::string::npos) break;
        pos = nl + 1;
    }
    return added ? 0 : -1;
}

size_t storm_jaguar_read_memory(const StormJaguarContext* ctx, int region, uint32_t addr, uint8_t* dst, size_t len) {
    if (!ctx || !dst || len == 0 || !ctx->loaded || !ctx->api.retro_get_memory_data) return 0;
    unsigned lr_id = (region == STORM_MEM_CART_RAM) ? RETRO_MEMORY_SAVE_RAM : RETRO_MEMORY_SYSTEM_RAM;
    auto* mem = static_cast<const uint8_t*>(ctx->api.retro_get_memory_data(lr_id));
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(lr_id) : 0;
    if (!mem || addr >= sz) return 0;
    size_t n = std::min(len, sz - addr);
    std::memcpy(dst, mem + addr, n);
    return n;
}

int storm_jaguar_write_memory(StormJaguarContext* ctx, int region, uint32_t addr, const uint8_t* src, size_t len) {
    if (!ctx || !src || len == 0 || !ctx->loaded || !ctx->api.retro_get_memory_data) return -1;
    unsigned lr_id = (region == STORM_MEM_CART_RAM) ? RETRO_MEMORY_SAVE_RAM : RETRO_MEMORY_SYSTEM_RAM;
    auto* mem = static_cast<uint8_t*>(ctx->api.retro_get_memory_data(lr_id));
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(lr_id) : 0;
    if (!mem || addr >= sz) return -1;
    size_t n = std::min(len, sz - addr);
    std::memcpy(mem + addr, src, n);
    if (region == STORM_MEM_CART_RAM) ctx->sram_dirty = true;
    return 0;
}

int storm_jaguar_compute_ra_hash(const char* rom_path, int platform, char* out_hash_33) {
    if (!rom_path || !out_hash_33) return -1;
    std::vector<uint8_t> bytes;
    if (!read_file_bytes(rom_path, bytes)) return -1;
    return storm_jaguar_compute_ra_hash_buffer(bytes.data(), bytes.size(), platform, out_hash_33);
}

int storm_jaguar_compute_ra_hash_buffer(const void* data, size_t size, int platform, char* out_hash_33) {
    if (!data || size == 0 || !out_hash_33) return -1;
    return rc_hash_generate_from_buffer(out_hash_33, static_cast<uint32_t>(ra_console_for_platform(platform)), static_cast<const uint8_t*>(data), size) ? 0 : -1;
}

int storm_jaguar_get_loaded_ra_hash(const StormJaguarContext* ctx, char* out_hash_33) {
    if (!ctx || !out_hash_33 || !ctx->ra_hash[0]) return -1;
    std::strncpy(out_hash_33, ctx->ra_hash, 32);
    out_hash_33[32] = '\0';
    return 0;
}

void storm_jaguar_set_upscale(StormJaguarContext* ctx, int scale_1_to_4, int upscale_mode) {
    if (!ctx) return;
    ctx->upscale_scale = std::clamp(scale_1_to_4, 1, 4);
    ctx->upscale_mode = upscale_mode;
}
int storm_jaguar_get_upscaled_size(const StormJaguarContext* ctx, int* out_w, int* out_h) {
    if (!ctx) return -1;
    if (out_w) *out_w = ctx->video_w * ctx->upscale_scale;
    if (out_h) *out_h = ctx->video_h * ctx->upscale_scale;
    return 0;
}
int storm_jaguar_copy_upscaled_frame(StormJaguarContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format, int* out_w, int* out_h) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    if (out_w) *out_w = ctx->video_w * ctx->upscale_scale;
    if (out_h) *out_h = ctx->video_h * ctx->upscale_scale;
    storm::upscale_rgba_frame_to(ctx->frame_rgba.data(), ctx->video_w, ctx->video_h, ctx->upscale_scale, ctx->upscale_mode, dst, dst_stride_px, pixel_format, ctx->compiler_enabled != 0, ctx->upscale_scratch);
    return 0;
}
void storm_jaguar_set_performance(StormJaguarContext* ctx, int cpu_overclock_pct, int frame_skip) {
    if (!ctx) return;
    ctx->cpu_overclock_pct = std::clamp(cpu_overclock_pct, 50, 200);
    ctx->frame_skip = std::clamp(frame_skip, 0, 4);
}

int storm_jaguar_mem_search_reset(StormJaguarContext* ctx, int region, int value_size_bytes) {
    if (!ctx || !ctx->loaded || !ctx->api.retro_get_memory_data) return -1;
    unsigned lr_id = (region == STORM_MEM_CART_RAM) ? RETRO_MEMORY_SAVE_RAM : RETRO_MEMORY_SYSTEM_RAM;
    auto* mem = static_cast<const uint8_t*>(ctx->api.retro_get_memory_data(lr_id));
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(lr_id) : 0;
    ctx->mem_search.reset(region, value_size_bytes, mem, sz);
    return ctx->mem_search.count();
}
int storm_jaguar_mem_search_filter(StormJaguarContext* ctx, int cmp_op, uint32_t target_value) {
    if (!ctx || !ctx->loaded || !ctx->api.retro_get_memory_data) return -1;
    unsigned lr_id = (ctx->mem_search.region() == STORM_MEM_CART_RAM) ? RETRO_MEMORY_SAVE_RAM : RETRO_MEMORY_SYSTEM_RAM;
    auto* mem = static_cast<const uint8_t*>(ctx->api.retro_get_memory_data(lr_id));
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(lr_id) : 0;
    return ctx->mem_search.filter(cmp_op, target_value, mem, sz);
}
int storm_jaguar_mem_search_get_results(const StormJaguarContext* ctx, uint32_t* out_addrs, uint32_t* out_vals, int max_count) {
    if (!ctx || !ctx->loaded || !ctx->api.retro_get_memory_data) return 0;
    unsigned lr_id = (ctx->mem_search.region() == STORM_MEM_CART_RAM) ? RETRO_MEMORY_SAVE_RAM : RETRO_MEMORY_SYSTEM_RAM;
    auto* mem = static_cast<const uint8_t*>(ctx->api.retro_get_memory_data(lr_id));
    size_t sz = ctx->api.retro_get_memory_size ? ctx->api.retro_get_memory_size(lr_id) : 0;
    return ctx->mem_search.get_results(out_addrs, out_vals, max_count, mem, sz);
}

void storm_jaguar_set_optimization_profile(StormJaguarContext* ctx, int profile) { if (ctx) ctx->opt_profile = profile; }
void storm_jaguar_set_compiler_config(StormJaguarContext* ctx, int enabled, int mode) {
    if (!ctx) return;
    ctx->compiler_enabled = enabled ? 1 : 0;
    ctx->compiler_mode = mode;
}
int storm_jaguar_get_compiler_stats(const StormJaguarContext* ctx, StormJaguarCompilerStats* out_stats) {
    if (!ctx || !out_stats) return -1;
    std::memset(out_stats, 0, sizeof(*out_stats));
    out_stats->enabled = ctx->compiler_enabled;
    out_stats->mode = ctx->compiler_mode;
    out_stats->simd_enabled = 1;
    out_stats->simd_frames_processed = ctx->simd_frames;
    out_stats->simd_rewind_blocks_scanned = ctx->rewind_blocks;
    out_stats->zero_copy_frames = ctx->zero_copy_frames;
    out_stats->avg_frame_time_us = ctx->avg_frame_us;
    std::strncpy(out_stats->compiler_name, STORM_COMPILER_BRAND_NAME, sizeof(out_stats->compiler_name) - 1);
    std::strncpy(out_stats->core_name, ctx->backend == BACKEND_HANDY ? "Handy" : "Virtual Jaguar", sizeof(out_stats->core_name) - 1);
    int hw = 0;
    std::strncpy(out_stats->simd_backend, storm_jaguar_b2_detect_simd(&hw), sizeof(out_stats->simd_backend) - 1);
    return 0;
}
int storm_jaguar_resolve_compiler_mode(int mode) { return mode == STORM_COMPILER_AUTO ? static_cast<int>(STORM_COMPILER_BALANCED) : std::clamp(mode, 0, static_cast<int>(STORM_COMPILER_ULTRA)); }
int storm_jaguar_link_start(StormJaguarContext* ctx, int mode, const char* host_ip, int port, int clock_port, const char* room_name) {
    return ctx ? ctx->multiplayer.start(ctx->rom_info.platform, ctx->rom_info.title, mode, host_ip, port, clock_port, room_name) : -1;
}
void storm_jaguar_link_stop(StormJaguarContext* ctx) { if (ctx) ctx->multiplayer.stop(); }
int storm_jaguar_link_get_status(const StormJaguarContext* ctx, StormJaguarLinkStatus* out_status) {
    if (!ctx || !out_status) return -1;
    ctx->multiplayer.get_status(out_status);
    return 0;
}
int storm_jaguar_lan_discover(StormJaguarLanRoom* out_rooms, int max_rooms, int timeout_ms) {
    return storm::MultiplayerManager::discover_lan_rooms(out_rooms, max_rooms, timeout_ms);
}
int storm_jaguar_printer_poll_image(StormJaguarContext* ctx, uint32_t* dst_rgba, int max_pixels, int* out_w, int* out_h) {
    return ctx ? ctx->multiplayer.poll_printer_image(dst_rgba, max_pixels, out_w, out_h) : 0;
}

const char* storm_jaguar_b2_detect_simd(int* out_hw_simd) {
    bool hw = false;
    const char* name = storm::StormCompiler::detect_simd_backend(&hw);
    if (out_hw_simd) *out_hw_simd = hw ? 1 : 0;
    return name;
}

void storm_jaguar_b2_swizzle_rgba_to_bgra(const uint32_t* src, uint32_t* dst, int count, int use_simd) {
    storm::StormCompiler::swizzle_rgba_to_bgra(src, dst, count, use_simd != 0);
}

void storm_jaguar_b2_upscale_nearest(const uint32_t* src, int sw, int sh, int scale, uint32_t* dst, int dst_stride_px, int) {
    if (!src || !dst || sw <= 0 || sh <= 0 || scale <= 0) return;
    for (int y = 0; y < sh; ++y) {
        for (int x = 0; x < sw; ++x) {
            uint32_t px = src[static_cast<size_t>(y) * sw + x];
            for (int dy = 0; dy < scale; ++dy) {
                uint32_t* row = dst + static_cast<size_t>(y * scale + dy) * dst_stride_px + x * scale;
                for (int dx = 0; dx < scale; ++dx) row[dx] = px;
            }
        }
    }
}

int storm_jaguar_set_hardcore_mode(StormJaguarContext* ctx, int enabled) {
    if (!ctx) return -1;
    ctx->hardcore = enabled != 0;
    return 0;
}
int storm_jaguar_get_hardcore_mode(const StormJaguarContext* ctx) { return ctx && ctx->hardcore ? 1 : 0; }

int storm_jaguar_netplay_start_local(StormJaguarContext* ctx, const char* game_title) {
    if (!ctx) return -1;
    return ctx->netplay.start_local_loopback("STORM JAGUAR", game_title ? game_title : "") ? 0 : -1;
}
int storm_jaguar_netplay_start_lan_host(StormJaguarContext* ctx, const char* game_title, const char* room_name, uint16_t tcp_port) {
    if (!ctx) return -1;
    return ctx->netplay.start_lan_host("STORM JAGUAR", game_title ? game_title : "", room_name ? room_name : "", tcp_port) ? 0 : -1;
}
int storm_jaguar_netplay_start_lan_client(StormJaguarContext* ctx, const char* host_ip, uint16_t tcp_port) {
    if (!ctx) return -1;
    return ctx->netplay.start_lan_client(host_ip ? host_ip : "127.0.0.1", tcp_port) ? 0 : -1;
}
int storm_jaguar_netplay_start_internet(StormJaguarContext* ctx, int mode, const char* room_code, int player_slot, const char* game_title, StormNetplayRelaySendCallback relay_cb, void* user_data) {
    if (!ctx) return -1;
    storm::StormNetplayTransport::RelaySendFn fn;
    if (relay_cb) {
        fn = [relay_cb, user_data](const std::string& rc, const storm::StormMpPacket& pkt) -> bool {
            const uint8_t* ptr = pkt.payload.empty() ? nullptr : pkt.payload.data();
            const uint16_t len = static_cast<uint16_t>(std::min<size_t>(pkt.payload.size(), 65535u));
            return relay_cb(rc.c_str(), pkt.frame, pkt.channel, pkt.player_slot, pkt.flags, ptr, len, user_data) != 0;
        };
    }
    return ctx->netplay.start_internet_room(mode, room_code ? room_code : "", player_slot,
                                            "STORM JAGUAR", game_title ? game_title : "", fn) ? 0 : -1;
}
int storm_jaguar_netplay_discover_lan(StormNetplayLanRoom* out_rooms, int max_rooms, int timeout_ms) {
    if (!out_rooms || max_rooms <= 0) return 0;
    auto rooms = storm::StormNetplayTransport::discover_lan_rooms(timeout_ms);
    int n = static_cast<int>(std::min<size_t>(rooms.size(), static_cast<size_t>(max_rooms)));
    for (int i = 0; i < n; ++i) {
        std::memset(&out_rooms[i], 0, sizeof(out_rooms[i]));
        std::snprintf(out_rooms[i].host_ip, sizeof(out_rooms[i].host_ip), "%s", rooms[i].host_ip.c_str());
        out_rooms[i].port = rooms[i].port;
        std::snprintf(out_rooms[i].room_name, sizeof(out_rooms[i].room_name), "%s", rooms[i].room_name.c_str());
        std::snprintf(out_rooms[i].emulator, sizeof(out_rooms[i].emulator), "%s", rooms[i].emulator.c_str());
        std::snprintf(out_rooms[i].game_title, sizeof(out_rooms[i].game_title), "%s", rooms[i].game_title.c_str());
        out_rooms[i].player_count = rooms[i].player_count;
    }
    return n;
}
int storm_jaguar_netplay_push_relay_packet(StormJaguarContext* ctx, uint32_t frame, uint16_t channel, uint8_t player_slot, uint8_t flags, const uint8_t* payload, uint16_t payload_len) {
    if (!ctx) return -1;
    storm::StormMpPacket pkt{};
    pkt.frame = frame;
    pkt.channel = channel;
    pkt.player_slot = player_slot;
    pkt.flags = flags;
    if (payload && payload_len > 0) pkt.payload.assign(payload, payload + payload_len);
    ctx->netplay.push_incoming_relay_packet(pkt);
    return 0;
}
int storm_jaguar_netplay_get_status(const StormJaguarContext* ctx, StormNetplayStatus* out_status) {
    if (!ctx || !out_status) return -1;
    auto st = ctx->netplay.get_status();
    std::memset(out_status, 0, sizeof(*out_status));
    out_status->mode = st.mode;
    out_status->active = st.active ? 1 : 0;
    out_status->connected = st.connected ? 1 : 0;
    out_status->player_slot = st.player_slot;
    out_status->player_count = st.player_count;
    out_status->ping_ms = st.ping_ms;
    out_status->tx_packets = st.tx_packets;
    out_status->rx_packets = st.rx_packets;
    std::snprintf(out_status->room_code, sizeof(out_status->room_code), "%s", st.room_code.c_str());
    std::snprintf(out_status->status_text, sizeof(out_status->status_text), "%s", st.status_text.c_str());
    return 0;
}
void storm_jaguar_netplay_stop(StormJaguarContext* ctx) { if (ctx) ctx->netplay.stop(); }
int storm_jaguar_netplay_send_input(StormJaguarContext* ctx, uint32_t frame, uint8_t player_slot, uint32_t pad_mask) {
    if (!ctx) return -1;
    return ctx->netplay.send_input_state(frame, player_slot, pad_mask) ? 0 : -1;
}
int storm_jaguar_netplay_poll_input(StormJaguarContext* ctx, uint32_t* out_frame, uint8_t* out_player_slot, uint32_t* out_pad_mask) {
    if (!ctx || !out_frame || !out_player_slot || !out_pad_mask) return 0;
    return ctx->netplay.poll_remote_input(*out_frame, *out_player_slot, *out_pad_mask) ? 1 : 0;
}
int storm_jaguar_netplay_pop_outbound_packet(StormJaguarContext* ctx, uint32_t* out_frame, uint16_t* out_channel, uint8_t* out_player_slot, uint8_t* out_flags, uint8_t* out_payload, int max_payload_len) {
    if (!ctx) return 0;
    storm::StormMpPacket pkt{};
    if (!ctx->netplay.pop_outbound_packet(pkt)) return 0;
    if (out_frame) *out_frame = pkt.frame;
    if (out_channel) *out_channel = pkt.channel;
    if (out_player_slot) *out_player_slot = pkt.player_slot;
    if (out_flags) *out_flags = pkt.flags;
    if (out_payload && max_payload_len > 0 && !pkt.payload.empty()) {
        int copy_len = static_cast<int>(std::min<size_t>(pkt.payload.size(), static_cast<size_t>(max_payload_len)));
        std::memcpy(out_payload, pkt.payload.data(), static_cast<size_t>(copy_len));
        return copy_len;
    }
    return static_cast<int>(pkt.payload.size());
}
int storm_jaguar_netplay_set_relay_info(StormJaguarContext* ctx, int player_count, int ping_ms) {
    if (!ctx) return -1;
    ctx->netplay.set_relay_player_count(player_count, ping_ms);
    return 0;
}

} // extern "C"
