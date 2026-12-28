#ifndef STORM_JAGUAR_CORE_H
#define STORM_JAGUAR_CORE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
  #if defined(STORM_JAGUAR_STATIC)
    #define STORM_JAGUAR_API
  #elif defined(STORM_JAGUAR_EXPORTS)
    #define STORM_JAGUAR_API __declspec(dllexport)
  #else
    #define STORM_JAGUAR_API __declspec(dllimport)
  #endif
#else
  #define STORM_JAGUAR_API __attribute__((visibility("default")))
#endif

#define STORM_JAGUAR_VERSION_STRING "1.0.11"

/* Key bitmask */
enum {
    STORM_KEY_A      = 1u << 0,
    STORM_KEY_B      = 1u << 1,
    STORM_KEY_SELECT = 1u << 2,
    STORM_KEY_START  = 1u << 3,
    STORM_KEY_RIGHT  = 1u << 4,
    STORM_KEY_LEFT   = 1u << 5,
    STORM_KEY_UP     = 1u << 6,
    STORM_KEY_DOWN   = 1u << 7,
    STORM_KEY_R      = 1u << 8,
    STORM_KEY_L      = 1u << 9,
    STORM_KEY_C      = 1u << 10,
    STORM_KEY_POWER  = 1u << 11,
    STORM_KEY_SHAKE  = 1u << 12,
};

/* Atari Jaguar 12-key keypad bitmask for storm_jaguar_set_keypad */
enum {
    STORM_JAG_KEYPAD_0    = 1u << 0,
    STORM_JAG_KEYPAD_1    = 1u << 1,
    STORM_JAG_KEYPAD_2    = 1u << 2,
    STORM_JAG_KEYPAD_3    = 1u << 3,
    STORM_JAG_KEYPAD_4    = 1u << 4,
    STORM_JAG_KEYPAD_5    = 1u << 5,
    STORM_JAG_KEYPAD_6    = 1u << 6,
    STORM_JAG_KEYPAD_7    = 1u << 7,
    STORM_JAG_KEYPAD_8    = 1u << 8,
    STORM_JAG_KEYPAD_9    = 1u << 9,
    STORM_JAG_KEYPAD_STAR = 1u << 10,
    STORM_JAG_KEYPAD_HASH = 1u << 11,
};

/* Platform identifiers (integer IDs preserved for C ABI binary compatibility) */
enum {
    STORM_PLATFORM_NONE      = 0,
    STORM_PLATFORM_JAGUAR    = 1,
    STORM_PLATFORM_JAGUAR_CD = 2,
    STORM_PLATFORM_COJAG     = 3,
    STORM_PLATFORM_LYNX      = 4,
    STORM_PLATFORM_LYNX_II   = 5,
};

/* Unified core routing (integer IDs preserved for C ABI binary compatibility) */
enum {
    STORM_CORE_UNIFIED        = 0,
    STORM_CORE_VIRTUAL_JAGUAR = 0,
    STORM_CORE_HANDY          = 1,
    STORM_CORE_COJAG_HLE      = 2,
};

/* Atari Jaguar / Lynx hardware model override */
enum {
    STORM_HW_MODEL_AUTO        = 0,
    STORM_HW_MODEL_JAGUAR_NTSC = 1,
    STORM_HW_MODEL_JAGUAR_PAL  = 2,
    STORM_HW_MODEL_JAGUAR_CD   = 3,
    STORM_HW_MODEL_COJAG       = 4,
    STORM_HW_MODEL_LYNX        = 5,
    STORM_HW_MODEL_LYNX_II     = 6,
};

/* Pixel output formats for storm_jaguar_copy_frame */
enum {
    STORM_PIXEL_FORMAT_RGBA8888 = 0,
    STORM_PIXEL_FORMAT_BGRA8888 = 1,
};

/* Color correction modes (SameBoy 7 modes + NBA GBA modes) */
enum {
    STORM_COLOR_CORRECTION_DISABLED        = 0,
    STORM_COLOR_CORRECTION_CORRECT_CURVES  = 1,
    STORM_COLOR_CORRECTION_MODERN_BALANCED = 2,
    STORM_COLOR_CORRECTION_MODERN_BOOST    = 3,
    STORM_COLOR_CORRECTION_REDUCE_CONTRAST = 4,
    STORM_COLOR_CORRECTION_LOW_CONTRAST    = 5,
    STORM_COLOR_CORRECTION_MODERN_ACCURATE = 6,
    STORM_COLOR_CORRECTION_GBA_AGB_AGS     = 7,
};

/* Video filter modes */
enum {
    STORM_VIDEO_FILTER_NEAREST        = 0,
    STORM_VIDEO_FILTER_BILINEAR       = 1,
    STORM_VIDEO_FILTER_LCD_GRID       = 2,
    STORM_VIDEO_FILTER_RGB_SUBPIXEL   = 3,
    STORM_VIDEO_FILTER_XBRZ_LITE      = 4,
    STORM_VIDEO_FILTER_CRT_SCANLINES  = 5,
    STORM_VIDEO_FILTER_SHARP_BILINEAR = 6,
    STORM_VIDEO_FILTER_FSR1           = 7,
    STORM_VIDEO_FILTER_FSR3           = 8,
};

/* FSR quality modes */
enum {
    STORM_FSR_QUALITY_QUALITY           = 0, /* 67% - 1.5x */
    STORM_FSR_QUALITY_BALANCED          = 1, /* 59% - 1.7x */
    STORM_FSR_QUALITY_PERFORMANCE       = 2, /* 50% - 2.0x */
    STORM_FSR_QUALITY_ULTRA_PERFORMANCE = 3, /* 33% - 3.0x */
};

/* Audio high-pass filter modes */
enum {
    STORM_AUDIO_HIGHPASS_OFF       = 0,
    STORM_AUDIO_HIGHPASS_ACCURATE  = 1,
    STORM_AUDIO_HIGHPASS_REMOVE_DC = 2,
};

/* Audio interpolation modes */
enum {
    STORM_AUDIO_INTERP_NEAREST = 0,
    STORM_AUDIO_INTERP_LINEAR  = 1,
    STORM_AUDIO_INTERP_HERMITE = 2,
};

/* Cartridge hardware capability flags */
enum {
    STORM_HW_RTC    = 1u << 0,
    STORM_HW_RUMBLE = 1u << 1,
    STORM_HW_SOLAR  = 1u << 2,
    STORM_HW_GYRO   = 1u << 3,
    STORM_HW_TILT   = 1u << 4,
    STORM_HW_JAGUAR_CD       = 1u << 5,
    STORM_HW_LYNX            = 1u << 6,
    STORM_HW_SHOCK           = 1u << 7,
    STORM_HW_JAGUAR_HOMEBREW = 1u << 9,
};

/* Memory regions for storm_jaguar_read_memory */
enum {
    STORM_MEM_CART_ROM = 0,
    STORM_MEM_CART_RAM = 1,
    STORM_MEM_WRAM     = 2,
    STORM_MEM_IWRAM    = 3,
    STORM_MEM_EWRAM    = 4,
    STORM_MEM_VRAM     = 5,
    STORM_MEM_OAM      = 6,
    STORM_MEM_HRAM     = 7,
    STORM_MEM_IO       = 8,
    STORM_MEM_SYSTEM_BUS = 9,
};

/* Resolution upscale algorithms (1x..4x internal upscaling) */
enum {
    STORM_UPSCALE_NONE      = 0,
    STORM_UPSCALE_XBRZ      = 1,
    STORM_UPSCALE_SCALE_EPX = 2,
    STORM_UPSCALE_MMPX      = 3,
    STORM_UPSCALE_LCD_HD    = 4,
    STORM_UPSCALE_CRT_HD    = 5,
};

/* RAM Cheat Finder comparison operators */
enum {
    STORM_SEARCH_EQ        = 0,
    STORM_SEARCH_NEQ       = 1,
    STORM_SEARCH_GT        = 2,
    STORM_SEARCH_LT        = 3,
    STORM_SEARCH_CHANGED   = 4,
    STORM_SEARCH_UNCHANGED = 5,
    STORM_SEARCH_INCREASED = 6,
    STORM_SEARCH_DECREASED = 7,
};

#define STORM_CORE_BRAND_NAME     "STORM CORE"
#define STORM_COMPILER_BRAND_NAME "STORM COMPILER"

/* Device Optimization Profiles (1.2.0: old & new device tuning) */
enum {
    STORM_OPT_LITE          = 0, /* Old / low-RAM / 32-bit devices */
    STORM_OPT_BALANCED      = 1, /* Balanced default */
    STORM_OPT_PERFORMANCE   = 2, /* High performance modern devices */
    STORM_OPT_HIGH_ACCURACY = 3, /* Maximum cycle accuracy */
};

/* STORM COMPILER execution modes */
enum {
    STORM_COMPILER_OFF           = 0, /* Scalar fallback / idle optimization disabled */
    STORM_COMPILER_COMPATIBILITY = 0, /* Compatibility (Safe): scalar + safe timing */
    STORM_COMPILER_BALANCED      = 1, /* Balanced: SIMD + safe idle loop detect + FastMem */
    STORM_COMPILER_PERFORMANCE   = 2, /* Performance (Turbo): SIMD + idle loop skip + FastMem */
    STORM_COMPILER_MAXIMUM       = 3, /* Legacy alias for Ultra */
    STORM_COMPILER_ULTRA         = 3, /* Ultra (STORM COMPILER Max): A64 JIT + SIMD + zero-copy + PBO */
    STORM_COMPILER_AUTO          = 4, /* Auto (Adaptive): automatic device/RAM scaling */
};

/* Multiplayer & Link Cable Modes (1.2.0) */
enum {
    STORM_LINK_NONE            = 0,
    STORM_LINK_LAN_HOST        = 1, /* GB/GBC 2P Serial or GBA 2-4P Multi-SIO TCP Host + UDP Discovery */
    STORM_LINK_LAN_CLIENT      = 2, /* Connect to LAN/Wi-Fi Host by IP:Port */
    STORM_LINK_WIRELESS_HOST   = 3, /* GBA Wireless Adapter (AGB-015 RFU) Host over LAN */
    STORM_LINK_WIRELESS_CLIENT = 4, /* GBA Wireless Adapter (AGB-015 RFU) Client over LAN */
    STORM_LINK_IR_HOST         = 5, /* GBC Infrared Link Host over LAN */
    STORM_LINK_IR_CLIENT       = 6, /* GBC Infrared Link Client over LAN */
    STORM_LINK_DOLPHIN_JOYBUS  = 7, /* Dolphin Emulator GameCube <-> GBA JoyBus Link */
    STORM_LINK_JAGLINK_CAPTURE = 8, /* JagLink / ComLynx capture sheet for PNG export */
    STORM_LINK_LOCAL_LOOPBACK  = 9, /* Local loopback / dual-window link test */
};

typedef struct StormJaguarContext StormJaguarContext;

typedef struct StormJaguarRomInfo {
    int      platform;
    char     title[64];
    char     game_code[16];
    char     maker[8];
    char     region[16];
    uint32_t crc32;
    char     md5[33];
    uint32_t rom_size;
    uint32_t hw_flags;
    char     active_core[16];
} StormJaguarRomInfo;

typedef struct StormJaguarAudioConfig {
    int   highpass_mode;
    int   interp_mode;
    float channel_volumes[6]; /* PSG1, PSG2, PSG3, PSG4, DMA_A, DMA_B */
    float master_volume;
    int   dynamic_rate_control;
    float drc_max_skew;
    int   target_sample_rate; /* default 48000 */
    int   audio_latency_ms;
    int   audio_stereo_panorama;
} StormJaguarAudioConfig;

typedef struct StormJaguarConfig {
    int      preferred_core_jaguar;
    int      preferred_core_jaguar_cd;
    int      preferred_core_cojag;
    int      hw_model;
    int      arcade_borders;
    int      color_correction_mode;
    int      display_palette_index;       /* 0..27, or -1 for custom_display_palette */
    uint32_t custom_display_palette[4];   /* 0x00RRGGBB */
    int      display_ghosting;            /* 0..100 */
    int      video_filter;                /* 0..8 */
    int      audio_highpass_mode;         /* 0..2 */
    int      audio_interp_mode;           /* 0..2 */
    float    channel_volumes[6];          /* Audio channels 0..5 */
    float    master_volume;               /* 0.0..2.0 */
    int      run_ahead_frames;            /* 0..2 */
    int      rewind_enabled;              /* 0 or 1 */
    int      rewind_buffer_mb;            /* e.g. 16 */
    int      rewind_interval;             /* frames between snapshots (default 1) */
    char     bios_jaguar_path[512];
    char     bios_jaguar_cd_path[512];
    char     bios_cojag_path[512];
    char     bios_lynx_path[512];
    int      skip_bios_intro;
    int      dynamic_rate_control;
    float    drc_max_skew;
    char     bios_lynx2_path[512];
    int      lynx_palette_index;
    int      audio_latency_ms;
    int      audio_stereo_panorama;
} StormJaguarConfig;

typedef struct StormJaguarLinkStatus {
    int  mode;
    int  connected;
    int  player_id;
    int  player_count;
    int  ping_ms;
    int  port;
    char room_name[64];
    char peer_info[128];
    char status_text[128];
} StormJaguarLinkStatus;

typedef struct StormJaguarLanRoom {
    char host_ip[64];
    int  port;
    int  mode;
    int  platform;
    int  player_count;
    int  max_players;
    char room_name[64];
    char game_title[64];
} StormJaguarLanRoom;

/* Lifecycle */
STORM_JAGUAR_API const char* storm_jaguar_version(void);
STORM_JAGUAR_API StormJaguarContext* storm_jaguar_create(void);
STORM_JAGUAR_API void storm_jaguar_destroy(StormJaguarContext* ctx);
STORM_JAGUAR_API void storm_jaguar_reset(StormJaguarContext* ctx);

/* Configuration */
STORM_JAGUAR_API void storm_jaguar_get_default_config(StormJaguarConfig* out_cfg);
STORM_JAGUAR_API int storm_jaguar_set_config(StormJaguarContext* ctx, const StormJaguarConfig* cfg);
STORM_JAGUAR_API int storm_jaguar_set_lynx_config(StormJaguarContext* ctx, const char* bios_lynx2_path, int palette_index);
STORM_JAGUAR_API int storm_jaguar_set_audio_config(StormJaguarContext* ctx, const StormJaguarAudioConfig* cfg);

/* ROM loading & inspection */
STORM_JAGUAR_API int storm_jaguar_load_rom_file(StormJaguarContext* ctx, const char* rom_path);
STORM_JAGUAR_API int storm_jaguar_load_rom_buffer(StormJaguarContext* ctx, const void* data, size_t size, const char* virtual_name);
STORM_JAGUAR_API void storm_jaguar_unload_rom(StormJaguarContext* ctx);
STORM_JAGUAR_API int storm_jaguar_inspect_rom_file(const char* rom_path, StormJaguarRomInfo* out_info);
STORM_JAGUAR_API int storm_jaguar_inspect_rom_buffer(const void* data, size_t size, const char* virtual_name, StormJaguarRomInfo* out_info);
STORM_JAGUAR_API int storm_jaguar_get_rom_info(const StormJaguarContext* ctx, StormJaguarRomInfo* out_info);

/* IPS/UPS/BPS soft patching */
STORM_JAGUAR_API int storm_jaguar_apply_patch_file(StormJaguarContext* ctx, const char* patch_path);
STORM_JAGUAR_API int storm_jaguar_apply_patch_buffer(const void* rom_data, size_t rom_size,
                                                 const void* patch_data, size_t patch_size,
                                                 uint8_t** out_patched, size_t* out_size);
STORM_JAGUAR_API void storm_jaguar_free_buffer(void* ptr);

/* Execution */
STORM_JAGUAR_API void storm_jaguar_set_keys(StormJaguarContext* ctx, uint32_t mask);
STORM_JAGUAR_API void storm_jaguar_set_player_keys(StormJaguarContext* ctx, int port, uint32_t mask);
STORM_JAGUAR_API void storm_jaguar_set_keypad(StormJaguarContext* ctx, int port, uint16_t key_mask);
STORM_JAGUAR_API void storm_jaguar_set_lightgun(StormJaguarContext* ctx, float norm_x, float norm_y, int trigger, int offscreen);
STORM_JAGUAR_API int storm_jaguar_run_frame(StormJaguarContext* ctx);
STORM_JAGUAR_API void storm_jaguar_set_fast_forward(StormJaguarContext* ctx, float mult);

/* Video */
STORM_JAGUAR_API int storm_jaguar_get_video_info(const StormJaguarContext* ctx, int* out_w, int* out_h, float* out_fps);
STORM_JAGUAR_API int storm_jaguar_copy_frame(StormJaguarContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format);
STORM_JAGUAR_API int storm_jaguar_get_raw_frame_rgba(const StormJaguarContext* ctx, const uint32_t** out_ptr, int* out_w, int* out_h);
STORM_JAGUAR_API int storm_jaguar_copy_raw_frame_rgba(const StormJaguarContext* ctx, uint32_t* dst, int max_pixels, int* out_w, int* out_h);

/* Audio */
STORM_JAGUAR_API int storm_jaguar_read_audio(StormJaguarContext* ctx, int16_t* dst_interleaved, int max_frames);
STORM_JAGUAR_API void storm_jaguar_set_audio_buffer_level(StormJaguarContext* ctx, float fill_ratio);
STORM_JAGUAR_API void storm_jaguar_set_audio_latency_ms(StormJaguarContext* ctx, int latency_ms);
STORM_JAGUAR_API void storm_jaguar_set_audio_stereo_panorama(StormJaguarContext* ctx, int level);
STORM_JAGUAR_API void storm_jaguar_set_rewind_active(StormJaguarContext* ctx, int active);
STORM_JAGUAR_API void storm_jaguar_flush_rewind_audio(StormJaguarContext* ctx);

/* Savestates & SRAM */
STORM_JAGUAR_API int storm_jaguar_save_state_file(StormJaguarContext* ctx, const char* path);
STORM_JAGUAR_API int storm_jaguar_load_state_file(StormJaguarContext* ctx, const char* path);
STORM_JAGUAR_API int storm_jaguar_save_state_buffer(StormJaguarContext* ctx, void* dst, size_t capacity, size_t* out_size);
STORM_JAGUAR_API int storm_jaguar_load_state_buffer(StormJaguarContext* ctx, const void* src, size_t size);
STORM_JAGUAR_API int storm_jaguar_save_sram_file(StormJaguarContext* ctx, const char* path);
STORM_JAGUAR_API int storm_jaguar_load_sram_file(StormJaguarContext* ctx, const char* path);
STORM_JAGUAR_API int storm_jaguar_is_sram_dirty(const StormJaguarContext* ctx);

/* Rewind */
STORM_JAGUAR_API int storm_jaguar_rewind_step(StormJaguarContext* ctx);
STORM_JAGUAR_API int storm_jaguar_rewind_step_speed(StormJaguarContext* ctx, float speed_mult);
STORM_JAGUAR_API int storm_jaguar_rewind_available_frames(const StormJaguarContext* ctx);

/* Sensors & Peripherals */
STORM_JAGUAR_API void storm_jaguar_set_solar_lux(StormJaguarContext* ctx, int lux_0_to_10);
STORM_JAGUAR_API void storm_jaguar_set_tilt(StormJaguarContext* ctx, float x, float y);
STORM_JAGUAR_API void storm_jaguar_set_gyro(StormJaguarContext* ctx, float z);
STORM_JAGUAR_API float storm_jaguar_get_rumble(const StormJaguarContext* ctx);
STORM_JAGUAR_API void storm_jaguar_set_rtc(StormJaguarContext* ctx, int use_host, int64_t epoch);

/* Cheats */
STORM_JAGUAR_API void storm_jaguar_cheats_clear(StormJaguarContext* ctx);
STORM_JAGUAR_API int storm_jaguar_cheat_add(StormJaguarContext* ctx, const char* name, const char* code, int enabled);

/* Memory & RetroAchievements */
STORM_JAGUAR_API size_t storm_jaguar_read_memory(const StormJaguarContext* ctx, int region, uint32_t addr, uint8_t* dst, size_t len);
STORM_JAGUAR_API int storm_jaguar_write_memory(StormJaguarContext* ctx, int region, uint32_t addr, const uint8_t* src, size_t len);
STORM_JAGUAR_API int storm_jaguar_compute_ra_hash(const char* rom_path, int platform, char* out_hash_33);
STORM_JAGUAR_API int storm_jaguar_compute_ra_hash_buffer(const void* data, size_t size, int platform, char* out_hash_33);
STORM_JAGUAR_API int storm_jaguar_get_loaded_ra_hash(const StormJaguarContext* ctx, char* out_hash_33);

/* Resolution Upscaling & Performance (1.1.0) */
STORM_JAGUAR_API void storm_jaguar_set_upscale(StormJaguarContext* ctx, int scale_1_to_4, int upscale_mode);
STORM_JAGUAR_API int storm_jaguar_get_upscaled_size(const StormJaguarContext* ctx, int* out_w, int* out_h);
STORM_JAGUAR_API int storm_jaguar_copy_upscaled_frame(StormJaguarContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format, int* out_w, int* out_h);
STORM_JAGUAR_API void storm_jaguar_set_performance(StormJaguarContext* ctx, int cpu_overclock_pct, int frame_skip);

/* RAM Cheat Finder (1.1.0) */
STORM_JAGUAR_API int storm_jaguar_mem_search_reset(StormJaguarContext* ctx, int region, int value_size_bytes);
STORM_JAGUAR_API int storm_jaguar_mem_search_filter(StormJaguarContext* ctx, int cmp_op, uint32_t target_value);
STORM_JAGUAR_API int storm_jaguar_mem_search_get_results(const StormJaguarContext* ctx, uint32_t* out_addrs, uint32_t* out_vals, int max_count);

/* Device Optimization, STORM COMPILER Telemetry & Full Multiplayer (1.2.0 / 2.4.0) */
typedef struct StormJaguarCompilerStats {
    int      enabled;
    int      mode;
    int      idle_opt_active;
    int      simd_enabled;
    uint64_t fastmem_hits;
    uint64_t fastmem_misses;
    uint64_t simd_frames_processed;
    uint64_t simd_rewind_blocks_scanned;
    uint64_t zero_copy_frames;
    double   avg_frame_time_us;
    char     compiler_name[32];
    char     core_name[32];
    char     simd_backend[32];
} StormJaguarCompilerStats;

STORM_JAGUAR_API void storm_jaguar_set_optimization_profile(StormJaguarContext* ctx, int profile);
STORM_JAGUAR_API void storm_jaguar_set_compiler_config(StormJaguarContext* ctx, int enabled, int mode);
STORM_JAGUAR_API int storm_jaguar_get_compiler_stats(const StormJaguarContext* ctx, StormJaguarCompilerStats* out_stats);
STORM_JAGUAR_API int storm_jaguar_resolve_compiler_mode(int mode);
STORM_JAGUAR_API int storm_jaguar_link_start(StormJaguarContext* ctx, int mode, const char* host_ip, int port, int clock_port, const char* room_name);
STORM_JAGUAR_API void storm_jaguar_link_stop(StormJaguarContext* ctx);
STORM_JAGUAR_API int storm_jaguar_link_get_status(const StormJaguarContext* ctx, StormJaguarLinkStatus* out_status);
STORM_JAGUAR_API int storm_jaguar_lan_discover(StormJaguarLanRoom* out_rooms, int max_rooms, int timeout_ms);
STORM_JAGUAR_API int storm_jaguar_printer_poll_image(StormJaguarContext* ctx, uint32_t* dst_rgba, int max_pixels, int* out_w, int* out_h);

/* Palette Info */
STORM_JAGUAR_API int storm_jaguar_get_display_palette_count(void);
STORM_JAGUAR_API const char* storm_jaguar_get_display_palette_name(int index);

/* RetroAchievements Hardcore Gatekeeper & Live Runtime (rcheevos 12.5.0) */
#define STORM_ERR_HARDCORE_BLOCKED (-10)

enum {
    STORM_RA_EVENT_NONE              = 0,
    STORM_RA_EVENT_ACH_TRIGGERED     = 1,
    STORM_RA_EVENT_ACH_PRIMED        = 2,
    STORM_RA_EVENT_ACH_UNPRIMED      = 3,
    STORM_RA_EVENT_ACH_MEASURED      = 4,
    STORM_RA_EVENT_LBOARD_STARTED    = 5,
    STORM_RA_EVENT_LBOARD_UPDATED    = 6,
    STORM_RA_EVENT_LBOARD_CANCELED   = 7,
    STORM_RA_EVENT_LBOARD_TRIGGERED  = 8,
    STORM_RA_EVENT_ACH_RESET         = 9,
};

typedef struct StormJaguarRaEvent {
    int      type;      /* STORM_RA_EVENT_* */
    uint32_t id;        /* Achievement or Leaderboard ID */
    int32_t  value;     /* Current measured value or leaderboard score */
    int32_t  target;    /* Measured target (for STORM_RA_EVENT_ACH_MEASURED) */
    char     formatted[64]; /* Formatted measured or leaderboard score text */
} StormJaguarRaEvent;

STORM_JAGUAR_API int storm_jaguar_set_hardcore_mode(StormJaguarContext* ctx, int enabled);
STORM_JAGUAR_API int storm_jaguar_get_hardcore_mode(const StormJaguarContext* ctx);

STORM_JAGUAR_API void storm_jaguar_ra_reset(StormJaguarContext* ctx);
STORM_JAGUAR_API void storm_jaguar_ra_clear_all(StormJaguarContext* ctx);
STORM_JAGUAR_API int  storm_jaguar_ra_activate_achievement(StormJaguarContext* ctx, uint32_t id, const char* memaddr);
STORM_JAGUAR_API void storm_jaguar_ra_deactivate_achievement(StormJaguarContext* ctx, uint32_t id);
STORM_JAGUAR_API int  storm_jaguar_ra_activate_leaderboard(StormJaguarContext* ctx, uint32_t id, const char* memaddr, const char* format);
STORM_JAGUAR_API void storm_jaguar_ra_deactivate_leaderboard(StormJaguarContext* ctx, uint32_t id);
STORM_JAGUAR_API int  storm_jaguar_ra_activate_rich_presence(StormJaguarContext* ctx, const char* script);
STORM_JAGUAR_API int  storm_jaguar_ra_poll_event(StormJaguarContext* ctx, StormJaguarRaEvent* out_event);
STORM_JAGUAR_API int  storm_jaguar_ra_get_rich_presence(StormJaguarContext* ctx, char* out_buf, int buf_size);
STORM_JAGUAR_API int  storm_jaguar_ra_get_achievement_measured(const StormJaguarContext* ctx, uint32_t id, uint32_t* out_val, uint32_t* out_target);
STORM_JAGUAR_API int  storm_jaguar_ra_get_achievement_state(const StormJaguarContext* ctx, uint32_t id);

STORM_JAGUAR_API int  storm_jaguar_ra_serialize_progress(const StormJaguarContext* ctx, uint8_t* dst, int capacity);
STORM_JAGUAR_API int  storm_jaguar_ra_deserialize_progress(StormJaguarContext* ctx, const uint8_t* src, int size);

STORM_JAGUAR_API int  storm_jaguar_ra_build_login_request(const char* username, const char* password, const char* api_token,
                                                      char* out_url, int url_cap, char* out_post, int post_cap);
STORM_JAGUAR_API int  storm_jaguar_ra_build_start_session_request(const char* username, const char* api_token, uint32_t game_id,
                                                              const char* game_hash, int hardcore,
                                                              char* out_url, int url_cap, char* out_post, int post_cap);
STORM_JAGUAR_API int  storm_jaguar_ra_build_award_request(const char* username, const char* api_token, uint32_t achievement_id,
                                                      int hardcore, const char* game_hash,
                                                      char* out_url, int url_cap, char* out_post, int post_cap);
STORM_JAGUAR_API int  storm_jaguar_ra_build_lboard_request(const char* username, const char* api_token, uint32_t lboard_id,
                                                       int32_t score, const char* game_hash,
                                                       char* out_url, int url_cap, char* out_post, int post_cap);
STORM_JAGUAR_API int  storm_jaguar_ra_build_ping_request(const char* username, const char* api_token, uint32_t game_id,
                                                     const char* rich_presence, const char* game_hash, int hardcore,
                                                     char* out_url, int url_cap, char* out_post, int post_cap);


/* Step B2 Unified Netplay (Local / LAN / Internet / Local-over-Internet) & SIMD */
enum {
    STORM_NETPLAY_MODE_NONE             = 0,
    STORM_NETPLAY_MODE_LOCAL            = 1,
    STORM_NETPLAY_MODE_LAN_HOST         = 2,
    STORM_NETPLAY_MODE_LAN_CLIENT       = 3,
    STORM_NETPLAY_MODE_INTERNET_HOST    = 4,
    STORM_NETPLAY_MODE_INTERNET_CLIENT  = 5,
    STORM_NETPLAY_MODE_LOCAL_NET_HOST   = 6,
    STORM_NETPLAY_MODE_LOCAL_NET_CLIENT = 7,
};

typedef struct StormNetplayStatus {
    int32_t  mode;
    int32_t  active;
    int32_t  connected;
    int32_t  player_slot;
    int32_t  player_count;
    int32_t  ping_ms;
    uint64_t tx_packets;
    uint64_t rx_packets;
    char     room_code[64];
    char     status_text[64];
} StormNetplayStatus;

typedef struct StormNetplayLanRoom {
    char     host_ip[64];
    uint16_t port;
    char     room_name[64];
    char     emulator[32];
    char     game_title[128];
    int32_t  player_count;
} StormNetplayLanRoom;

typedef int (*StormNetplayRelaySendCallback)(const char* room_code,
                                             uint32_t frame,
                                             uint16_t channel,
                                             uint8_t player_slot,
                                             uint8_t flags,
                                             const uint8_t* payload,
                                             uint16_t payload_len,
                                             void* user_data);

STORM_JAGUAR_API int  storm_jaguar_netplay_start_local(StormJaguarContext* ctx, const char* game_title);
STORM_JAGUAR_API int  storm_jaguar_netplay_start_lan_host(StormJaguarContext* ctx, const char* game_title, const char* room_name, uint16_t tcp_port);
STORM_JAGUAR_API int  storm_jaguar_netplay_start_lan_client(StormJaguarContext* ctx, const char* host_ip, uint16_t tcp_port);
STORM_JAGUAR_API int  storm_jaguar_netplay_start_internet(StormJaguarContext* ctx, int mode, const char* room_code, int player_slot,
                                        const char* game_title, StormNetplayRelaySendCallback relay_cb, void* user_data);
STORM_JAGUAR_API int  storm_jaguar_netplay_discover_lan(StormNetplayLanRoom* out_rooms, int max_rooms, int timeout_ms);
STORM_JAGUAR_API int  storm_jaguar_netplay_push_relay_packet(StormJaguarContext* ctx, uint32_t frame, uint16_t channel, uint8_t player_slot,
                                           uint8_t flags, const uint8_t* payload, uint16_t payload_len);
STORM_JAGUAR_API int  storm_jaguar_netplay_get_status(const StormJaguarContext* ctx, StormNetplayStatus* out_status);
STORM_JAGUAR_API void storm_jaguar_netplay_stop(StormJaguarContext* ctx);
STORM_JAGUAR_API int  storm_jaguar_netplay_send_input(StormJaguarContext* ctx, uint32_t frame, uint8_t player_slot, uint32_t pad_mask);
STORM_JAGUAR_API int  storm_jaguar_netplay_poll_input(StormJaguarContext* ctx, uint32_t* out_frame, uint8_t* out_player_slot, uint32_t* out_pad_mask);
STORM_JAGUAR_API int  storm_jaguar_netplay_pop_outbound_packet(StormJaguarContext* ctx, uint32_t* out_frame, uint16_t* out_channel,
                                                  uint8_t* out_player_slot, uint8_t* out_flags,
                                                  uint8_t* out_payload, int max_payload_len);
STORM_JAGUAR_API int  storm_jaguar_netplay_set_relay_info(StormJaguarContext* ctx, int player_count, int ping_ms);

STORM_JAGUAR_API const char* storm_jaguar_b2_detect_simd(int* out_hw_simd);
STORM_JAGUAR_API void storm_jaguar_b2_swizzle_rgba_to_bgra(const uint32_t* src, uint32_t* dst, int count, int use_simd);
STORM_JAGUAR_API void storm_jaguar_b2_upscale_nearest(const uint32_t* src, int sw, int sh, int scale, uint32_t* dst, int dst_stride_px, int use_simd);

#ifdef __cplusplus
}
#endif

#endif /* STORM_JAGUAR_CORE_H */
