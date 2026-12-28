package com.stormjaguar.emulator.ui.emulator.skin

import android.content.Context
import android.content.res.Configuration
import android.graphics.Paint
import android.graphics.Typeface
import androidx.annotation.StringRes
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.layout.BoxWithConstraints
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableIntStateOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.produceState
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.CornerRadius
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Rect
import androidx.compose.ui.geometry.RoundRect
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Canvas as ComposeCanvas
import androidx.compose.ui.graphics.ClipOp
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.ColorFilter
import androidx.compose.ui.graphics.ColorMatrix
import androidx.compose.ui.graphics.ImageBitmap
import androidx.compose.ui.graphics.ImageBitmapConfig
import androidx.compose.ui.graphics.Path
import androidx.compose.ui.graphics.StrokeCap
import androidx.compose.ui.graphics.asImageBitmap
import androidx.compose.ui.graphics.drawscope.CanvasDrawScope
import androidx.compose.ui.graphics.drawscope.DrawScope
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.graphics.drawscope.clipPath
import androidx.compose.ui.graphics.drawscope.drawIntoCanvas
import androidx.compose.ui.graphics.nativeCanvas
import androidx.compose.ui.graphics.toArgb
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.platform.LocalLayoutDirection
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.unit.IntOffset
import androidx.compose.ui.unit.IntSize
import com.stormjaguar.emulator.R
import com.stormjaguar.emulator.StormJaguarApplication
import com.stormjaguar.emulator.model.ConsoleSystem
import com.stormjaguar.emulator.model.ScreenRectConfig
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext
import kotlin.math.roundToInt

enum class JaguarSkinId(
    val key: String,
    val system: ConsoleSystem?,
    @StringRes val labelRes: Int,
) {
    NONE("none", null, R.string.skin_none),
    JAG_CLASSIC("jag_classic", ConsoleSystem.JAGUAR, R.string.skin_jag_classic),
    JAG_OBSIDIAN("jag_obsidian", ConsoleSystem.JAGUAR, R.string.skin_jag_obsidian),
    JAG_CRIMSON("jag_crimson", ConsoleSystem.JAGUAR, R.string.skin_jag_crimson),
    JAG_GOLD("jag_gold", ConsoleSystem.JAGUAR, R.string.skin_jag_gold),
    JAG_EMERALD("jag_emerald", ConsoleSystem.JAGUAR, R.string.skin_jag_emerald),
    JAG_CLEAR("jag_clear", ConsoleSystem.JAGUAR, R.string.skin_jag_clear),
    JAG_DENTAL("jag_dental", ConsoleSystem.JAGUAR, R.string.skin_jag_dental),
    JAG_ICE("jag_ice", ConsoleSystem.JAGUAR, R.string.skin_jag_ice),
    JAG_NEON("jag_neon", ConsoleSystem.JAGUAR, R.string.skin_jag_neon),
    JAG_64_GOLD("jag_64_gold", ConsoleSystem.JAGUAR, R.string.skin_jag_64_gold),
    JAG_PRO("jag_pro", ConsoleSystem.JAGUAR_HOMEBREW, R.string.skin_jag_pro),
    JAG_AURORA("jag_aurora", ConsoleSystem.JAGUAR, R.string.skin_jag_aurora),
    JAGCD_CLASSIC("jagcd_classic", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_classic),
    JAGCD_RUBY("jagcd_ruby", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_ruby),
    JAGCD_TEAL("jagcd_teal", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_teal),
    JAGCD_LIME("jagcd_lime", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_lime),
    JAGCD_AMBER("jagcd_amber", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_amber),
    JAGCD_VIOLET("jagcd_violet", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_violet),
    JAGCD_NAVY("jagcd_navy", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_navy),
    JAGCD_FROST("jagcd_frost", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_frost),
    JAGCD_EMERALD("jagcd_emerald", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_emerald),
    JAGCD_GOLD("jagcd_gold", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_gold),
    JAGCD_SILVER("jagcd_silver", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_silver),
    JAGCD_AURORA("jagcd_aurora", ConsoleSystem.JAGUAR_CD, R.string.skin_jagcd_aurora),
    COJAG_ARCADE("cojag_arcade", ConsoleSystem.COJAG, R.string.skin_cojag_arcade),
    COJAG_GLACIER("cojag_glacier", ConsoleSystem.COJAG, R.string.skin_cojag_glacier),
    COJAG_PEARL("cojag_pearl", ConsoleSystem.COJAG, R.string.skin_cojag_pearl),
    COJAG_ORANGE("cojag_orange", ConsoleSystem.COJAG, R.string.skin_cojag_orange),
    COJAG_CRIMSON("cojag_crimson", ConsoleSystem.COJAG, R.string.skin_cojag_crimson),
    COJAG_NAVY("cojag_navy", ConsoleSystem.COJAG, R.string.skin_cojag_navy),
    COJAG_COBALT("cojag_cobalt", ConsoleSystem.COJAG, R.string.skin_cojag_cobalt),
    COJAG_ONYX("cojag_onyx", ConsoleSystem.COJAG, R.string.skin_cojag_onyx),
    COJAG_PLATINUM("cojag_platinum", ConsoleSystem.COJAG, R.string.skin_cojag_platinum),
    COJAG_FLAME("cojag_flame", ConsoleSystem.COJAG, R.string.skin_cojag_flame),
    COJAG_ICE("cojag_ice", ConsoleSystem.COJAG, R.string.skin_cojag_ice),
    COJAG_CAB("cojag_cab", ConsoleSystem.COJAG, R.string.skin_cojag_cab),
    COJAG_GOLD("cojag_gold", ConsoleSystem.COJAG, R.string.skin_cojag_gold),
    COJAG_RED("cojag_red", ConsoleSystem.COJAG, R.string.skin_cojag_red),
    COJAG_SILVER("cojag_silver", ConsoleSystem.COJAG, R.string.skin_cojag_silver),
    COJAG_AURORA("cojag_aurora", ConsoleSystem.COJAG, R.string.skin_cojag_aurora),
    LYNX_CLASSIC("lynx_classic", ConsoleSystem.LYNX, R.string.skin_lynx_classic),
    LYNX_II_MATTE("lynx_ii_matte", ConsoleSystem.LYNX_II, R.string.skin_lynx_ii_matte),
    LYNX_COBALT("lynx_cobalt", ConsoleSystem.LYNX_II, R.string.skin_lynx_cobalt),
    LYNX_CRIMSON("lynx_crimson", ConsoleSystem.LYNX_II, R.string.skin_lynx_crimson),
    LYNX_GOLD("lynx_gold", ConsoleSystem.LYNX_II, R.string.skin_lynx_gold),
    LYNX_PEARL("lynx_pearl", ConsoleSystem.LYNX, R.string.skin_lynx_pearl),
    LYNX_INDIGO("lynx_indigo", ConsoleSystem.LYNX, R.string.skin_lynx_indigo),
    LYNX_CARBON("lynx_carbon", ConsoleSystem.LYNX_II, R.string.skin_lynx_carbon),
    LYNX_AURORA("lynx_aurora", ConsoleSystem.LYNX_II, R.string.skin_lynx_aurora),
    LYNX_CYBER("lynx_cyber", ConsoleSystem.LYNX_II, R.string.skin_lynx_cyber),
    LYNX_OBSIDIAN("lynx_obsidian", ConsoleSystem.LYNX_II, R.string.skin_lynx_obsidian);

    fun localizedLabel(@Suppress("UNUSED_PARAMETER") context: Context): String =
        StormJaguarApplication.appString(labelRes)

    @Composable
    fun localizedLabel(): String = stringResource(labelRes)

    companion object {
        fun forSystem(system: ConsoleSystem): List<JaguarSkinId> {
            return when (system) {
                ConsoleSystem.JAGUAR, ConsoleSystem.JAGUAR_HOMEBREW ->
                    entries.filter { it.system == ConsoleSystem.JAGUAR || it.system == ConsoleSystem.JAGUAR_HOMEBREW }
                ConsoleSystem.JAGUAR_CD -> entries.filter { it.system == ConsoleSystem.JAGUAR_CD }
                ConsoleSystem.COJAG -> entries.filter { it.system == ConsoleSystem.COJAG }
                ConsoleSystem.LYNX, ConsoleSystem.LYNX_II ->
                    entries.filter { it.system == ConsoleSystem.LYNX || it.system == ConsoleSystem.LYNX_II }
            } + listOf(NONE)
        }

        fun fromKey(key: String?, system: ConsoleSystem): JaguarSkinId {
            val found = entries.firstOrNull { it.key.equals(key, ignoreCase = true) }
            if (found == NONE) return NONE
            val allowed = forSystem(system)
            if (found != null && found in allowed) return found
            return when (system) {
                ConsoleSystem.JAGUAR_HOMEBREW -> JAG_PRO
                ConsoleSystem.JAGUAR -> JAG_CLASSIC
                ConsoleSystem.JAGUAR_CD -> JAGCD_CLASSIC
                ConsoleSystem.COJAG -> COJAG_ARCADE
                ConsoleSystem.LYNX -> LYNX_CLASSIC
                ConsoleSystem.LYNX_II -> LYNX_II_MATTE
            }
        }
    }
}

private enum class HardwareShellForm {
    CLASSIC_CONSOLE,
    COMPACT,
    ILLUMINATED,
    STUDIO_FRAME,
    NEXT_GEN_CONSOLE,
    ARCADE_DECK,
    PRO_CONSOLE,
    COMPACT_METAL,
    HANDHELD_MINI,
    AURORA,
}

private data class SkinColors(
    val bodyTop: Color,
    val bodyBottom: Color,
    val bezelOuter: Color,
    val bezelInner: Color,
    val accent: Color,
    val secondaryTrim: Color,
    val brandText: Color,
    val powerLed: Color,
    val form: HardwareShellForm,
    val translucent: Boolean = false,
    val metallic: Boolean = false,
    val title: String,
    val isDark: Boolean = true,
)

private fun resolvePalette(id: JaguarSkinId): SkinColors = when (id) {
    JaguarSkinId.JAG_CLASSIC -> SkinColors(Color(0xFF23262F), Color(0xFF101218), Color(0xFF3E4352), Color(0xFF1C1F27), Color(0xFFE11D48), Color(0xFF2563EB), Color(0xFFE2E8F0), Color(0xFFFF2442), HardwareShellForm.CLASSIC_CONSOLE, false, false, "ATARI JAGUAR", true)
    JaguarSkinId.JAG_OBSIDIAN -> SkinColors(Color(0xFF181A20), Color(0xFF0A0B0F), Color(0xFF334155), Color(0xFF0E1015), Color(0xFFEF4444), Color(0xFF1E293B), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.CLASSIC_CONSOLE, false, false, "ATARI JAGUAR", true)
    JaguarSkinId.JAG_CRIMSON -> SkinColors(Color(0xFFDC2626), Color(0xFF991B1B), Color(0xFF3D3F4A), Color(0xFF23252E), Color(0xFFFCA5A5), Color(0xFF1E3A8A), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.CLASSIC_CONSOLE, false, false, "ATARI JAGUAR", true)
    JaguarSkinId.JAG_GOLD -> SkinColors(Color(0xFFFACC15), Color(0xFFCA8A04), Color(0xFF3D3F4A), Color(0xFF22242C), Color(0xFF991B1B), Color(0xFF1E3A8A), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.ILLUMINATED, false, true, "ATARI JAGUAR", false)
    JaguarSkinId.JAG_EMERALD -> SkinColors(Color(0xFF16A34A), Color(0xFF14532D), Color(0xFF3B3E49), Color(0xFF21242D), Color(0xFF86EFAC), Color(0xFF1E3A8A), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.CLASSIC_CONSOLE, false, false, "ATARI JAGUAR", true)
    JaguarSkinId.JAG_CLEAR -> SkinColors(Color(0xFFC5D0DE), Color(0xFF8D9CB0), Color(0xFF5A6577), Color(0xFF252D3B), Color(0xFF8C1D4F), Color(0xFF1E40AF), Color(0xFFE2E8F0), Color(0xFFFF2442), HardwareShellForm.CLASSIC_CONSOLE, true, false, "ATARI JAGUAR", false)
    JaguarSkinId.JAG_DENTAL -> SkinColors(Color(0xFFE5E9F0), Color(0xFF9EA8B8), Color(0xFFCBD5E1), Color(0xFF475569), Color(0xFFF8FAFC), Color(0xFF334155), Color(0xFFF8FAFC), Color(0xFFEF4444), HardwareShellForm.COMPACT, false, true, "JAGUAR SHELL", false)
    JaguarSkinId.JAG_ICE -> SkinColors(Color(0xFF67D4F5), Color(0xFF0284C7), Color(0xFF334155), Color(0xFF141B29), Color(0xFF7DD3FC), Color(0xFF0369A1), Color(0xFFF0F9FF), Color(0xFFEF4444), HardwareShellForm.COMPACT, true, false, "ATARI JAGUAR", true)
    JaguarSkinId.JAG_NEON -> SkinColors(Color(0xFF4ADE80), Color(0xFF15803D), Color(0xFF27342B), Color(0xFF111A14), Color(0xFF86EFAC), Color(0xFF166534), Color(0xFFECFDF5), Color(0xFFEF4444), HardwareShellForm.COMPACT, true, false, "ATARI JAGUAR", true)
    JaguarSkinId.JAG_64_GOLD -> SkinColors(Color(0xFFF6D365), Color(0xFFB48119), Color(0xFFC4A045), Color(0xFF231D0F), Color(0xFF2DD4BF), Color(0xFF0D9488), Color(0xFFCCFBF1), Color(0xFF2DD4BF), HardwareShellForm.ILLUMINATED, false, true, "JAGUAR 64", false)
    JaguarSkinId.JAG_PRO -> SkinColors(Color(0xFFC4C2CC), Color(0xFF8B8899), Color(0xFF6D28D9), Color(0xFF231936), Color(0xFFA78BFA), Color(0xFF4C1D95), Color(0xFFEDE9FE), Color(0xFF22C55E), HardwareShellForm.STUDIO_FRAME, false, false, "JAGUAR PRO", false)
    JaguarSkinId.JAG_AURORA -> SkinColors(Color(0xFF0E1526), Color(0xFF050810), Color(0xFF00E5FF), Color(0xFF070A12), Color(0xFF00E5FF), Color(0xFF22C55E), Color(0xFFE0F2FE), Color(0xFF00E5FF), HardwareShellForm.AURORA, false, false, "STORM AURORA JAGUAR", true)
    JaguarSkinId.JAGCD_CLASSIC -> SkinColors(Color(0xFF282438), Color(0xFF111118), Color(0xFF475569), Color(0xFF0E111B), Color(0xFFC4B5FD), Color(0xFF3B0764), Color(0xFFF1F5F9), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, false, "JAGUAR CD", true)
    JaguarSkinId.JAGCD_RUBY -> SkinColors(Color(0xFFE11D6C), Color(0xFF9D174D), Color(0xFF2B222C), Color(0xFF111116), Color(0xFFF472B6), Color(0xFF831843), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, false, "JAGUAR CD", true)
    JaguarSkinId.JAGCD_TEAL -> SkinColors(Color(0xFF0EA5A4), Color(0xFF0F766E), Color(0xFF1F2B2E), Color(0xFF101317), Color(0xFF5EEAD4), Color(0xFF115E59), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, false, "JAGUAR CD", true)
    JaguarSkinId.JAGCD_LIME -> SkinColors(Color(0xFF84CC16), Color(0xFF4D7C0F), Color(0xFF23291E), Color(0xFF111312), Color(0xFFBEF264), Color(0xFF3F6212), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, false, "JAGUAR CD", false)
    JaguarSkinId.JAGCD_AMBER -> SkinColors(Color(0xFFFACC15), Color(0xFFD97706), Color(0xFF2A2618), Color(0xFF111114), Color(0xFFFEF08A), Color(0xFFB45309), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, false, "JAGUAR CD", false)
    JaguarSkinId.JAGCD_VIOLET -> SkinColors(Color(0xFF6D28D9), Color(0xFF3B0764), Color(0xFF241D33), Color(0xFF111118), Color(0xFFA78BFA), Color(0xFF2E1065), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, false, "JAGUAR CD", true)
    JaguarSkinId.JAGCD_NAVY -> SkinColors(Color(0xFF1D4ED8), Color(0xFF172554), Color(0xFF1E263D), Color(0xFF0E111B), Color(0xFF60A5FA), Color(0xFF1E3A8A), Color(0xFFEFF6FF), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, true, false, "JAGUAR CD", true)
    JaguarSkinId.JAGCD_FROST -> SkinColors(Color(0xFFD8E4F0), Color(0xFF9AB0C7), Color(0xFF3B4354), Color(0xFF14171F), Color(0xFFBAE6FD), Color(0xFF64748B), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, true, false, "JAGUAR CD", false)
    JaguarSkinId.JAGCD_EMERALD -> SkinColors(Color(0xFF22C55E), Color(0xFF14532D), Color(0xFF1B2B22), Color(0xFF0F1412), Color(0xFF86EFAC), Color(0xFF166534), Color(0xFFF0FDF4), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, true, false, "JAGUAR CD", true)
    JaguarSkinId.JAGCD_GOLD -> SkinColors(Color(0xFFFDE047), Color(0xFFEAB308), Color(0xFF2563EB), Color(0xFF141824), Color(0xFFEF4444), Color(0xFF1D4ED8), Color(0xFFFEF08A), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, true, "JAGUAR CD", false)
    JaguarSkinId.JAGCD_SILVER -> SkinColors(Color(0xFFE8D5A7), Color(0xFFA69062), Color(0xFF524B3B), Color(0xFF171512), Color(0xFFFDE68A), Color(0xFF78716C), Color(0xFFFFFBEB), Color(0xFFFF2442), HardwareShellForm.NEXT_GEN_CONSOLE, false, true, "JAGUAR CD", false)
    JaguarSkinId.JAGCD_AURORA -> SkinColors(Color(0xFF130B29), Color(0xFF070414), Color(0xFFA855F7), Color(0xFF090612), Color(0xFFA855F7), Color(0xFF00E5FF), Color(0xFFF3E8FF), Color(0xFFA855F7), HardwareShellForm.AURORA, false, false, "STORM AURORA JAGCD", true)
    JaguarSkinId.COJAG_ARCADE -> SkinColors(Color(0xFF5A52C8), Color(0xFF342E8A), Color(0xFFCBD5E1), Color(0xFF1A1D26), Color(0xFF94A3B8), Color(0xFFCBD5E1), Color(0xFFE2E8F0), Color(0xFF22C55E), HardwareShellForm.ARCADE_DECK, false, false, "ATARI COJAG", true)
    JaguarSkinId.COJAG_GLACIER -> SkinColors(Color(0xFFB5D2E3), Color(0xFF749AB2), Color(0xFFE2E8F0), Color(0xFF1E2430), Color(0xFFE0F2FE), Color(0xFFCBD5E1), Color(0xFFF8FAFC), Color(0xFF22C55E), HardwareShellForm.ARCADE_DECK, true, false, "ATARI COJAG", false)
    JaguarSkinId.COJAG_PEARL -> SkinColors(Color(0xFFF4F7FA), Color(0xFFD1DAE5), Color(0xFFCBD5E1), Color(0xFF242833), Color(0xFF94A3B8), Color(0xFFE2E8F0), Color(0xFFF8FAFC), Color(0xFF22C55E), HardwareShellForm.ARCADE_DECK, false, false, "ATARI COJAG", false)
    JaguarSkinId.COJAG_ORANGE -> SkinColors(Color(0xFFFB7A1A), Color(0xFFC2410C), Color(0xFFE5E7EB), Color(0xFF1C1D24), Color(0xFFFED7AA), Color(0xFFCBD5E1), Color(0xFFFFF7ED), Color(0xFF22C55E), HardwareShellForm.ARCADE_DECK, false, false, "ATARI COJAG", false)
    JaguarSkinId.COJAG_CRIMSON -> SkinColors(Color(0xFFEC4899), Color(0xFF9D174D), Color(0xFFE2E8F0), Color(0xFF1F1926), Color(0xFFFBCFE8), Color(0xFFE2E8F0), Color(0xFFFDF2F8), Color(0xFF22C55E), HardwareShellForm.ARCADE_DECK, true, false, "ATARI COJAG", true)
    JaguarSkinId.COJAG_NAVY -> SkinColors(Color(0xFF1E40AF), Color(0xFF172554), Color(0xFF94A3B8), Color(0xFF101524), Color(0xFF60A5FA), Color(0xFF64748B), Color(0xFFDBEAFE), Color(0xFF22C55E), HardwareShellForm.ARCADE_DECK, true, false, "ATARI COJAG", true)
    JaguarSkinId.COJAG_COBALT -> SkinColors(Color(0xFF2563EB), Color(0xFF162C75), Color(0xFF1E293B), Color(0xFF111520), Color(0xFF60A5FA), Color(0xFF0F172A), Color(0xFFDBEAFE), Color(0xFF22C55E), HardwareShellForm.PRO_CONSOLE, false, true, "ATARI COJAG", true)
    JaguarSkinId.COJAG_ONYX -> SkinColors(Color(0xFF2A2B31), Color(0xFF111216), Color(0xFF3F3F46), Color(0xFF0C0D10), Color(0xFFA1A1AA), Color(0xFF18181B), Color(0xFFF4F4F5), Color(0xFF22C55E), HardwareShellForm.PRO_CONSOLE, false, true, "ATARI COJAG", true)
    JaguarSkinId.COJAG_PLATINUM -> SkinColors(Color(0xFFE4E7EC), Color(0xFFA5AEBC), Color(0xFF64748B), Color(0xFF1C2029), Color(0xFFF8FAFC), Color(0xFF334155), Color(0xFFF8FAFC), Color(0xFF22C55E), HardwareShellForm.PRO_CONSOLE, false, true, "ATARI COJAG", false)
    JaguarSkinId.COJAG_FLAME -> SkinColors(Color(0xFFDC2626), Color(0xFF7F1D1D), Color(0xFF27272A), Color(0xFF131114), Color(0xFFFCA5A5), Color(0xFF450A0A), Color(0xFFFEF2F2), Color(0xFF22C55E), HardwareShellForm.PRO_CONSOLE, false, true, "ATARI COJAG", true)
    JaguarSkinId.COJAG_ICE -> SkinColors(Color(0xFF93C5FD), Color(0xFF3B82F6), Color(0xFF334155), Color(0xFF141B29), Color(0xFFDBEAFE), Color(0xFF1D4ED8), Color(0xFFEFF6FF), Color(0xFF22C55E), HardwareShellForm.PRO_CONSOLE, false, true, "ATARI COJAG", false)
    JaguarSkinId.COJAG_CAB -> SkinColors(Color(0xFFD5D4CE), Color(0xFFA7A6A0), Color(0xFF262626), Color(0xFF141414), Color(0xFFDC2626), Color(0xFF1F2937), Color(0xFFDC2626), Color(0xFF22C55E), HardwareShellForm.PRO_CONSOLE, false, false, "COJAG CAB", false)
    JaguarSkinId.COJAG_GOLD -> SkinColors(Color(0xFFECC94B), Color(0xFF9A6B12), Color(0xFF451A03), Color(0xFF14110B), Color(0xFFFEF08A), Color(0xFF78350F), Color(0xFFFEF08A), Color(0xFF22C55E), HardwareShellForm.PRO_CONSOLE, false, true, "ATARI COJAG", false)
    JaguarSkinId.COJAG_RED -> SkinColors(Color(0xFF991B1B), Color(0xFF560A0A), Color(0xFFF5D061), Color(0xFF1C1008), Color(0xFFFDE047), Color(0xFFD4AF37), Color(0xFFFEF08A), Color(0xFF38BDF8), HardwareShellForm.COMPACT_METAL, false, true, "ATARI COJAG", true)
    JaguarSkinId.COJAG_SILVER -> SkinColors(Color(0xFFD4D8DF), Color(0xFF8C94A2), Color(0xFF27272A), Color(0xFF0D0E12), Color(0xFFF8FAFC), Color(0xFF18181B), Color(0xFFF8FAFC), Color(0xFF38BDF8), HardwareShellForm.COMPACT_METAL, false, true, "ATARI COJAG", false)
    JaguarSkinId.COJAG_AURORA -> SkinColors(Color(0xFF0D1429), Color(0xFF050814), Color(0xFF00E5FF), Color(0xFF070B16), Color(0xFF00E5FF), Color(0xFF7C3AED), Color(0xFFE0F2FE), Color(0xFF00E5FF), HardwareShellForm.AURORA, false, false, "STORM AURORA COJAG", true)
    JaguarSkinId.LYNX_CLASSIC -> SkinColors(Color(0xFF334155), Color(0xFF1E293B), Color(0xFF475569), Color(0xFF0F172A), Color(0xFFEF4444), Color(0xFF0284C7), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.HANDHELD_MINI, false, false, "ATARI LYNX", true)
    JaguarSkinId.LYNX_II_MATTE -> SkinColors(Color(0xFF262A34), Color(0xFF0E1015), Color(0xFF475569), Color(0xFF090B0F), Color(0xFF38BDF8), Color(0xFF1E293B), Color(0xFFE2E8F0), Color(0xFF38BDF8), HardwareShellForm.HANDHELD_MINI, false, true, "ATARI LYNX II", true)
    JaguarSkinId.LYNX_COBALT -> SkinColors(Color(0xFF4BB3F7), Color(0xFF1D7EC2), Color(0xFF334155), Color(0xFF141D2E), Color(0xFFFDE047), Color(0xFF0284C7), Color(0xFFF8FAFC), Color(0xFFFF2442), HardwareShellForm.HANDHELD_MINI, false, false, "ATARI LYNX", true)
    JaguarSkinId.LYNX_CRIMSON -> SkinColors(Color(0xFFDC2626), Color(0xFF7F1D1D), Color(0xFF27272A), Color(0xFF131114), Color(0xFFFCA5A5), Color(0xFF450A0A), Color(0xFFFEF2F2), Color(0xFFFF2442), HardwareShellForm.HANDHELD_MINI, false, false, "ATARI LYNX", true)
    JaguarSkinId.LYNX_GOLD -> SkinColors(Color(0xFFFDE047), Color(0xFFD97706), Color(0xFF27272A), Color(0xFF141418), Color(0xFFF43F5E), Color(0xFFCA8A04), Color(0xFFFEF9C3), Color(0xFFFF2442), HardwareShellForm.HANDHELD_MINI, false, true, "ATARI LYNX", false)
    JaguarSkinId.LYNX_PEARL -> SkinColors(Color(0xFFFDF8F0), Color(0xFFDDD6CC), Color(0xFF3B82F6), Color(0xFF1E293B), Color(0xFFEF4444), Color(0xFF2563EB), Color(0xFFF8FAFC), Color(0xFF38BDF8), HardwareShellForm.HANDHELD_MINI, false, true, "ATARI LYNX", false)
    JaguarSkinId.LYNX_INDIGO -> SkinColors(Color(0xFF6366F1), Color(0xFF312E81), Color(0xFF94A3B8), Color(0xFF13152A), Color(0xFFA5B4FC), Color(0xFF4F46E5), Color(0xFFE0E7FF), Color(0xFF22C55E), HardwareShellForm.HANDHELD_MINI, true, false, "ATARI LYNX", true)
    JaguarSkinId.LYNX_CARBON -> SkinColors(Color(0xFF1F242D), Color(0xFF0A0C10), Color(0xFF3F3F46), Color(0xFF08090C), Color(0xFF94A3B8), Color(0xFF1E293B), Color(0xFFE2E8F0), Color(0xFF38BDF8), HardwareShellForm.HANDHELD_MINI, false, true, "ATARI LYNX II", true)
    JaguarSkinId.LYNX_AURORA -> SkinColors(Color(0xFF0D1529), Color(0xFF040812), Color(0xFF00E5FF), Color(0xFF070B16), Color(0xFF00E5FF), Color(0xFFA855F7), Color(0xFFE0F2FE), Color(0xFF00E5FF), HardwareShellForm.AURORA, false, false, "STORM AURORA LYNX", true)
    JaguarSkinId.LYNX_CYBER -> SkinColors(Color(0xFF180D2B), Color(0xFF080412), Color(0xFFFF2E93), Color(0xFF0B0616), Color(0xFF00F5D4), Color(0xFFFF2E93), Color(0xFFFCE7F3), Color(0xFF00F5D4), HardwareShellForm.AURORA, false, false, "STORM CYBER LYNX", true)
    JaguarSkinId.LYNX_OBSIDIAN -> SkinColors(Color(0xFF1B1917), Color(0xFF0A0908), Color(0xFFF59E0B), Color(0xFF110E09), Color(0xFFFBBF24), Color(0xFFD97706), Color(0xFFFEF3C7), Color(0xFFFBBF24), HardwareShellForm.HANDHELD_MINI, false, true, "STORM OBSIDIAN LYNX", true)
    JaguarSkinId.NONE -> SkinColors(Color(0xFF0D1429), Color(0xFF050814), Color(0xFF00E5FF), Color(0xFF070B16), Color(0xFF00E5FF), Color(0xFF7C3AED), Color(0xFFE0F2FE), Color(0xFF00E5FF), HardwareShellForm.AURORA, false, false, "STORM AURORA ULTRA", true)
}

/**
 * Computes exact game viewport rectangle inside container (containerW x containerH),
 * supporting all 5 screen modes:
 * 0 = Inside 3D Skin, 1 = Max Aspect Fit, 2 = Fullscreen 100% Fill, 3 = Integer Pixel-Perfect, 4 = Free Custom.
 */
fun computeGameViewportRect(
    containerW: Int,
    containerH: Int,
    @Suppress("UNUSED_PARAMETER") system: ConsoleSystem,
    skinId: JaguarSkinId,
    aspectMode: Int,
    nativeW: Int,
    nativeH: Int,
    customScreen: ScreenRectConfig? = null,
    safeLeftPx: Float = 0f,
    safeTopPx: Float = 0f,
    safeRightPx: Float = 0f,
    safeBottomPx: Float = 0f,
): Rect {
    val rotated = customScreen != null && (customScreen.rotationDeg == 90 || customScreen.rotationDeg == 270)
    val srcW = (if (rotated) nativeH else nativeW).coerceAtLeast(64).toFloat()
    val srcH = (if (rotated) nativeW else nativeH).coerceAtLeast(64).toFloat()
    val isLynx = system == ConsoleSystem.LYNX || system == ConsoleSystem.LYNX_II
    val baseDar = if (isLynx) (160f / 102f) else (4f / 3f)
    val srcAspect = if (rotated) (1f / baseDar) else baseDar
    val cw = (containerW.toFloat() - safeLeftPx - safeRightPx).coerceAtLeast(64f)
    val ch = (containerH.toFloat() - safeTopPx - safeBottomPx).coerceAtLeast(64f)
    val originX = safeLeftPx
    val originY = safeTopPx
    val isLandscape = containerW > containerH

    if (customScreen != null && (customScreen.useCustom || customScreen.screenPreset == 4)) {
        val boxW = cw * customScreen.widthFraction.coerceIn(0.20f, 1.0f)
        val boxH = ch * customScreen.heightFraction.coerceIn(0.20f, 1.0f)
        var targetW: Float
        var targetH: Float
        when (customScreen.aspectMode) {
            2, 3 -> {
                targetW = boxW
                targetH = boxH
            }
            1 -> {
                val intScale = minOf((boxW / srcW).toInt(), (boxH / srcH).toInt()).coerceAtLeast(1)
                targetW = srcW * intScale
                targetH = srcH * intScale
            }
            else -> {
                if (boxW / boxH > srcAspect) {
                    targetH = boxH
                    targetW = targetH * srcAspect
                } else {
                    targetW = boxW
                    targetH = targetW / srcAspect
                }
            }
        }
        val cx = cw * customScreen.centerX.coerceIn(0.05f, 0.95f)
        val cy = ch * customScreen.centerY.coerceIn(0.05f, 0.95f)
        val left = originX + (cx - targetW / 2f).coerceIn(0f, (cw - targetW).coerceAtLeast(0f))
        val top = originY + (cy - targetH / 2f).coerceIn(0f, (ch - targetH).coerceAtLeast(0f))
        return Rect(left, top, left + targetW, top + targetH)
    }

    val preset = customScreen?.screenPreset ?: 0
    val effAspect = customScreen?.aspectMode ?: aspectMode

    if (preset == 2 || (skinId == JaguarSkinId.NONE && effAspect == 2)) {
        return Rect(0f, 0f, containerW.toFloat().coerceAtLeast(1f), containerH.toFloat().coerceAtLeast(1f))
    }

    if (preset == 1) {
        val maxFitW = if (isLandscape) (if (isLynx) (cw * 0.64f) else containerW.toFloat()).coerceAtLeast(64f) else cw * 0.96f
        val maxFitH = if (isLandscape) containerH.toFloat().coerceAtLeast(64f) else ch * 0.44f
        var targetW: Float
        var targetH: Float
        if (maxFitW / maxFitH > srcAspect) {
            targetH = maxFitH
            targetW = targetH * srcAspect
        } else {
            targetW = maxFitW
            targetH = targetW / srcAspect
        }
        if (effAspect == 1) {
            val intScale = minOf((targetW / srcW).toInt(), (targetH / srcH).toInt()).coerceAtLeast(1)
            targetW = srcW * intScale
            targetH = srcH * intScale
        }
        val left = originX + (cw - targetW) / 2f
        val top = originY + if (isLandscape) (ch - targetH) / 2f else (ch * 0.105f).coerceAtMost((ch - targetH) / 2f)
        return Rect(left, top, left + targetW, top + targetH)
    }

    if (skinId == JaguarSkinId.NONE) {
        val availW = if (isLandscape) (if (isLynx) (cw * 0.64f) else containerW.toFloat()).coerceAtLeast(64f) else cw * 0.94f
        val availH = if (isLandscape) containerH.toFloat().coerceAtLeast(64f) else ch * 0.43f
        var targetW: Float
        var targetH: Float
        if (availW / availH > srcAspect) {
            targetH = availH
            targetW = targetH * srcAspect
        } else {
            targetW = availW
            targetH = targetW / srcAspect
        }
        if (effAspect == 1) {
            val intScale = minOf((targetW / srcW).toInt(), (targetH / srcH).toInt()).coerceAtLeast(1)
            targetW = srcW * intScale
            targetH = srcH * intScale
        }
        val left = originX + (cw - targetW) / 2f
        val top = originY + if (isLandscape) (ch - targetH) / 2f else (ch * 0.095f).coerceAtLeast(24f)
        return Rect(left, top, left + targetW, top + targetH)
    }

    if (preset == 3) {
        val maxIntW = cw * (if (isLandscape) 0.64f else 0.94f)
        val maxIntH = ch * (if (isLandscape) 0.88f else 0.45f)
        val intScale = minOf((maxIntW / srcW).toInt(), (maxIntH / srcH).toInt()).coerceAtLeast(1)
        val targetW = srcW * intScale
        val targetH = srcH * intScale
        val left = originX + (cw - targetW) / 2f
        val top = originY + if (isLandscape) (ch - targetH) / 2f else (ch * 0.115f).coerceAtLeast(24f)
        return Rect(left, top, left + targetW, top + targetH)
    }

    val availW = cw * (if (isLandscape) 0.58f else 0.78f)
    val availH = ch * (if (isLandscape) 0.74f else 0.41f)
    var targetW: Float
    var targetH: Float
    if (availW / availH > srcAspect) {
        targetH = availH
        targetW = targetH * srcAspect
    } else {
        targetW = availW
        targetH = targetW / srcAspect
    }
    if (effAspect == 1) {
        val intScale = minOf((targetW / srcW).toInt(), (targetH / srcH).toInt()).coerceAtLeast(1)
        targetW = srcW * intScale
        targetH = srcH * intScale
    }
    val left = originX + (cw - targetW) / 2f
    val top = originY + if (isLandscape) (ch - targetH) / 2f else (ch * 0.125f).coerceAtLeast(28f)
    return Rect(left, top, left + targetW, top + targetH)
}

data class Skin3DCutout(
    val left: Float,
    val top: Float,
    val right: Float,
    val bottom: Float,
)

internal data class Skin3DManifestEntry(
    val id: String,
    val platform: String,
    val style: String,
    val assetFile: String,
    val portraitAssetFile: String,
    val dual: Boolean,
    val cutout: Skin3DCutout?,
    val landscapeCutout: Skin3DCutout? = null,
)

object Skin3DRepository {
    val STYLES: List<String> = listOf(
        "classic_3d",
        "pearl_white_3d",
        "cobalt_matte_3d",
        "obsidian_3d",
        "atomic_smoke_3d",
    )

    private val bitmapCache = android.util.LruCache<String, ImageBitmap>(24)
    @Volatile private var manifestCache: Map<String, Skin3DManifestEntry>? = null

    fun is3DStyleKey(key: String?): Boolean {
        if (key.isNullOrBlank()) return false
        val low = key.trim().lowercase()
        return low in STYLES || STYLES.any { low.endsWith("__$it") }
    }

    fun styleTitleRes(style: String): Int = when (style.lowercase()) {
        "pearl_white_3d" -> R.string.skin_3d_pearl_white
        "cobalt_matte_3d" -> R.string.skin_3d_cobalt_matte
        "obsidian_3d" -> R.string.skin_3d_obsidian
        "atomic_smoke_3d" -> R.string.skin_3d_atomic_smoke
        else -> R.string.skin_3d_classic
    }

    fun extractStyle(skinKey: String?): String {
        val low = skinKey?.trim()?.lowercase().orEmpty()
        for (st in STYLES) {
            if (low == st || low.endsWith("__$st")) return st
        }
        return when {
            listOf("white", "pearl", "silver", "light", "beige").any { it in low } -> "pearl_white_3d"
            listOf("blue", "cobalt", "indigo", "cyan", "glacier", "ice", "teal", "sky", "aqua", "mint").any { it in low } -> "cobalt_matte_3d"
            listOf("black", "matte", "obsidian", "carbon", "graphite", "dark", "deluxe", "midnight").any { it in low } -> "obsidian_3d"
            listOf("clear", "transparent", "crystal", "atomic", "smoke", "aurora", "neon", "style").any { it in low } -> "atomic_smoke_3d"
            else -> "classic_3d"
        }
    }

    fun resolvePlatformDir(system: ConsoleSystem?, skinKey: String? = null): String {
        return when (system) {
            ConsoleSystem.LYNX -> "atari_lynx"
            ConsoleSystem.LYNX_II -> "atari_lynx_ii"
            ConsoleSystem.JAGUAR_CD -> "atari_jaguar_cd"
            ConsoleSystem.COJAG -> "atari_cojag"
            else -> "atari_jaguar"
        }
    }

    fun displayLabel(context: Context, system: ConsoleSystem, skinKey: String?): String {
        if (is3DStyleKey(skinKey)) {
            return context.getString(styleTitleRes(extractStyle(skinKey)))
        }
        return JaguarSkinId.fromKey(skinKey, system).localizedLabel(context)
    }

    private fun parseCutoutObj(it: org.json.JSONObject): Skin3DCutout = Skin3DCutout(
        left = it.optDouble("left", 0.06).toFloat(),
        top = it.optDouble("top", 0.11).toFloat(),
        right = it.optDouble("right", 0.94).toFloat(),
        bottom = it.optDouble("bottom", 0.41).toFloat(),
    )

    private fun parseScreenRectArr(arr: org.json.JSONArray?): Skin3DCutout? {
        if (arr == null || arr.length() < 4) return null
        val x = arr.optDouble(0, 0.06).toFloat()
        val y = arr.optDouble(1, 0.11).toFloat()
        val w = arr.optDouble(2, 0.88).toFloat()
        val h = arr.optDouble(3, 0.30).toFloat()
        return Skin3DCutout(left = x, top = y, right = x + w, bottom = y + h)
    }

    private fun ensureManifest(context: Context): Map<String, Skin3DManifestEntry> {
        manifestCache?.let { return it }
        val parsed = runCatching {
            val raw = context.assets.open("skins3d/skins3d_manifest.json").bufferedReader().use { it.readText() }
            val root = org.json.JSONObject(raw)
            val map = LinkedHashMap<String, Skin3DManifestEntry>()

            fun registerEntry(obj: org.json.JSONObject, defaultPlat: String = "") {
                val plat = obj.optString("platform", defaultPlat).trim()
                val rawStyle = obj.optString("style", "").trim()
                val style = rawStyle.ifEmpty { obj.optString("id", "").trim() }
                val rawAsset = obj.optString("landscapeAssetFile", "").trim()
                    .ifEmpty { obj.optString("assetFile", "").trim() }
                    .ifEmpty { obj.optString("file", "").trim() }
                val rawPortrait = obj.optString("portraitAssetFile", "").trim()
                    .ifEmpty { rawAsset }
                val asset = rawAsset.removePrefix("skins3d/")
                val portraitAsset = rawPortrait.removePrefix("skins3d/")
                if (plat.isEmpty() || style.isEmpty() || (asset.isEmpty() && portraitAsset.isEmpty())) return
                val c0 = obj.optJSONArray("cutouts")?.optJSONObject(0)?.let(::parseCutoutObj)
                    ?: obj.optJSONObject("cutout")?.let(::parseCutoutObj)
                    ?: parseScreenRectArr(obj.optJSONArray("screen_rect"))
                    ?: if (obj.has("portraitCutoutLeft")) Skin3DCutout(
                        left = obj.optDouble("portraitCutoutLeft", 0.06).toFloat(),
                        top = obj.optDouble("portraitCutoutTop", 0.09).toFloat(),
                        right = obj.optDouble("portraitCutoutRight", 0.94).toFloat(),
                        bottom = obj.optDouble("portraitCutoutBottom", 0.45).toFloat(),
                    ) else null
                val lc0 = obj.optJSONArray("landscapeCutouts")?.optJSONObject(0)?.let(::parseCutoutObj)
                    ?: obj.optJSONObject("landscapeCutout")?.let(::parseCutoutObj)
                    ?: if (obj.has("cutoutLeft")) Skin3DCutout(
                        left = obj.optDouble("cutoutLeft", 0.18).toFloat(),
                        top = obj.optDouble("cutoutTop", 0.08).toFloat(),
                        right = obj.optDouble("cutoutRight", 0.82).toFloat(),
                        bottom = obj.optDouble("cutoutBottom", 0.92).toFloat(),
                    ) else null
                val entry = Skin3DManifestEntry(
                    id = obj.optString("id", "${plat}__${style}"),
                    platform = plat,
                    style = style,
                    assetFile = asset.ifEmpty { portraitAsset },
                    portraitAssetFile = portraitAsset.ifEmpty { asset },
                    dual = obj.optBoolean("dual", false),
                    cutout = c0,
                    landscapeCutout = lc0,
                )
                map["$plat/$style"] = entry
                val normStyle = extractStyle(style)
                map.putIfAbsent("$plat/$normStyle", entry)
            }

            val arr = root.optJSONArray("skins") ?: root.optJSONArray("bezels")
            if (arr != null) {
                for (i in 0 until arr.length()) {
                    arr.optJSONObject(i)?.let { registerEntry(it) }
                }
            }
            val platObj = root.optJSONObject("platforms")
            if (platObj != null) {
                val keys = platObj.keys()
                while (keys.hasNext()) {
                    val platKey = keys.next()
                    val platArr = platObj.optJSONArray(platKey) ?: continue
                    for (i in 0 until platArr.length()) {
                        platArr.optJSONObject(i)?.let { registerEntry(it, platKey) }
                    }
                }
            }
            map
        }.getOrElse { emptyMap() }
        if (parsed.isNotEmpty()) {
            manifestCache = parsed
        }
        return parsed
    }

    fun loadSkinBitmap(context: Context, platformDir: String, style: String): ImageBitmap? {
        val isLandscape = context.resources.configuration.orientation != Configuration.ORIENTATION_PORTRAIT
        return loadSkinBitmapAndCutout(context, platformDir, style, isLandscape)?.first
    }

    internal fun loadSkinBitmapAndCutout(
        context: Context,
        platformDir: String,
        style: String,
        isLandscape: Boolean,
    ): Pair<ImageBitmap, Skin3DCutout?>? {
        val cacheKey = "$platformDir/$style/${if (isLandscape) "l" else "p"}"
        val manifest = ensureManifest(context)
        val entry = manifest["$platformDir/$style"]
        val activeCutout = if (isLandscape) (entry?.landscapeCutout ?: entry?.cutout) else entry?.cutout
        bitmapCache.get(cacheKey)?.let { return it to activeCutout }
        val candidates = buildList {
            if (entry != null) {
                if (isLandscape) {
                    add(entry.assetFile)
                    add(entry.portraitAssetFile)
                } else {
                    add(entry.portraitAssetFile)
                    add(entry.assetFile)
                }
            }
            if (isLandscape) {
                add("$platformDir/${style}_landscape.webp")
                add("$platformDir/${platformDir}_${style}_landscape.webp")
            }
            add("$platformDir/$style.webp")
            add("$platformDir/${platformDir}_$style.webp")
            add("$platformDir/${platformDir}_${style.removeSuffix("_3d")}.webp")
        }.distinct()
        for (candidatePath in candidates) {
            val bmp = runCatching {
                context.assets.open("skins3d/$candidatePath").use { stream ->
                    val bytes = stream.readBytes()
                    val bounds = android.graphics.BitmapFactory.Options().apply { inJustDecodeBounds = true }
                    android.graphics.BitmapFactory.decodeByteArray(bytes, 0, bytes.size, bounds)
                    var sample = 1
                    while ((bounds.outWidth / sample) > 1600 || (bounds.outHeight / sample) > 1600) {
                        sample *= 2
                    }
                    val opts = android.graphics.BitmapFactory.Options().apply {
                        inSampleSize = sample
                        inPreferredConfig = android.graphics.Bitmap.Config.ARGB_8888
                    }
                    android.graphics.BitmapFactory.decodeByteArray(bytes, 0, bytes.size, opts)?.asImageBitmap()
                }
            }.getOrNull()
            if (bmp != null) {
                bmp.prepareToDraw()
                bitmapCache.put(cacheKey, bmp)
                val usedPortrait = entry != null && candidatePath == entry.portraitAssetFile && candidatePath != entry.assetFile
                val resolvedCutout = if (usedPortrait) entry?.cutout else activeCutout
                return bmp to resolvedCutout
            }
        }
        return null
    }
}

@Composable
fun ConsoleSkinOverlayView(
    skinId: JaguarSkinId,
    screenRect: Rect,
    dimmingPercent: Int = 100,
    modifier: Modifier = Modifier,
    skinKeyOverride: String? = null,
) {
    if (skinId == JaguarSkinId.NONE && !Skin3DRepository.is3DStyleKey(skinKeyOverride)) return
    val context = LocalContext.current
    val effectiveKey = skinKeyOverride?.takeIf { it.isNotBlank() && !it.equals("none", ignoreCase = true) } ?: skinId.key
    val platformDir = remember(skinId.system, effectiveKey) {
        Skin3DRepository.resolvePlatformDir(skinId.system, effectiveKey)
    }
    val style3D = remember(effectiveKey) { Skin3DRepository.extractStyle(effectiveKey) }
    val palette = remember(skinId) { resolvePalette(skinId) }
    val dimFactor = (dimmingPercent.coerceIn(30, 100) / 100f)
    val density = LocalDensity.current
    val layoutDirection = LocalLayoutDirection.current

    BoxWithConstraints(modifier = modifier.fillMaxSize()) {
        val wInt = constraints.maxWidth
        val hInt = constraints.maxHeight
        if (wInt <= 1 || hInt <= 1) return@BoxWithConstraints
        val isLandscape = wInt >= hInt
        val webpSkinAsset by produceState<Pair<ImageBitmap, Skin3DCutout?>?>(
            initialValue = null,
            platformDir, style3D, isLandscape,
        ) {
            value = withContext(Dispatchers.IO) {
                Skin3DRepository.loadSkinBitmapAndCutout(context, platformDir, style3D, isLandscape)
            }
        }

        var cachedBitmap by remember { mutableStateOf<ImageBitmap?>(null) }
        var renderedW by remember { mutableIntStateOf(0) }
        var renderedH by remember { mutableIntStateOf(0) }

        LaunchedEffect(wInt, hInt, skinId, screenRect, dimmingPercent, webpSkinAsset) {
            if (renderedW != 0 && (renderedW != wInt || renderedH != hInt)) {
                kotlinx.coroutines.delay(45L)
            }
            val built = kotlinx.coroutines.withContext(kotlinx.coroutines.Dispatchers.Default) {
                val imageBitmap = ImageBitmap(wInt, hInt, ImageBitmapConfig.Argb8888)
                val offscreenCanvas = ComposeCanvas(imageBitmap)
                val drawScope = CanvasDrawScope()
                drawScope.draw(
                    density = density,
                    layoutDirection = layoutDirection,
                    canvas = offscreenCanvas,
                    size = Size(wInt.toFloat(), hInt.toFloat()),
                ) {
                    val w = size.width
                    val h = size.height
                    val holePath = Path().apply {
                        addRoundRect(RoundRect(rect = screenRect, cornerRadius = CornerRadius(6f, 6f)))
                    }
                    val loadedPhoto = webpSkinAsset
                    clipPath(holePath, clipOp = ClipOp.Difference) {
                        if (loadedPhoto != null) {
                            val (photoBmp, cutout) = loadedPhoto
                            val dimFilter = if (dimFactor < 0.999f) {
                                ColorFilter.colorMatrix(ColorMatrix().apply { setToScale(dimFactor, dimFactor, dimFactor, 1f) })
                            } else null
                            draw9SliceCutoutImage(
                                image = photoBmp,
                                cutout = cutout,
                                screenRect = screenRect,
                                wPx = wInt,
                                hPx = hInt,
                                colorFilter = dimFilter,
                            )
                        } else {
                            drawAuthenticHardwareChassis(w, h, screenRect, palette, dimFactor)
                        }
                    }

                    drawRoundRect(
                        color = Color.Black.copy(alpha = 0.85f),
                        topLeft = Offset(screenRect.left - 2.5f, screenRect.top - 2.5f),
                        size = Size(screenRect.width + 5f, screenRect.height + 5f),
                        cornerRadius = CornerRadius(8f, 8f),
                        style = Stroke(width = 3.5f),
                    )
                    drawRoundRect(
                        color = Color.White.copy(alpha = 0.14f * dimFactor),
                        topLeft = Offset(screenRect.left - 4f, screenRect.top - 4f),
                        size = Size(screenRect.width + 8f, screenRect.height + 8f),
                        cornerRadius = CornerRadius(10f, 10f),
                        style = Stroke(width = 1.2f),
                    )
                }
                imageBitmap.prepareToDraw()
                imageBitmap
            }
            cachedBitmap = built
            renderedW = wInt
            renderedH = hInt
        }

        val activeBmp = cachedBitmap
        if (activeBmp != null) {
            Canvas(modifier = Modifier.fillMaxSize()) {
                val dw = size.width.roundToInt().coerceAtLeast(1)
                val dh = size.height.roundToInt().coerceAtLeast(1)
                if (activeBmp.width == dw && activeBmp.height == dh) {
                    drawImage(activeBmp)
                } else {
                    drawImage(activeBmp, dstSize = IntSize(dw, dh))
                }
            }
        }
    }
}

private fun DrawScope.drawAuthenticHardwareChassis(
    w: Float,
    h: Float,
    screenRect: Rect,
    p: SkinColors,
    dim: Float,
) {
    val isLandscape = w > h
    val topCol = p.bodyTop.scaleRgb(dim)
    val botCol = p.bodyBottom.scaleRgb(dim)

    drawRect(
        brush = Brush.verticalGradient(listOf(topCol, botCol)),
        size = Size(w, h),
    )
    drawRect(
        brush = Brush.linearGradient(
            colors = listOf(
                Color.White.copy(alpha = (if (p.metallic) 0.28f else 0.14f) * dim),
                Color.Transparent,
                Color.Black.copy(alpha = 0.24f),
            ),
            start = Offset(0f, 0f),
            end = Offset(w, h),
        ),
        size = Size(w, h),
    )

    if (p.metallic) {
        val bandCount = 26
        for (i in 0 until bandCount) {
            val y = (h / bandCount) * i
            val alpha = if (i % 3 == 0) 0.055f else 0.025f
            drawLine(
                color = Color.White.copy(alpha = alpha * dim),
                start = Offset(0f, y),
                end = Offset(w, y),
                strokeWidth = 1.4f,
            )
        }
    }

    if (p.translucent) {
        drawTranslucentPcbInternals(w, h, screenRect, dim)
    }

    val edgeInset = (minOf(w, h) * 0.018f).coerceIn(4f, 12f)
    drawRoundRect(
        brush = Brush.verticalGradient(
            listOf(Color.White.copy(alpha = 0.32f * dim), Color.Black.copy(alpha = 0.36f)),
        ),
        topLeft = Offset(edgeInset, edgeInset),
        size = Size(w - edgeInset * 2f, h - edgeInset * 2f),
        cornerRadius = CornerRadius(24f, 24f),
        style = Stroke(width = 2.4f),
    )

    val padX = (screenRect.width * 0.095f).coerceIn(14f, 44f)
    val padTop = (screenRect.height * 0.11f).coerceIn(14f, 36f)
    val padBot = (screenRect.height * 0.16f).coerceIn(18f, 50f)
    val bezelRect = Rect(
        left = (screenRect.left - padX).coerceAtLeast(6f),
        top = (screenRect.top - padTop).coerceAtLeast(6f),
        right = (screenRect.right + padX).coerceAtMost(w - 6f),
        bottom = (screenRect.bottom + padBot).coerceAtMost(h - 6f),
    )

    when (p.form) {
        HardwareShellForm.CLASSIC_CONSOLE -> drawClassicConsoleSculpting(w, h, bezelRect, dim)
        HardwareShellForm.COMPACT, HardwareShellForm.ILLUMINATED -> drawCompactShellSculpting(w, h)
        HardwareShellForm.STUDIO_FRAME -> drawStudioFrame(w, h, bezelRect, p, dim)
        HardwareShellForm.NEXT_GEN_CONSOLE -> drawNextGenSculpting(w, h)
        HardwareShellForm.ARCADE_DECK -> drawArcadeDeckSculpting(w, h, bezelRect, isLandscape, p, dim)
        HardwareShellForm.PRO_CONSOLE -> drawProConsoleSculpting(w, h, bezelRect, isLandscape, p, dim)
        HardwareShellForm.COMPACT_METAL -> drawCompactMetalFaceplate(w, h, p, dim)
        HardwareShellForm.HANDHELD_MINI -> drawHandheldMiniSculpting(w, h, dim)
        HardwareShellForm.AURORA -> drawAuroraPlasmaAccents(w, h, p, dim)
    }

    val lensRadius = when (p.form) {
        HardwareShellForm.CLASSIC_CONSOLE -> 14f
        HardwareShellForm.ARCADE_DECK -> 24f
        HardwareShellForm.COMPACT_METAL -> 18f
        HardwareShellForm.HANDHELD_MINI -> 26f
        else -> 16f
    }
    drawRoundRect(
        color = Color.Black.copy(alpha = 0.45f),
        topLeft = Offset(bezelRect.left - 2f, bezelRect.top - 1f),
        size = Size(bezelRect.width + 4f, bezelRect.height + 5f),
        cornerRadius = CornerRadius(lensRadius + 2f, lensRadius + 2f),
    )
    drawRoundRect(
        brush = Brush.verticalGradient(
            listOf(p.bezelInner.scaleRgb(dim * 1.15f), p.bezelInner.scaleRgb(dim * 0.85f)),
            startY = bezelRect.top,
            endY = bezelRect.bottom,
        ),
        topLeft = Offset(bezelRect.left, bezelRect.top),
        size = Size(bezelRect.width, bezelRect.height),
        cornerRadius = CornerRadius(lensRadius, lensRadius),
    )
    val glintPath = Path().apply {
        moveTo(bezelRect.left + lensRadius, bezelRect.top)
        lineTo(bezelRect.left + bezelRect.width * 0.45f, bezelRect.top)
        lineTo(bezelRect.left + bezelRect.width * 0.16f, bezelRect.bottom)
        lineTo(bezelRect.left, bezelRect.bottom - lensRadius)
        close()
    }
    drawPath(glintPath, color = Color.White.copy(alpha = 0.045f * dim))

    when (p.form) {
        HardwareShellForm.AURORA -> drawRoundRect(
            brush = Brush.horizontalGradient(listOf(p.accent.copy(alpha = 0.9f * dim), p.secondaryTrim.copy(alpha = 0.9f * dim))),
            topLeft = Offset(bezelRect.left, bezelRect.top),
            size = Size(bezelRect.width, bezelRect.height),
            cornerRadius = CornerRadius(lensRadius, lensRadius),
            style = Stroke(width = 3f),
        )
        HardwareShellForm.COMPACT -> drawRoundRect(
            brush = Brush.linearGradient(listOf(Color.White.copy(alpha = 0.7f * dim), Color(0xFF64748B), Color.White.copy(alpha = 0.5f * dim))),
            topLeft = Offset(bezelRect.left, bezelRect.top),
            size = Size(bezelRect.width, bezelRect.height),
            cornerRadius = CornerRadius(lensRadius, lensRadius),
            style = Stroke(width = 2.6f),
        )
        HardwareShellForm.ILLUMINATED -> drawRoundRect(
            color = Color(0xFF2DD4BF).copy(alpha = 0.75f * dim),
            topLeft = Offset(bezelRect.left, bezelRect.top),
            size = Size(bezelRect.width, bezelRect.height),
            cornerRadius = CornerRadius(lensRadius, lensRadius),
            style = Stroke(width = 2.6f),
        )
        HardwareShellForm.HANDHELD_MINI -> drawRoundRect(
            color = p.accent.copy(alpha = 0.78f * dim),
            topLeft = Offset(bezelRect.left, bezelRect.top),
            size = Size(bezelRect.width, bezelRect.height),
            cornerRadius = CornerRadius(lensRadius, lensRadius),
            style = Stroke(width = 2.8f),
        )
        else -> drawRoundRect(
            color = p.bezelOuter.copy(alpha = 0.65f * dim),
            topLeft = Offset(bezelRect.left, bezelRect.top),
            size = Size(bezelRect.width, bezelRect.height),
            cornerRadius = CornerRadius(lensRadius, lensRadius),
            style = Stroke(width = 2f),
        )
    }

    drawLensAuthenticDetails(bezelRect, screenRect, padX, padTop, padBot, p, dim)
}

private fun DrawScope.drawTranslucentPcbInternals(
    w: Float,
    h: Float,
    screenRect: Rect,
    dim: Float,
) {
    val traceCol = Color(0xFFD4AF37).copy(alpha = 0.16f * dim)
    val pcbDark = Color(0xFF0A241A).copy(alpha = 0.22f * dim)
    val chipCol = Color(0xFF090B10).copy(alpha = 0.30f * dim)
    val pcbTop = (screenRect.bottom + 24f).coerceAtMost(h * 0.70f)
    drawRoundRect(
        color = pcbDark,
        topLeft = Offset(w * 0.06f, pcbTop),
        size = Size(w * 0.88f, (h - pcbTop - 16f).coerceAtLeast(24f)),
        cornerRadius = CornerRadius(14f, 14f),
    )
    val chipSize = minOf(w, h) * 0.13f
    val chipX = w * 0.44f
    val chipY = (pcbTop + 26f).coerceAtMost(h - chipSize - 24f)
    if (chipY > screenRect.bottom + 12f) {
        drawRoundRect(chipCol, Offset(chipX, chipY), Size(chipSize, chipSize), CornerRadius(4f, 4f))
        val pinStep = chipSize / 6f
        for (i in 1..5) {
            drawLine(traceCol, Offset(chipX - 5f, chipY + i * pinStep), Offset(chipX, chipY + i * pinStep), 1.4f)
            drawLine(traceCol, Offset(chipX + chipSize, chipY + i * pinStep), Offset(chipX + chipSize + 5f, chipY + i * pinStep), 1.4f)
        }
    }
    for (i in 0..6) {
        val y = h * (0.12f + i * 0.12f)
        drawLine(traceCol, Offset(w * 0.04f, y), Offset(w * 0.18f, y), 1.8f)
        drawCircle(traceCol, radius = 2.6f, center = Offset(w * 0.18f, y))
        drawLine(traceCol, Offset(w * 0.82f, y), Offset(w * 0.96f, y), 1.8f)
        drawCircle(traceCol, radius = 2.6f, center = Offset(w * 0.82f, y))
    }
    val screwCol = Color.White.copy(alpha = 0.24f * dim)
    listOf(
        Offset(w * 0.09f, h * 0.06f),
        Offset(w * 0.91f, h * 0.06f),
        Offset(w * 0.09f, h * 0.93f),
        Offset(w * 0.91f, h * 0.93f),
    ).forEach { c ->
        drawCircle(Color.Black.copy(alpha = 0.22f), radius = 7f, center = c)
        drawCircle(screwCol, radius = 4f, center = c, style = Stroke(1.3f))
    }
}

private fun DrawScope.drawClassicConsoleSculpting(w: Float, h: Float, bezelRect: Rect, dim: Float) {
    val grooveY = (bezelRect.top * 0.45f).coerceIn(8f, 22f)
    drawLine(Color.Black.copy(alpha = 0.24f), Offset(0f, grooveY), Offset(w, grooveY), 2.5f)
    drawLine(Color.White.copy(alpha = 0.22f * dim), Offset(0f, grooveY + 2f), Offset(w, grooveY + 2f), 1.5f)
    val spX = w - minOf(w, h) * 0.26f
    val spY = h - minOf(w, h) * 0.12f
    for (i in 0..5) {
        val ox = i * (minOf(w, h) * 0.032f).coerceIn(6f, 14f)
        drawLine(
            color = Color.Black.copy(alpha = 0.52f),
            start = Offset(spX + ox, spY + 18f),
            end = Offset(spX + ox + 11f, spY - 10f),
            strokeWidth = 4.2f,
            cap = StrokeCap.Round,
        )
    }
}

private fun DrawScope.drawCompactShellSculpting(w: Float, h: Float) {
    val dotBaseX = w - minOf(w, h) * 0.20f
    val dotBaseY = h - minOf(w, h) * 0.12f
    val step = (minOf(w, h) * 0.025f).coerceIn(5f, 10f)
    for (r in 0..3) {
        for (c in 0..4) {
            if ((r == 0 || r == 3) && (c == 0 || c == 4)) continue
            drawCircle(
                color = Color.Black.copy(alpha = 0.46f),
                radius = 2.2f,
                center = Offset(dotBaseX + c * step, dotBaseY + r * step),
            )
        }
    }
}

private fun DrawScope.drawStudioFrame(w: Float, h: Float, bezelRect: Rect, p: SkinColors, dim: Float) {
    val railW = (w * 0.045f).coerceIn(10f, 26f)
    drawRect(p.bezelOuter.copy(alpha = 0.32f * dim), Offset(0f, 0f), Size(railW, h))
    drawRect(p.bezelOuter.copy(alpha = 0.32f * dim), Offset(w - railW, 0f), Size(railW, h))
    drawRoundRect(
        color = p.secondaryTrim.copy(alpha = 0.55f * dim),
        topLeft = Offset(bezelRect.left - 8f, bezelRect.top - 8f),
        size = Size(bezelRect.width + 16f, bezelRect.height + 16f),
        cornerRadius = CornerRadius(20f, 20f),
        style = Stroke(width = 4f),
    )
}

private fun DrawScope.draw9SliceCutoutImage(
    image: ImageBitmap,
    cutout: Skin3DCutout?,
    screenRect: Rect,
    wPx: Int,
    hPx: Int,
    colorFilter: ColorFilter? = null,
) {
    val iw = image.width
    val ih = image.height
    if (iw <= 0 || ih <= 0) return
    val c = cutout
    if (c == null || (c.right - c.left) <= 0.05f || (c.bottom - c.top) <= 0.05f) {
        drawImage(image = image, dstSize = IntSize(wPx, hPx), colorFilter = colorFilter)
        return
    }
    val sx1 = (c.left * iw).roundToInt().coerceIn(1, iw - 2)
    val sx2 = (c.right * iw).roundToInt().coerceIn(sx1 + 1, iw - 1)
    val sy1 = (c.top * ih).roundToInt().coerceIn(1, ih - 2)
    val sy2 = (c.bottom * ih).roundToInt().coerceIn(sy1 + 1, ih - 1)

    val dx1 = screenRect.left.roundToInt().coerceIn(0, wPx)
    val dx2 = screenRect.right.roundToInt().coerceIn(dx1, wPx)
    val dy1 = screenRect.top.roundToInt().coerceIn(0, hPx)
    val dy2 = screenRect.bottom.roundToInt().coerceIn(dy1, hPx)

    val srcXs = intArrayOf(0, sx1, sx2, iw)
    val srcYs = intArrayOf(0, sy1, sy2, ih)
    val dstXs = intArrayOf(0, dx1, dx2, wPx)
    val dstYs = intArrayOf(0, dy1, dy2, hPx)

    for (row in 0 until 3) {
        val sh = srcYs[row + 1] - srcYs[row]
        val dh = dstYs[row + 1] - dstYs[row]
        if (sh <= 0 || dh <= 0) continue
        for (col in 0 until 3) {
            if (row == 1 && col == 1) continue
            val sw = srcXs[col + 1] - srcXs[col]
            val dw = dstXs[col + 1] - dstXs[col]
            if (sw <= 0 || dw <= 0) continue
            drawImage(
                image = image,
                srcOffset = IntOffset(srcXs[col], srcYs[row]),
                srcSize = IntSize(sw, sh),
                dstOffset = IntOffset(dstXs[col], dstYs[row]),
                dstSize = IntSize(dw, dh),
                colorFilter = colorFilter,
            )
        }
    }
}

private fun DrawScope.drawNextGenSculpting(w: Float, h: Float) {
    val spCenterX = w - minOf(w, h) * 0.15f
    val spCenterY = h - minOf(w, h) * 0.10f
    val step = (minOf(w, h) * 0.024f).coerceIn(4.5f, 9f)
    for (dy in -2..2) {
        for (dx in -2..2) {
            if (dx * dx + dy * dy <= 5) {
                drawCircle(
                    color = Color.Black.copy(alpha = 0.48f),
                    radius = 2.1f,
                    center = Offset(spCenterX + dx * step, spCenterY + dy * step),
                )
            }
        }
    }
}

private fun DrawScope.drawArcadeDeckSculpting(w: Float, h: Float, bezelRect: Rect, isLandscape: Boolean, p: SkinColors, dim: Float) {
    val bumperCol = p.secondaryTrim.scaleRgb(dim)
    val bumperW = (w * 0.045f).coerceIn(10f, 26f)
    val bumperH = (h * (if (isLandscape) 0.46f else 0.18f)).coerceIn(36f, 180f)
    val bumperY = if (isLandscape) (h - bumperH) / 2f else bezelRect.bottom + 14f
    drawRoundRect(bumperCol, Offset(0f, bumperY), Size(bumperW, bumperH), CornerRadius(12f, 12f))
    drawRoundRect(bumperCol, Offset(w - bumperW, bumperY), Size(bumperW, bumperH), CornerRadius(12f, 12f))
    val dotX = if (isLandscape) (bezelRect.right + w) * 0.5f - 12f else w - minOf(w, h) * 0.17f
    val dotY = if (isLandscape) h * 0.25f else h - minOf(w, h) * 0.11f
    for (r in 0..2) {
        for (c in 0..3) {
            drawCircle(Color.Black.copy(alpha = 0.45f), 2.1f, Offset(dotX + c * 7f, dotY + r * 7f))
        }
    }
}

private fun DrawScope.drawProConsoleSculpting(
    w: Float,
    h: Float,
    bezelRect: Rect,
    isLandscape: Boolean,
    p: SkinColors,
    dim: Float,
) {
    val trimY = (bezelRect.bottom + (if (isLandscape) 6f else 14f)).coerceAtMost(h - 32f)
    val trimH = (minOf(w, h) * 0.042f).coerceIn(12f, 24f)
    drawRect(Color.Black.copy(alpha = 0.55f), Offset(0f, trimY - 2f), Size(w, trimH + 5f))
    drawRoundRect(
        brush = Brush.verticalGradient(
            listOf(
                p.bodyTop.scaleRgb(dim * 1.25f),
                Color.White.copy(alpha = 0.38f * dim),
                p.bodyBottom.scaleRgb(dim * 0.70f),
                Color.Black.copy(alpha = 0.55f),
            ),
            startY = trimY,
            endY = trimY + trimH,
        ),
        topLeft = Offset(w * 0.03f, trimY),
        size = Size(w * 0.94f, trimH),
        cornerRadius = CornerRadius(trimH / 2f, trimH / 2f),
    )
}

private fun DrawScope.drawCompactMetalFaceplate(w: Float, h: Float, p: SkinColors, dim: Float) {
    val fpPad = (minOf(w, h) * 0.04f).coerceIn(10f, 24f)
    val fpRect = Rect(fpPad, fpPad, w - fpPad, h - fpPad)
    drawRoundRect(
        brush = Brush.linearGradient(
            listOf(p.bodyTop.scaleRgb(dim * 0.85f), p.bodyBottom.scaleRgb(dim * 0.70f)),
            Offset(fpRect.left, fpRect.top),
            Offset(fpRect.right, fpRect.bottom),
        ),
        topLeft = Offset(fpRect.left, fpRect.top),
        size = Size(fpRect.width, fpRect.height),
        cornerRadius = CornerRadius(28f, 28f),
    )
    drawRoundRect(
        brush = Brush.linearGradient(listOf(Color.White.copy(alpha = 0.72f * dim), Color.Black.copy(alpha = 0.45f), Color.White.copy(alpha = 0.55f * dim))),
        topLeft = Offset(fpRect.left, fpRect.top),
        size = Size(fpRect.width, fpRect.height),
        cornerRadius = CornerRadius(28f, 28f),
        style = Stroke(width = 3.2f),
    )
}

private fun DrawScope.drawAuroraPlasmaAccents(w: Float, h: Float, p: SkinColors, dim: Float) {
    drawLine(
        brush = Brush.verticalGradient(listOf(Color.Transparent, p.accent.copy(alpha = 0.8f * dim), Color.Transparent)),
        start = Offset(3f, h * 0.10f),
        end = Offset(3f, h * 0.90f),
        strokeWidth = 3.5f,
    )
    drawLine(
        brush = Brush.verticalGradient(listOf(Color.Transparent, p.secondaryTrim.copy(alpha = 0.8f * dim), Color.Transparent)),
        start = Offset(w - 3f, h * 0.10f),
        end = Offset(w - 3f, h * 0.90f),
        strokeWidth = 3.5f,
    )
}

private fun DrawScope.drawHandheldMiniSculpting(w: Float, h: Float, dim: Float) {
    val inset = (minOf(w, h) * 0.045f).coerceIn(10f, 22f)
    drawRoundRect(
        color = Color.White.copy(alpha = 0.16f * dim),
        topLeft = Offset(inset, inset),
        size = Size(w - inset * 2f, h - inset * 2f),
        cornerRadius = CornerRadius(34f, 34f),
        style = Stroke(width = 1.6f),
    )
    val spCx = w - minOf(w, h) * 0.16f
    val spCy = h - minOf(w, h) * 0.11f
    val spStep = (minOf(w, h) * 0.022f).coerceIn(4.5f, 8.5f)
    drawCircle(Color.Black.copy(alpha = 0.48f), radius = 2.2f, center = Offset(spCx, spCy))
    for (k in 0 until 6) {
        val ang = Math.toRadians(k * 60.0)
        val dx = (kotlin.math.cos(ang) * spStep * 1.35f).toFloat()
        val dy = (kotlin.math.sin(ang) * spStep * 1.35f).toFloat()
        drawCircle(Color.Black.copy(alpha = 0.45f), radius = 2.0f, center = Offset(spCx + dx, spCy + dy))
    }
}

private fun DrawScope.drawLensAuthenticDetails(
    bezelRect: Rect,
    screenRect: Rect,
    padX: Float,
    padTop: Float,
    padBot: Float,
    p: SkinColors,
    dim: Float,
) {
    if (p.form == HardwareShellForm.CLASSIC_CONSOLE) {
        val stripeY = bezelRect.top + padTop * 0.50f
        drawLine(p.accent.copy(alpha = 0.92f * dim), Offset(bezelRect.left + 12f, stripeY - 2.6f), Offset(bezelRect.right - 12f, stripeY - 2.6f), 2.3f)
        drawLine(p.secondaryTrim.copy(alpha = 0.92f * dim), Offset(bezelRect.left + 12f, stripeY + 2.6f), Offset(bezelRect.right - 12f, stripeY + 2.6f), 2.3f)
    }

    val ledOnRight = p.form == HardwareShellForm.ARCADE_DECK || p.form == HardwareShellForm.PRO_CONSOLE
    val ledCenter = if (ledOnRight) {
        Offset(bezelRect.right - padX * 0.45f, screenRect.top + screenRect.height * 0.24f)
    } else {
        Offset(bezelRect.left + padX * 0.45f, screenRect.top + screenRect.height * 0.34f)
    }
    drawCircle(p.powerLed.copy(alpha = 0.34f), 9.5f, ledCenter)
    drawCircle(p.powerLed, 4.2f, ledCenter)
    drawCircle(Color.White.copy(alpha = 0.65f), 1.4f, Offset(ledCenter.x - 1f, ledCenter.y - 1f))

    drawIntoCanvas { canvas ->
        val fontSize = (padBot * 0.42f).coerceIn(10f, 22f)
        val baseY = screenRect.bottom + padBot * 0.68f
        val paint = Paint().apply {
            isAntiAlias = true
            color = p.brandText.copy(alpha = 0.90f * dim).toArgb()
            textAlign = Paint.Align.CENTER
            textSize = fontSize
            typeface = Typeface.create(Typeface.SANS_SERIF, Typeface.BOLD_ITALIC)
            letterSpacing = 0.08f
        }
        canvas.nativeCanvas.drawText(p.title, bezelRect.center.x, baseY, paint)
    }
}

private fun Color.scaleRgb(factor: Float): Color {
    val f = factor.coerceIn(0f, 1.5f)
    return Color(
        red = (red * f).coerceIn(0f, 1f),
        green = (green * f).coerceIn(0f, 1f),
        blue = (blue * f).coerceIn(0f, 1f),
        alpha = alpha,
    )
}
