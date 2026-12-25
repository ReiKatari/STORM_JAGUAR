package com.stormjaguar.emulator.ui

import com.stormjaguar.emulator.model.ConsoleSystem
import com.stormjaguar.emulator.model.JaguarCoreConfig
import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File

/**
 * Audit tests verifying Rules 21-24 across Android, Windows, and Native C++ core:
 * - Rule 21: Compact bottom-center Back button (38dp landscape / 42dp portrait) & full-height landscape menus
 * - Rule 22: 3-mode left-control cycling (D-Pad <-> Virtual Stick <-> Floating Stick) across all 6 JAGUAR systems
 * - Rule 23: Strictly Single-Player Touch Overlay (no 1P/2P toggle), full 2P gamepad + Netplay input bridge
 * - Rule 24: Auto-hide touch overlay ON by default + InputDeviceListener + Windows Rust XInput gamepad
 */
class EcosystemRules21To24Test {

    private fun resolveRepoRoot(): File {
        var cur: File? = File(".").canonicalFile
        while (cur != null) {
            if (File(cur, "app/build.gradle.kts").isFile && File(cur, "core/CMakeLists.txt").isFile) {
                return cur
            }
            cur = cur.parentFile
        }
        error("Could not locate STORM JAGUAR repository root from ${File(".").canonicalPath}")
    }

    @Test
    fun rule21LandscapeFullHeightAndCompactBackButtonWiredEverywhere() {
        val root = resolveRepoRoot()
        val wc = File(root, "app/src/main/java/com/stormjaguar/emulator/ui/common/WatermelonComponents.kt")
            .readText(Charsets.UTF_8)
        assertTrue(wc.contains("StormBackButtonLandscapeSize: Dp = 38.dp"))
        assertTrue(wc.contains("StormBackButtonSize: Dp = 42.dp"))
        assertTrue(wc.contains("StormBackButtonTopPadding: Dp = 5.dp"))
        assertTrue(wc.contains("StormBackButtonBottomPadding: Dp = 5.dp"))
        assertTrue(wc.contains("if (isLandscape) Modifier.fillMaxHeight()"))

        val pauseKt = File(root, "app/src/main/java/com/stormjaguar/emulator/ui/emulator/PauseMenuOverlay.kt")
            .readText(Charsets.UTF_8)
        assertTrue(pauseKt.contains("if (isLandscape) Modifier.fillMaxHeight() else Modifier"))
        assertTrue(pauseKt.contains("if (isLandscape) Modifier.weight(1f)"))
    }

    @Test
    fun rule22AllSixPlatformsSupportThreeLeftControlModes() {
        assertEquals(6, ConsoleSystem.entries.size)
        for (sys in ConsoleSystem.entries) {
            assertFalse("${sys.name} should not be an arcade system", sys.isArcadeSystem)
            assertEquals(listOf(0, 1, 2), sys.supportedLeftControlModes())
            assertEquals(1, sys.nextLeftControlMode(0))
            assertEquals(2, sys.nextLeftControlMode(1))
            assertEquals(0, sys.nextLeftControlMode(2))
        }
    }

    @Test
    fun rule23SinglePlayerOverlayOnlyAndSimultaneous2PlayerAndNetplayBridgeWired() {
        val root = resolveRepoRoot()

        val pauseKt = File(root, "app/src/main/java/com/stormjaguar/emulator/ui/emulator/PauseMenuOverlay.kt")
            .readText(Charsets.UTF_8)
        assertFalse("Pause menu must not expose 1P/2P virtual touch port toggle", pauseKt.contains("setActiveVirtualPort"))

        val winIndexHtml = File(root, "windows/ui/index.html").readText(Charsets.UTF_8)
        assertTrue("Missing Windows pauseOverlay", winIndexHtml.contains("id=\"pauseOverlay\""))
        val winAppJs = File(root, "windows/ui/app.js").readText(Charsets.UTF_8)
        assertTrue("Missing Windows togglePauseOverlay", winAppJs.contains("togglePauseOverlay"))
        assertFalse("Windows Pause overlay must not expose ActivePort toggle", winAppJs.contains("SetActiveVirtualPort"))

        val emuKt = File(root, "app/src/main/java/com/stormjaguar/emulator/ui/emulator/EmulatorActivity.kt")
            .readText(Charsets.UTF_8)
        assertTrue(emuKt.contains("NativeCore.nativeSetPlayerKeys(h, 0, p1)"))
        assertTrue(emuKt.contains("NativeCore.nativeSetPlayerKeys(h, 1, p2)"))
        assertFalse(emuKt.contains("if (vPort == 2) touchKeyMask"))

        val coreCpp = File(root, "core/src/storm_jaguar_core.cpp").readText(Charsets.UTF_8)
        assertTrue(coreCpp.contains("ctx->netplay.send_input_state"))
        assertTrue(coreCpp.contains("ctx->netplay.poll_remote_input"))
        assertTrue(coreCpp.contains("storm_jaguar_netplay_pop_outbound_packet"))

        val winInputRs = File(root, "windows/src/input.rs").readText(Charsets.UTF_8)
        assertTrue("Missing Rust XInput poll_all_ports", winInputRs.contains("pub fn poll_all_ports("))
        assertTrue("Missing Rust XInput deadzone threshold", winInputRs.contains("16000"))
        assertTrue("Missing Rust 4-port web_keys", winInputRs.contains("web_keys: [AtomicU32; 4]"))
        assertFalse("Windows input.rs must not expose active_virtual_port", winInputRs.contains("active_virtual_port"))
    }

    @Test
    fun rule24AutoHideTouchOverlayDefaultTrueAndGamepadListenersActive() {
        val cfg = JaguarCoreConfig()
        assertTrue("hideTouchOnGamepad must default to true", cfg.hideTouchOnGamepad)
        assertEquals(25, cfg.gamepadDeadzonePercent)

        val root = resolveRepoRoot()
        val emuKt = File(root, "app/src/main/java/com/stormjaguar/emulator/ui/emulator/EmulatorActivity.kt")
            .readText(Charsets.UTF_8)
        assertTrue(emuKt.contains("InputDeviceListener"))
        assertTrue(emuKt.contains("isPhysicalGamepadDevice"))
        assertTrue(emuKt.contains("refreshConnectedGamepadState"))

        val winModelsRs = File(root, "windows/src/models.rs").readText(Charsets.UTF_8)
        assertTrue("Windows overlay_visible must default to false", winModelsRs.contains("overlay_visible: false"))
        val winInputRs = File(root, "windows/src/input.rs").readText(Charsets.UTF_8)
        assertTrue("Windows connected_mask missing in input.rs", winInputRs.contains("pub fn connected_mask("))
        val winViewportJs = File(root, "windows/ui/viewport.js").readText(Charsets.UTF_8)
        assertTrue("Missing Windows viewport.js BTN_BITS", winViewportJs.contains("const BTN_BITS"))
    }
}
