cmake_minimum_required(VERSION 3.22)
project(storm_jaguar_core LANGUAGES C CXX)

# Portable sccache auto-detection for fast incremental rebuilds
if(NOT CMAKE_C_COMPILER_LAUNCHER)
    find_program(STORM_SCCACHE_EXE sccache)
    if(STORM_SCCACHE_EXE)
        set(CMAKE_C_COMPILER_LAUNCHER "${STORM_SCCACHE_EXE}")
        set(CMAKE_CXX_COMPILER_LAUNCHER "${STORM_SCCACHE_EXE}")
    endif()
endif()


set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    add_compile_options(/MP2 /wd4244 /wd4267 /wd4146 /wd4996)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS NOMINMAX WIN32_LEAN_AND_MEAN)
endif()

# ------------------------------------------------------------------------------
# 1. Virtual Jaguar libretro SHARED core (Atari Jaguar / Jaguar CD / Cojag)
# ------------------------------------------------------------------------------
set(VJ_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/virtualjaguar")
set(VJ_LIBCHDR_DIR "${VJ_DIR}/deps/libchdr")

set(VJ_SRC
    "${VJ_DIR}/libretro.c"
    "${VJ_DIR}/src/tom/blit_memo.c"
    "${VJ_DIR}/src/tom/blitter.c"
    "${VJ_DIR}/src/tom/blitter_compare.c"
    "${VJ_DIR}/src/tom/blitter_mmio.c"
    "${VJ_DIR}/src/jerry/dac.c"
    "${VJ_DIR}/src/jerry/dsp.c"
    "${VJ_DIR}/src/core/file.c"
    "${VJ_DIR}/src/tom/gpu.c"
    "${VJ_DIR}/src/core/jaguar.c"
    "${VJ_DIR}/src/jerry/jerry.c"
    "${VJ_DIR}/src/jerry/jlink.c"
    "${VJ_DIR}/src/jerry/jlink_tcp.c"
    "${VJ_DIR}/src/jerry/jlink_discover.c"
    "${VJ_DIR}/src/jerry/jlink_netpacket.c"
    "${VJ_DIR}/src/jerry/voicemodem.c"
    "${VJ_DIR}/src/jerry/voicechat.c"
    "${VJ_DIR}/src/jerry/uart.c"
    "${VJ_DIR}/src/tom/op.c"
    "${VJ_DIR}/src/tom/shadowfb.c"
    "${VJ_DIR}/src/tom/texdump.c"
    "${VJ_DIR}/src/tom/texreplace.c"
    "${VJ_DIR}/src/tom/tom.c"
    "${VJ_DIR}/src/cd/cdintf.c"
    "${VJ_DIR}/src/cd/cdrom.c"
    "${VJ_DIR}/src/cd/jagcd_bios.c"
    "${VJ_DIR}/src/cd/jagcd_cart.c"
    "${VJ_DIR}/src/cd/jagcd_hle.c"
    "${VJ_DIR}/src/core/biosdb.c"
    "${VJ_DIR}/src/core/bus_arbiter.c"
    "${VJ_DIR}/src/core/bus_profile.c"
    "${VJ_DIR}/src/core/cheat.c"
    "${VJ_DIR}/src/core/crc32.c"
    "${VJ_DIR}/src/core/perf_counters.c"
    "${VJ_DIR}/src/core/perf_iface.c"
    "${VJ_DIR}/src/core/crash_detect.c"
    "${VJ_DIR}/src/core/event.c"
    "${VJ_DIR}/src/jerry/eeprom.c"
    "${VJ_DIR}/src/core/filedb.c"
    "${VJ_DIR}/src/core/titledb.c"
    "${VJ_DIR}/src/core/titlehook.c"
    "${VJ_DIR}/src/core/hookfile.c"
    "${VJ_DIR}/src/m68000/cpustbl.c"
    "${VJ_DIR}/src/m68000/cpudefs.c"
    "${VJ_DIR}/src/m68000/cpuemu.c"
    "${VJ_DIR}/src/m68000/cpuextra.c"
    "${VJ_DIR}/src/m68000/m68kinterface.c"
    "${VJ_DIR}/src/m68000/readcpu.c"
    "${VJ_DIR}/src/bios/jagbios.c"
    "${VJ_DIR}/src/bios/jagbios_m.c"
    "${VJ_DIR}/src/bios/budboot/budboot.c"
    "${VJ_DIR}/src/bios/jagcdbios.c"
    "${VJ_DIR}/src/bios/jagdevcdbios.c"
    "${VJ_DIR}/src/jerry/joystick.c"
    "${VJ_DIR}/src/jerry/quadrature.c"
    "${VJ_DIR}/src/jerry/axistune.c"
    "${VJ_DIR}/src/jerry/inputdev.c"
    "${VJ_DIR}/src/jerry/paddle.c"
    "${VJ_DIR}/src/core/settings.c"
    "${VJ_DIR}/src/core/memtrack.c"
    "${VJ_DIR}/src/core/jaggd.c"
    "${VJ_DIR}/src/core/jaggd_fs.c"
    "${VJ_DIR}/src/core/nvmbios.c"
    "${VJ_DIR}/src/core/vjag_memory.c"
    "${VJ_DIR}/src/core/vjtrace.c"
    "${VJ_DIR}/src/core/vj_frontend_ext.c"
    "${VJ_DIR}/src/core/universalhdr.c"
    "${VJ_DIR}/src/jerry/wavetable.c"
    "${VJ_DIR}/src/debug/gdbstub.c"
    "${VJ_DIR}/src/debug/gdbtarget.c"
    "${VJ_DIR}/src/debug/vjdebug.c"
    "${VJ_DIR}/src/debug/gdbsock.c"
    "${VJ_DIR}/libretro-common/compat/compat_strcasestr.c"
    "${VJ_DIR}/libretro-common/encodings/encoding_utf.c"
    "${VJ_DIR}/libretro-common/compat/compat_snprintf.c"
    "${VJ_DIR}/libretro-common/compat/compat_strl.c"
    "${VJ_DIR}/libretro-common/compat/compat_posix_string.c"
    "${VJ_DIR}/libretro-common/compat/fopen_utf8.c"
    "${VJ_DIR}/libretro-common/streams/file_stream.c"
    "${VJ_DIR}/libretro-common/streams/file_stream_transforms.c"
    "${VJ_DIR}/libretro-common/string/stdstring.c"
    "${VJ_DIR}/libretro-common/vfs/vfs_implementation.c"
    "${VJ_DIR}/libretro-common/file/file_path.c"
    "${VJ_DIR}/libretro-common/file/file_path_io.c"
    "${VJ_DIR}/libretro-common/time/rtime.c"
)

if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64|ARM64" OR (ANDROID AND CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a"))
    list(APPEND VJ_SRC "${VJ_DIR}/src/tom/blitter_simd_neon.c")
    set(VJ_SIMD_DEF BLITTER_SIMD_NEON)
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|i[3-6]86|x86" OR (ANDROID AND CMAKE_ANDROID_ARCH_ABI STREQUAL "x86_64"))
    list(APPEND VJ_SRC "${VJ_DIR}/src/tom/blitter_simd_sse2.c")
    set(VJ_SIMD_DEF BLITTER_SIMD_SSE2)
else()
    list(APPEND VJ_SRC "${VJ_DIR}/src/tom/blitter_simd_scalar.c")
    set(VJ_SIMD_DEF BLITTER_SIMD_SCALAR)
endif()

add_library(storm_jaguar_libchdr STATIC "${VJ_LIBCHDR_DIR}/unity.c")
target_include_directories(storm_jaguar_libchdr PUBLIC
    "${VJ_LIBCHDR_DIR}/include"
    "${VJ_LIBCHDR_DIR}/deps/lzma-25.01/include"
    "${VJ_LIBCHDR_DIR}/deps/miniz-3.1.1"
    "${VJ_LIBCHDR_DIR}/deps/zstd-1.5.7"
)
target_compile_definitions(storm_jaguar_libchdr PRIVATE
    _7ZIP_ST MINIZ_DEFLATE_APIS WANT_RAW_DATA_SECTOR=1 WANT_SUBCODE=1 VERIFY_BLOCK_CRC=1
)
if(MSVC)
    target_compile_options(storm_jaguar_libchdr PRIVATE /wd4018 /wd4244 /wd4267 /wd4996)
else()
    set_source_files_properties("${VJ_LIBCHDR_DIR}/unity.c" PROPERTIES COMPILE_OPTIONS "-std=c99;-Wno-unused-function;-Wno-unused-variable")
endif()

add_library(storm_jaguar_vj SHARED ${VJ_SRC})
target_include_directories(storm_jaguar_vj PRIVATE
    "${VJ_DIR}"
    "${VJ_DIR}/src"
    "${VJ_DIR}/src/core"
    "${VJ_DIR}/src/tom"
    "${VJ_DIR}/src/jerry"
    "${VJ_DIR}/src/cd"
    "${VJ_DIR}/src/bios"
    "${VJ_DIR}/src/m68000"
    "${VJ_DIR}/src/debug"
    "${VJ_DIR}/libretro-common/include"
    "${VJ_LIBCHDR_DIR}/include"
    "${VJ_LIBCHDR_DIR}/deps/lzma-25.01/include"
    "${VJ_LIBCHDR_DIR}/deps/miniz-3.1.1"
    "${VJ_LIBCHDR_DIR}/deps/zstd-1.5.7"
)
target_compile_definitions(storm_jaguar_vj PRIVATE __LIBRETRO__ ${VJ_SIMD_DEF} HAVE_LIBCHDR=1 $<$<C_COMPILER_ID:MSVC>:INLINE=_inline> $<$<NOT:$<C_COMPILER_ID:MSVC>>:INLINE=inline>)
target_link_libraries(storm_jaguar_vj PRIVATE storm_jaguar_libchdr)
if(MSVC)
    target_compile_options(storm_jaguar_vj PRIVATE /wd4018 /wd4200 /wd4244 /wd4267 /wd4146 /wd4996 /wd4090 /wd4311 /wd4312 $<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/Gy>)
    target_link_options(storm_jaguar_vj PRIVATE $<$<NOT:$<CONFIG:Debug>>:/OPT:REF;/OPT:ICF>)
    target_link_libraries(storm_jaguar_vj PRIVATE ws2_32)
    set_target_properties(storm_jaguar_vj PROPERTIES PREFIX "" OUTPUT_NAME "storm_jaguar_vj")
else()
    target_compile_options(storm_jaguar_vj PRIVATE -std=gnu11 -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers -Wno-unused-function $<$<NOT:$<CONFIG:Debug>>:-O3;-fno-math-errno;-fno-trapping-math;-fomit-frame-pointer;-funroll-loops>)
    if(ANDROID)
        target_link_libraries(storm_jaguar_vj PRIVATE log m)
        target_link_options(storm_jaguar_vj PRIVATE "-Wl,-z,max-page-size=16384")
    endif()
endif()

# ------------------------------------------------------------------------------
# 2. Handy libretro SHARED core (Atari Lynx)
# ------------------------------------------------------------------------------
set(HANDY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/handy")
set(HANDY_COMMON_DIR "${HANDY_DIR}/libretro-common")
set(HANDY_SRC
    "${HANDY_DIR}/lynx/lynxdec.cpp"
    "${HANDY_DIR}/lynx/cart.cpp"
    "${HANDY_DIR}/lynx/memmap.cpp"
    "${HANDY_DIR}/lynx/mikie.cpp"
    "${HANDY_DIR}/lynx/ram.cpp"
    "${HANDY_DIR}/lynx/rom.cpp"
    "${HANDY_DIR}/lynx/susie.cpp"
    "${HANDY_DIR}/lynx/system.cpp"
    "${HANDY_DIR}/lynx/eeprom.cpp"
    "${HANDY_DIR}/libretro/libretro.cpp"
    "${HANDY_DIR}/blip/Blip_Buffer.cpp"
    "${HANDY_DIR}/blip/Stereo_Buffer.cpp"
    "${HANDY_COMMON_DIR}/compat/compat_posix_string.c"
    "${HANDY_COMMON_DIR}/compat/compat_snprintf.c"
    "${HANDY_COMMON_DIR}/compat/compat_strcasestr.c"
    "${HANDY_COMMON_DIR}/compat/compat_strl.c"
    "${HANDY_COMMON_DIR}/compat/fopen_utf8.c"
    "${HANDY_COMMON_DIR}/encodings/encoding_utf.c"
    "${HANDY_COMMON_DIR}/file/file_path.c"
    "${HANDY_COMMON_DIR}/file/file_path_io.c"
    "${HANDY_COMMON_DIR}/streams/file_stream.c"
    "${HANDY_COMMON_DIR}/streams/file_stream_transforms.c"
    "${HANDY_COMMON_DIR}/string/stdstring.c"
    "${HANDY_COMMON_DIR}/time/rtime.c"
    "${HANDY_COMMON_DIR}/vfs/vfs_implementation.c"
)

add_library(storm_jaguar_handy SHARED ${HANDY_SRC})
target_include_directories(storm_jaguar_handy PRIVATE
    "${HANDY_DIR}/lynx"
    "${HANDY_DIR}/libretro"
    "${HANDY_DIR}"
    "${HANDY_COMMON_DIR}/include"
)
target_compile_definitions(storm_jaguar_handy PRIVATE __LIBRETRO__ FRONTEND_SUPPORTS_RGB565 FRONTEND_SUPPORTS_XRGB8888 WANT_CRC32)
if(MSVC)
    target_compile_options(storm_jaguar_handy PRIVATE /wd4018 /wd4244 /wd4267 /wd4146 /wd4996 /wd4305 /wd4838 $<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/Gy>)
    target_link_options(storm_jaguar_handy PRIVATE $<$<NOT:$<CONFIG:Debug>>:/OPT:REF;/OPT:ICF>)
    set_target_properties(storm_jaguar_handy PROPERTIES PREFIX "" OUTPUT_NAME "storm_jaguar_handy")
else()
    target_compile_options(storm_jaguar_handy PRIVATE -Wno-unused-parameter -Wno-sign-compare -Wno-unused-function -Wno-narrowing $<$<NOT:$<CONFIG:Debug>>:-O3;-fno-math-errno;-fno-trapping-math;-fomit-frame-pointer;-funroll-loops>)
    if(ANDROID)
        target_link_libraries(storm_jaguar_handy PRIVATE log m)
        target_link_options(storm_jaguar_handy PRIVATE "-Wl,-z,max-page-size=16384")
    endif()
endif()

# ------------------------------------------------------------------------------
# 3. rcheevos static library (RetroAchievements hashing + runtime)
# ------------------------------------------------------------------------------
file(GLOB_RECURSE RCHEEVOS_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/api/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/hash/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/runtime/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/util/*.c"
)
add_library(rcheevos STATIC ${RCHEEVOS_SRC})
target_include_directories(rcheevos
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src"
)
target_compile_definitions(rcheevos PRIVATE RC_HASH_NO_DISC RC_HASH_NO_ENCRYPTED)
if(MSVC)
    target_compile_options(rcheevos PRIVATE /wd4244 /wd4267 /wd4996 $<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/Gy>)
else()
    target_compile_options(rcheevos PRIVATE $<$<NOT:$<CONFIG:Debug>>:-O3;-fno-math-errno;-fno-trapping-math;-fomit-frame-pointer>)
endif()

# ------------------------------------------------------------------------------
# 4. Oboe & libadrenotools (Android only)
# ------------------------------------------------------------------------------
if(ANDROID)
    option(STORM_ENABLE_ADRENOTOOLS "Enable libadrenotools custom Vulkan driver loader on arm64-v8a" ON)
    add_subdirectory(third_party/oboe EXCLUDE_FROM_ALL)
    if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" AND STORM_ENABLE_ADRENOTOOLS)
        add_subdirectory(third_party/libadrenotools EXCLUDE_FROM_ALL)
    endif()
endif()

# ------------------------------------------------------------------------------
# 5. Unified storm_jaguar_core shared library (dynamic libretro host)
# ------------------------------------------------------------------------------
set(STORM_CORE_SRC
    src/storm_jaguar_core.cpp
    src/storm_compiler.cpp
    src/storm_palettes.cpp
    src/storm_color_lut.cpp
    src/storm_audio_dsp.cpp
    src/storm_rewind.cpp
    src/storm_patcher.cpp
    src/storm_cheats.cpp
    src/storm_upscaler.cpp
    src/storm_mem_search.cpp
    src/storm_multiplayer.cpp
    src/storm_ra_runtime.cpp
    src/storm_netplay_transport.cpp
)

if(ANDROID)
    list(APPEND STORM_CORE_SRC
        jni/storm_jaguar_jni.cpp
        jni/storm_oboe_audio.cpp
        jni/storm_librashader.cpp
        jni/storm_gles3_renderer.cpp
        jni/storm_vulkan_renderer.cpp
        jni/storm_adpf.cpp
        jni/storm_cpu_policy.cpp
    )
endif()

add_library(storm_jaguar_core SHARED ${STORM_CORE_SRC})
target_include_directories(storm_jaguar_core
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/jni"
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/librashader"
        "${HANDY_COMMON_DIR}/include"
)
target_compile_definitions(storm_jaguar_core PRIVATE STORM_JAGUAR_EXPORTS)
if(MSVC)
    target_compile_options(storm_jaguar_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/Oy;/Gy>)
    target_link_options(storm_jaguar_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:/OPT:REF;/OPT:ICF>)
else()
    target_compile_options(storm_jaguar_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-O3;-fno-math-errno;-fno-trapping-math;-fomit-frame-pointer;-funroll-loops>)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(storm_jaguar_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-fvectorize;-fslp-vectorize>)
    endif()
endif()
target_link_libraries(storm_jaguar_core PRIVATE rcheevos)

if(ANDROID)
    target_link_libraries(storm_jaguar_core PRIVATE oboe GLESv3 EGL android log z dl)
    target_link_options(storm_jaguar_core PRIVATE "-Wl,-z,max-page-size=16384")
    if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" AND STORM_ENABLE_ADRENOTOOLS)
        target_link_libraries(storm_jaguar_core PRIVATE adrenotools)
        target_compile_definitions(storm_jaguar_core PRIVATE STORM_HAS_ADRENOTOOLS=1 STORM_ENABLE_ADRENOTOOLS=1)
    endif()
elseif(WIN32)
    target_link_libraries(storm_jaguar_core PRIVATE ws2_32 shlwapi)
    set_target_properties(storm_jaguar_core PROPERTIES PREFIX "" OUTPUT_NAME "storm_jaguar_core")
endif()

# ------------------------------------------------------------------------------
# 6. Native smoke test executable (Desktop)
# ------------------------------------------------------------------------------
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND NOT CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|aarch64")
    set_source_files_properties("src/storm_compiler.cpp" "src/storm_upscaler.cpp" PROPERTIES COMPILE_OPTIONS "/arch:AVX2")
endif()

if(NOT ANDROID)
    add_executable(core_smoke_test tests/core_smoke_test.cpp)
    target_include_directories(core_smoke_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/src")
    target_link_libraries(core_smoke_test PRIVATE storm_jaguar_core)
    add_dependencies(core_smoke_test storm_jaguar_vj storm_jaguar_handy)
endif()
