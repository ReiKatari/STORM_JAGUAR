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

    // 4. Stereo Panorama coefficient caching & level-0 bit-exact pass-through
    int16_t pcm[8] = {1000, -1000, 2000, -2000, 3000, -3000, 4000, -4000};
    int16_t orig[8];
    std::memcpy(orig, pcm, sizeof(pcm));
    storm::audio::StormStereoPanoramaState pan_state;
    storm::audio::storm_apply_stereo_panorama_s16(pcm, 4, 0, pan_state, 48000.0f, true);
    assert(std::memcmp(pcm, orig, sizeof(pcm)) == 0);
    storm::audio::storm_apply_stereo_panorama_s16(pcm, 4, 6, pan_state, 48000.0f, true);
    assert(pan_state.cached_sr_hz == 48000.0f);
    assert(pan_state.cached_alpha_bass > 0.0f && pan_state.cached_alpha_mid_hp > 0.0f);
    std::printf("[PARITY] storm_compiler_parity PASS\n");
}

static std::vector<uint8_t> make_synthetic_lynx_rom() {
    std::vector<uint8_t> rom(64 + 65536, 0x00);
    std::memcpy(rom.data(), "LYNX", 4);
    rom[4] = 0x00; rom[5] = 0x01;
    rom[8] = 0x01; rom[9] = 0x00;
    std::memcpy(rom.data() + 10, "STORMLYNXTEST", 13);
    std::memcpy(rom.data() + 42, "STORM", 5);
    return rom;
}

static std::vector<uint8_t> make_synthetic_jaguar_rom() {
    std::vector<uint8_t> rom(65536, 0x00);
    rom[0x0400] = 0x04; rom[0x0401] = 0x04; rom[0x0402] = 0x04; rom[0x0403] = 0x04;
    return rom;
}

int main() {
    std::printf("[SMOKE] STORM JAGUAR %s\n", storm_jaguar_version());
    assert(std::strcmp(storm_jaguar_version(), "1.0.2") == 0);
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
    std::printf("[SMOKE] PASS\n");
    return 0;
}
