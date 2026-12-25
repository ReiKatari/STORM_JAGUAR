package com.stormjaguar.emulator.ui

import androidx.compose.ui.geometry.Rect
import com.stormjaguar.emulator.data.JaguarPrefs
import com.stormjaguar.emulator.model.ConsoleSystem
import com.stormjaguar.emulator.ui.emulator.overlay.computeJaguarKeypadGeometry
import com.stormjaguar.emulator.ui.emulator.overlay.computeOverlayControlRects
import com.stormjaguar.emulator.ui.emulator.overlay.isJaguarKeypadNarrowViewport
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File

class JaguarOverlayGeometryTest {
    private data class Viewport(val wDp: Float, val hDp: Float, val density: Float = 3.0f)

    private val canonicalViewports = listOf(
        Viewport(360f, 640f),
        Viewport(360f, 800f),
        Viewport(915f, 412f),
        Viewport(800f, 360f),
        Viewport(1024f, 768f),
    )

    private fun resolveRepoRoot(): File {
        var cur: File? = File(System.getProperty("user.dir") ?: ".")
        while (cur != null) {
            if (File(cur, "app/src/main/res/values/strings.xml").isFile) return cur
            cur = cur.parentFile
        }
        error("Repository root not found")
    }

    private fun overlaps(a: Rect, b: Rect): Boolean =
        a.left < b.right && a.right > b.left && a.top < b.bottom && a.bottom > b.top

    @Test
    fun jaguarAndLynxOverlayControlsHaveZeroOverlapAcrossCanonicalViewports() {
        val systems = listOf(
            ConsoleSystem.JAGUAR,
            ConsoleSystem.JAGUAR_CD,
            ConsoleSystem.COJAG,
            ConsoleSystem.LYNX,
            ConsoleSystem.LYNX_II,
        )
        for (system in systems) {
            val profile = JaguarPrefs.defaultOverlayFor(system)
            val isLynx = system == ConsoleSystem.LYNX || system == ConsoleSystem.LYNX_II
            for (vp in canonicalViewports) {
                val wPx = vp.wDp * vp.density
                val hPx = vp.hDp * vp.density
                val r = computeOverlayControlRects(
                    width = wPx,
                    height = hPx,
                    system = system,
                    profile = profile,
                    densityPx = vp.density,
                )
                val dpadRect = Rect(
                    r.dpadCenter.x - r.dpadRadius,
                    r.dpadCenter.y - r.dpadRadius,
                    r.dpadCenter.x + r.dpadRadius,
                    r.dpadCenter.y + r.dpadRadius,
                )
                val selectRect = Rect(
                    r.selectCenter.x - r.selectW * 0.5f,
                    r.selectCenter.y - r.selectH * 0.5f,
                    r.selectCenter.x + r.selectW * 0.5f,
                    r.selectCenter.y + r.selectH * 0.5f,
                )
                val startRect = Rect(
                    r.startCenter.x - r.startW * 0.5f,
                    r.startCenter.y - r.startH * 0.5f,
                    r.startCenter.x + r.startW * 0.5f,
                    r.startCenter.y + r.startH * 0.5f,
                )
                assertFalse(
                    "dpad overlaps select on $system @ ${vp.wDp}x${vp.hDp}",
                    overlaps(dpadRect, selectRect),
                )
                assertFalse(
                    "select overlaps start on $system @ ${vp.wDp}x${vp.hDp}",
                    overlaps(selectRect, startRect),
                )
                if (!isLynx) {
                    val kp = computeJaguarKeypadGeometry(wPx, hPx, vp.density)
                    assertTrue("Expected 12 keypad keys", kp.keyLabels.size == 12)
                    assertFalse(
                        "keypad toggle overlaps dpad on $system @ ${vp.wDp}x${vp.hDp}",
                        overlaps(kp.toggleRect, dpadRect),
                    )
                    if (vp.wDp > vp.hDp) {
                        assertTrue(
                            "12-KEY toggle must dock in right wing (not TopCenter) on ${vp.wDp}x${vp.hDp}",
                            kp.toggleRect.center.x > wPx * 0.65f,
                        )
                        assertTrue(
                            "12-KEY panel must dock in right wing (not colliding with viewport) on ${vp.wDp}x${vp.hDp}",
                            kp.rect.center.x > wPx * 0.65f,
                        )
                    }
                }
            }
        }
    }

    @Test
    fun jaguarKeypadAutoCollapsesOnNarrowViewportsAndAuthenticControlsExist() {
        assertTrue(isJaguarKeypadNarrowViewport(360f, 640f))
        assertTrue(isJaguarKeypadNarrowViewport(360f, 800f))
        assertTrue(isJaguarKeypadNarrowViewport(800f, 360f))
        assertFalse(isJaguarKeypadNarrowViewport(1024f, 768f))

        val root = resolveRepoRoot()
        val overlay = File(
            root,
            "app/src/main/java/com/stormjaguar/emulator/ui/emulator/overlay/VirtualGamepadOverlay.kt",
        ).readText(Charsets.UTF_8)
        assertTrue(overlay.contains("keypad_12key"))
        assertTrue(overlay.contains("JaguarKeypad"))
        assertTrue(overlay.contains("OPT 1"))
        assertTrue(overlay.contains("OPT 2"))

        val bezel = File(
            root,
            "app/src/main/java/com/stormjaguar/emulator/ui/emulator/skin/ConsoleBezelOverlayView.kt",
        ).readText(Charsets.UTF_8)
        assertFalse(Regex("\\bleftW\\b").containsMatchIn(bezel))
    }
}
