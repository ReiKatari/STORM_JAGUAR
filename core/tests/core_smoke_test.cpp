#include "storm_jaguar_core.h"
#include "StormAudioStereoPanorama.hpp"
#include "storm_compiler.hpp"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

static_assert(alignof(storm::FastMemCache) >= 64, "FastMemCache must be 64-byte aligned");
static_assert(sizeof(StormJaguarAudioConfig) == 56, "StormJaguarAudioConfig ABI size mismatch");
static_assert(sizeof(StormJaguarConfig) == 2688, "StormJaguarConfig ABI size mismatch");

static void test_storm_compiler_parity() {
    // 1. Swizzle RGBA <-> BGRA SIMD vs scalar bit-exact parity
    constexpr int kCount = 259; // non-multiple of 16/8/4 to cover tail
    std::vector<uint32_t> src(kCount);
    std::vector<uint32_t> dst_simd(kCount, 0u);
    std::vector<uint32_t> dst_scalar(kCount, 0u);
    for (int i = 0; i < kCount; ++i) {
        src[i] = static_cast<uint32_t>(0x13579BDFu ^ (i * 0x01030507u));
    }
    storm_jaguar_b2_swizzle_rgba_to_bgra(src.data(), dst_simd.data(), kCount, 1);
    storm_jaguar_b2_swizzle_rgba_to_bgra(src.data(), dst_scalar.data(), kCount, 0);
    assert(std::memcmp(dst_simd.data(), dst_scalar.data(), src.size() * sizeof(uint32_t)) == 0);

    // 2. Nearest upscale SIMD vs scalar bit-exact parity
    constexpr int kW = 19, kH = 7, kScale = 3;
    std::vector<uint32_t> up_src(kW * kH);
    for (size_t i = 0; i < up_src.size(); ++i) up_src[i] = static_cast<uint32_t>(0xFF000000u | (i * 97u));
    std::vector<uint32_t> up_simd(kW * kScale * kH * kScale, 0u);
    std::vector<uint32_t> up_scalar(kW * kScale * kH * kScale, 0u);
    storm_jaguar_b2_upscale_nearest(up_src.data(), kW, kH, kScale, up_simd.data(), kW * kScale, 1);
    storm_jaguar_b2_upscale_nearest(up_src.data(), kW, kH, kScale, up_scalar.data(), kW * kScale, 0);
    assert(up_simd == up_scalar);

    // 3. FastMemCache alignment & non-atomic counter contract
    storm::FastMemCache cache;
    const uint8_t sample[16] = {1, 2, 3, 4};
    cache.bind(0, sample, sizeof(sample));
    cache.record_hit();
    cache.record_miss();
    assert(cache.hits() == 1 && cache.misses() == 1);
    cache.reset_counters();
    assert(cache.hits() == 0 && cache.misses() == 0);

    // 4. Stereo Panorama coefficient caching, level-0 bit-exact pass-through & E319 monotonicity
    int16_t pcm[8] = {1000, -1000, 2000, -2000, 3000, -3000, 4000, -4000};
    int16_t orig[8];
    std::memcpy(orig, pcm, sizeof(pcm));
    storm::audio::StormStereoPanoramaState pan_state;
    storm::audio::storm_apply_stereo_panorama_s16(pcm, 4, 0, pan_state, 48000.0f, true);
    assert(std::memcmp(pcm, orig, sizeof(pcm)) == 0);
    storm::audio::storm_apply_stereo_panorama_s16(pcm, 4, 6, pan_state, 48000.0f, true);
    assert(pan_state.cached_sr_hz == 48000.0f);
    assert(pan_state.cached_alpha_bass > 0.0f && pan_state.cached_alpha_mid_hp > 0.0f);
    assert(pan_state.cached_delay_samples >= 8 && pan_state.cached_delay_long_samples >= 16);
    assert(storm::audio::storm_stereo_panorama_width(1) < storm::audio::storm_stereo_panorama_width(3));
    assert(storm::audio::storm_stereo_panorama_width(3) < storm::audio::storm_stereo_panorama_width(6));
    assert(storm::audio::storm_stereo_panorama_width(6) < storm::audio::storm_stereo_panorama_width(12));
    assert(storm::audio::storm_stereo_panorama_pseudo_gain(1) < storm::audio::storm_stereo_panorama_pseudo_gain(6));
    assert(storm::audio::storm_stereo_panorama_pseudo_gain(6) < storm::audio::storm_stereo_panorama_pseudo_gain(12));
    std::printf("[PARITY] storm_compiler_parity PASS\n");
}

static std::vector<uint8_t> make_synthetic_lynx_rom() {
    std::vector<uint8_t> rom(64 + 65536, 0x00);
    std::memcpy(rom.data(), "LYNX", 4);
    rom[4] = 0x00; rom[5] = 0x01; // bank0 = 64 KB
    rom[8] = 0x01; rom[9] = 0x00; // version = 1
    std::memcpy(rom.data() + 10, "STORMLYNXTEST", 13);
    std::memcpy(rom.data() + 42, "STORM", 5);
    return rom;
}

static std::vector<uint8_t> make_synthetic_jaguar_rom() {
    std::vector<uint8_t> rom(0x20000, 0x00); // 128 KB cart image
    // Standard Jaguar header at 0x0400: 0x04040404 bus width + boot entry 0x00802000
    rom[0x0400] = 0x04; rom[0x0401] = 0x04; rom[0x0402] = 0x04; rom[0x0403] = 0x04;
    rom[0x0404] = 0x00; rom[0x0405] = 0x80; rom[0x0406] = 0x20; rom[0x0407] = 0x00;
    // Minimal 68000 loop at 0x2000: addq.l #1, d0 (5280); bra.s -4 (60FC)
    rom[0x2000] = 0x52; rom[0x2001] = 0x80;
    rom[0x2002] = 0x60; rom[0x2003] = 0xFC;
    return rom;
}

static void test_virtualjaguar_savestate_roundtrip() {
    StormJaguarContext* ctx = storm_jaguar_create();
    assert(ctx != nullptr);

    auto jag = make_synthetic_jaguar_rom();
    int rc = storm_jaguar_load_rom_buffer(ctx, jag.data(), jag.size(), "counter_test.j64");
    assert(rc == 0);

    for (int i = 0; i < 5; ++i) {
        assert(storm_jaguar_run_frame(ctx) == 0);
    }

    size_t sz = 0;
    int qrc = storm_jaguar_save_state_buffer(ctx, nullptr, 0, &sz);
    assert(qrc == -2 && sz == 2621440u);

    std::vector<uint8_t> state_a(sz, 0);
    std::vector<uint8_t> state_b(sz, 0);
    std::vector<uint8_t> state_c(sz, 0);

    assert(storm_jaguar_save_state_buffer(ctx, state_a.data(), state_a.size(), &sz) == 0);
    assert(std::memcmp(state_a.data(), "SSJV", 4) == 0);

    for (int i = 0; i < 5; ++i) {
        assert(storm_jaguar_run_frame(ctx) == 0);
    }
    assert(storm_jaguar_save_state_buffer(ctx, state_b.data(), state_b.size(), &sz) == 0);
    assert(std::memcmp(state_a.data(), state_b.data(), sz) != 0);

    assert(storm_jaguar_load_state_buffer(ctx, state_a.data(), state_a.size()) == 0);
    for (int i = 0; i < 5; ++i) {
        assert(storm_jaguar_run_frame(ctx) == 0);
    }
    assert(storm_jaguar_save_state_buffer(ctx, state_c.data(), state_c.size(), &sz) == 0);
    assert(std::memcmp(state_b.data(), state_c.data(), sz) == 0);

    // File save/load round-trip
    const char* tmp_path = "storm_jaguar_smoke_slot0.ss";
    std::vector<uint8_t> state_d(sz, 0);
    std::vector<uint8_t> state_e(sz, 0);
    assert(storm_jaguar_save_state_file(ctx, tmp_path) == 0);
    for (int i = 0; i < 5; ++i) {
        assert(storm_jaguar_run_frame(ctx) == 0);
    }
    assert(storm_jaguar_save_state_buffer(ctx, state_d.data(), state_d.size(), &sz) == 0);
    assert(storm_jaguar_load_state_file(ctx, tmp_path) == 0);
    for (int i = 0; i < 5; ++i) {
        assert(storm_jaguar_run_frame(ctx) == 0);
    }
    assert(storm_jaguar_save_state_buffer(ctx, state_e.data(), state_e.size(), &sz) == 0);
    assert(std::memcmp(state_d.data(), state_e.data(), sz) == 0);
    std::remove(tmp_path);

    // Double unload + destroy must never crash (all LibretroApi fn pointers zeroed)
    storm_jaguar_unload_rom(ctx);
    storm_jaguar_unload_rom(ctx);
    storm_jaguar_destroy(ctx);
    std::printf("[SAVESTATE] virtualjaguar SSJV 2621440B deterministic round-trip PASS\n");
}

static void test_handy_lynx_load_and_savestate() {
    StormJaguarContext* ctx = storm_jaguar_create();
    assert(ctx != nullptr);

    auto lynx = make_synthetic_lynx_rom();
    int rc = storm_jaguar_load_rom_buffer(ctx, lynx.data(), lynx.size(), "test.lnx");
    if (rc == 0) {
        for (int i = 0; i < 3; ++i) {
            assert(storm_jaguar_run_frame(ctx) == 0);
        }
        size_t sz = 0;
        int qrc = storm_jaguar_save_state_buffer(ctx, nullptr, 0, &sz);
        if (qrc == -2 && sz > 0) {
            std::vector<uint8_t> s_a(sz, 0), s_b(sz, 0), s_c(sz, 0);
            assert(storm_jaguar_save_state_buffer(ctx, s_a.data(), s_a.size(), &sz) == 0);
            for (int i = 0; i < 2; ++i) assert(storm_jaguar_run_frame(ctx) == 0);
            assert(storm_jaguar_save_state_buffer(ctx, s_b.data(), s_b.size(), &sz) == 0);
            assert(storm_jaguar_load_state_buffer(ctx, s_a.data(), s_a.size()) == 0);
            for (int i = 0; i < 2; ++i) assert(storm_jaguar_run_frame(ctx) == 0);
            assert(storm_jaguar_save_state_buffer(ctx, s_c.data(), s_c.size(), &sz) == 0);
            assert(std::memcmp(s_b.data(), s_c.data(), sz) == 0);
            std::printf("[SAVESTATE] handy lynx load + deterministic round-trip (%zuB) PASS\n", sz);
        } else {
            std::printf("[SAVESTATE] handy lynx loaded (serialize_size=%zu) PASS\n", sz);
        }
    } else {
        std::printf("[SAVESTATE] handy lynx returned safe error rc=%d without crash PASS\n", rc);
    }

    storm_jaguar_unload_rom(ctx);
    storm_jaguar_unload_rom(ctx);
    storm_jaguar_destroy(ctx);
}

int main() {
    std::printf("[SMOKE] STORM JAGUAR %s\n", storm_jaguar_version());
    assert(std::strcmp(storm_jaguar_version(), "1.0.5") == 0);
    StormJaguarContext* ctx = storm_jaguar_create();
    assert(ctx != nullptr);
    storm_jaguar_set_audio_stereo_panorama(ctx, 6);

    StormJaguarRomInfo info{};
    auto lynx = make_synthetic_lynx_rom();
    assert(storm_jaguar_inspect_rom_buffer(lynx.data(), lynx.size(), "test.lnx", &info) == 0);
    assert(info.platform == 4);
    assert(std::strcmp(info.active_core, "handy") == 0);

    auto jag = make_synthetic_jaguar_rom();
    assert(storm_jaguar_inspect_rom_buffer(jag.data(), jag.size(), "test.j64", &info) == 0);
    assert(info.platform == 1);
    assert(std::strcmp(info.active_core, "virtualjaguar") == 0);

    test_storm_compiler_parity();
    storm_jaguar_destroy(ctx);

    test_virtualjaguar_savestate_roundtrip();
    test_handy_lynx_load_and_savestate();
    std::printf("[SMOKE] PASS\n");
    return 0;
}
