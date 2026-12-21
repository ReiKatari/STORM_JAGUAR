package com.stormjaguar.emulator.ui

import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File

class StormCompilerParityTest {
    private fun resolveRepoRoot(): File {
        var cur: File? = File(System.getProperty("user.dir") ?: ".")
        while (cur != null) {
            if (File(cur, "core/src/storm_compiler.hpp").isFile) return cur
            cur = cur.parentFile
        }
        error("Repository root not found")
    }

    @Test
    fun stormCompilerCacheLineAlignmentAndParityContractHold() {
        val root = resolveRepoRoot()
        val hpp = File(root, "core/src/storm_compiler.hpp").readText(Charsets.UTF_8)
        val cpp = File(root, "core/src/storm_compiler.cpp").readText(Charsets.UTF_8)
        val smoke = File(root, "core/tests/core_smoke_test.cpp").readText(Charsets.UTF_8)
        val cmake = File(root, "core/CMakeLists.txt").readText(Charsets.UTF_8)
        val panorama = File(root, "core/include/StormAudioStereoPanorama.hpp").readText(Charsets.UTF_8)
        val coreCpp = File(root, "core/src/storm_jaguar_core.cpp").readText(Charsets.UTF_8)

        assertTrue("FastMemCache must be 64-byte aligned", hpp.contains("alignas(64)"))
        assertFalse("hits_ must not use atomic fetch_add", cpp.contains("hits_.fetch_add"))
        assertFalse("misses_ must not use atomic fetch_add", cpp.contains("misses_.fetch_add"))
        assertTrue("C++ smoke test must run storm_compiler_parity", smoke.contains("storm_compiler_parity"))
        assertTrue("Stereo panorama must cache sample rate", panorama.contains("cached_sr_hz"))
        assertTrue("run_frame must reuse rewind_scratch", coreCpp.contains("rewind_scratch"))
        assertTrue("CMake must enable /Gy", cmake.contains("/Gy"))
        assertTrue("CMake must enable /OPT:REF", cmake.contains("/OPT:REF"))
        assertTrue("CMake must enable /OPT:ICF", cmake.contains("/OPT:ICF"))
        assertTrue("CMake must preserve max-page-size=16384", cmake.contains("max-page-size=16384"))
        assertTrue("CMake must preserve /MP2", cmake.contains("/MP2"))
        assertFalse("Global -ffast-math forbidden", cmake.contains("-ffast-math"))
        assertFalse("Global /fp:fast forbidden", cmake.contains("/fp:fast"))
    }
}
