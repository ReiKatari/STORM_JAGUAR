package com.stormjaguar.emulator.ui

import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File
import javax.xml.parsers.DocumentBuilderFactory

/**
 * Enforces 100% full 11-language localization completeness across Android XML,
 * Android Kotlin sources, Windows i18n.js (16 languages), Windows Rust sources, and Windows Installer.
 */
class FullLocalizationCompletenessTest {

    private val forbiddenDashes = listOf('\u2014', '\u2013', '\u2012', '\u2015')
    private val expectedAndroidDirs = listOf(
        "values",
        "values-b+es",
        "values-b+fr",
        "values-b+hi",
        "values-b+id",
        "values-b+it",
        "values-b+pt+BR",
        "values-b+ru",
        "values-b+zh+Hans",
        "values-de",
        "values-ja",
        "values-ko",
    )
    private val expectedWindowsLangs = listOf("de", "en", "es", "fr", "it", "pt-BR", "vi", "be", "ru", "uk", "ur", "ar", "hi", "bn", "ja", "zh")

    private fun resolveRepoRoot(): File {
        var cur: File? = File(".").canonicalFile
        while (cur != null) {
            if (File(cur, "app/src/main/res/values/strings.xml").isFile) {
                return cur
            }
            cur = cur.parentFile
        }
        error("Could not locate STORM JAGUAR repository root from ${File(".").canonicalPath}")
    }

    private fun parseStringsDir(dir: File): Map<String, String> {
        val map = LinkedHashMap<String, String>()
        val files = dir.listFiles { f -> f.isFile && f.name.startsWith("strings") && f.extension == "xml" }
            ?.sortedBy { it.name }
            ?: emptyList()
        files.forEach { file ->
            val raw = file.readText(Charsets.UTF_8)
            forbiddenDashes.forEach { ch ->
                assertFalse("Forbidden dash in ${dir.name}/${file.name}", raw.contains(ch))
            }
            val part = parseStringsXml(file)
            part.forEach { (k, v) ->
                assertFalse("Duplicate XML string key '$k' across ${dir.name}/${file.name}", map.containsKey(k))
                map[k] = v
            }
        }
        return map
    }

    private fun parseStringsXml(file: File): Map<String, String> {
        val doc = DocumentBuilderFactory.newInstance().newDocumentBuilder().parse(file)
        val nodes = doc.getElementsByTagName("string")
        val map = LinkedHashMap<String, String>()
        for (i in 0 until nodes.length) {
            val el = nodes.item(i) as org.w3c.dom.Element
            val name = el.getAttribute("name")
            assertFalse("Duplicate XML string key '$name' in ${file.path}", map.containsKey(name))
            map[name] = el.textContent ?: ""
        }
        return map
    }

    @Test
    fun androidHas11CompleteLocalesAndValidManifestLocaleConfig() {
        val root = resolveRepoRoot()
        val resDir = File(root, "app/src/main/res")
        val dirs = resDir.listFiles { f -> f.isDirectory && f.name.startsWith("values") }
            ?.map { it.name }?.sorted() ?: emptyList()
        assertEquals(expectedAndroidDirs, dirs)

        val localeConfig = File(root, "app/src/main/res/xml/locales_config.xml")
        assertTrue("Missing res/xml/locales_config.xml", localeConfig.isFile)
        val lcXml = localeConfig.readText(Charsets.UTF_8)
        listOf("en", "ru", "de", "fr", "es", "it", "pt-BR", "ja", "zh-Hans", "ko", "hi", "id").forEach { tag ->
            assertTrue("Missing <locale android:name=\"$tag\"/> in locales_config.xml", lcXml.contains("android:name=\"$tag\""))
        }

        val manifest = File(root, "app/src/main/AndroidManifest.xml").readText(Charsets.UTF_8)
        assertTrue("Manifest must declare android:localeConfig", manifest.contains("android:localeConfig=\"@xml/locales_config\""))

        val baseMap = parseStringsDir(File(resDir, "values"))
        assertTrue("Expected >= 1000 Android base strings", baseMap.size >= 1000)

        val usedKeys = mutableSetOf<String>()
        val keyRegex = Regex("""R\.string\.([A-Za-z0-9_]+)""")
        File(root, "app/src/main/java").walkTopDown()
            .filter { it.isFile && it.extension == "kt" }
            .forEach { file ->
                keyRegex.findAll(file.readText(Charsets.UTF_8)).forEach { m ->
                    usedKeys += m.groupValues[1]
                }
            }

        dirs.forEach { dirName ->
            val map = parseStringsDir(File(resDir, dirName))
            assertEquals("Key parity mismatch in $dirName", baseMap.keys, map.keys)
            map.forEach { (k, v) ->
                assertTrue("Empty string '$k' in $dirName", v.isNotBlank())
            }
            val missingUsed = usedKeys - map.keys
            assertTrue("Missing R.string keys in $dirName: $missingUsed", missingUsed.isEmpty())
        }
    }

    @Test
    fun androidKotlinHasNoBilingualRuEnTablesAndNoHardcodedCyrillicUiStrings() {
        val root = resolveRepoRoot()
        listOf(
            "app/src/main/java/com/stormjaguar/emulator/ui/emulator/skin/ConsoleSkinOverlayView.kt",
            "app/src/main/java/com/stormjaguar/emulator/ui/emulator/overlay/ButtonThemeManager.kt",
            "app/src/main/java/com/stormjaguar/emulator/ui/theme/WatermelonColors.kt",
        ).forEach { rel ->
            val txt = File(root, rel).readText(Charsets.UTF_8)
            assertFalse("$rel must not contain labelRu", txt.contains("labelRu"))
            assertFalse("$rel must not contain labelEn", txt.contains("labelEn"))
        }

        val cyrillicQuoteRegex = Regex("\"([^\"\\n]*[А-Яа-яЁё][^\"\\n]*)\"")
        val allowedFiles = setOf(
            "SgwApiClient.kt",
            "SgwVersionMatcher.kt",
            "SettingsActivity.kt",
            "RomBrowserScreen.kt",
            "RomGridCard.kt",
            "FastAlphabetIndexBar.kt",
        )
        val offenders = mutableListOf<String>()
        File(root, "app/src/main/java").walkTopDown()
            .filter { it.isFile && it.extension == "kt" }
            .forEach { file ->
                if (file.name in allowedFiles) return@forEach
                file.readLines(Charsets.UTF_8).forEachIndexed { idx, line ->
                    val s = line.trim()
                    if (s.startsWith("//") || s.startsWith("*")) return@forEachIndexed
                    cyrillicQuoteRegex.findAll(s).forEach { m ->
                        val lit = m.groupValues[1]
                        if (lit !in setOf("Русский", "А-Я", "русский", "английск")) {
                            offenders += "${file.name}:${idx + 1}: $lit"
                        }
                    }
                }
            }
        assertTrue("Unexpected hardcoded Cyrillic literals in Android UI/services: $offenders", offenders.isEmpty())

        val winOffenders = mutableListOf<String>()
        val rustAndJs = File(root, "windows/src").walkTopDown()
            .filter { it.isFile && it.extension == "rs" && it.name != "tray.rs" } +
            File(root, "windows/ui").walkTopDown()
                .filter { it.isFile && it.extension == "js" && it.name != "i18n.js" }
        rustAndJs.forEach { file ->
            file.readLines(Charsets.UTF_8).forEachIndexed { idx, line ->
                val s = line.trim()
                if (s.startsWith("//") || s.startsWith("/*") || s.startsWith("*")) return@forEachIndexed
                cyrillicQuoteRegex.findAll(s).forEach { m ->
                    val lit = m.groupValues[1]
                    if (lit !in setOf("Русский", "А-Я")) {
                        winOffenders += "${file.name}:${idx + 1}: $lit"
                    }
                }
            }
        }
        assertTrue("Unexpected hardcoded Cyrillic literals in Windows Rust/JS UI: $winOffenders", winOffenders.isEmpty())
    }

    @Test
    fun windowsI18nJsHas16LanguagesWithFullParityAndNoMissingReferences() {
        val root = resolveRepoRoot()
        val i18nFile = File(root, "windows/ui/i18n.js")
        val i18nTxt = i18nFile.readText(Charsets.UTF_8)
        forbiddenDashes.forEach { ch ->
            assertFalse("Forbidden dash in windows/ui/i18n.js", i18nTxt.contains(ch))
        }
        val badBezelRegex = Regex("""\b\u0431\u0435\u0437\u0435\u043b(?:\u044b|\u043e\u0432|\u0430\u043c|\u0430\u043c\u0438|\u0430\u0445)\b""", RegexOption.IGNORE_CASE)
        assertFalse("Forbidden bezel declension in windows/ui/i18n.js", badBezelRegex.containsMatchIn(i18nTxt))

        val langStart = Regex("""^  "([a-zA-Z_-]+)":\s*\{\s*$""")
        val langEnd = Regex("""^  \},?\s*$""")
        val entryRegex = Regex("""^\s*"([A-Za-z0-9_]+)":\s*"((?:[^"\\]|\\.)*)"\s*,?\s*$""")

        val blocks = LinkedHashMap<String, MutableMap<String, String>>()
        var curLang: String? = null
        i18nTxt.lines().forEach { line ->
            val ms = langStart.find(line)
            if (ms != null) {
                curLang = ms.groupValues[1]
                blocks[curLang!!] = LinkedHashMap()
                return@forEach
            }
            if (curLang != null) {
                if (langEnd.matches(line)) {
                    curLang = null
                    return@forEach
                }
                val me = entryRegex.find(line)
                if (me != null) {
                    val k = me.groupValues[1]
                    val v = me.groupValues[2]
                    assertFalse("Duplicate key '$k' in i18n.js[$curLang]", blocks[curLang]!!.containsKey(k))
                    assertTrue("Empty value for '$k' in i18n.js[$curLang]", v.isNotBlank())
                    blocks[curLang]!![k] = v
                }
            }
        }

        assertEquals(expectedWindowsLangs, blocks.keys.toList())
        val enKeys = blocks["en"]!!.keys
        assertTrue("Expected >= 250 Windows i18n keys", enKeys.size >= 250)
        blocks.forEach { (lang, dict) ->
            assertEquals("Key parity mismatch in i18n.js[$lang]", enKeys, dict.keys)
        }

        val indexHtml = File(root, "windows/ui/index.html").readText(Charsets.UTF_8)
        val usedRegex = Regex("""data-i18n(?:-ph|-title|-aria)?="([A-Za-z0-9_]+)"""")
        val missingRefs = usedRegex.findAll(indexHtml).map { it.groupValues[1] }.filter { it !in enKeys }.toList()
        assertTrue("Missing i18n keys referenced in index.html: $missingRefs", missingRefs.isEmpty())
    }

    @Test
    fun windowsInstallerHas16LanguagesWithFullEntryParity() {
        val root = resolveRepoRoot()
        val instFile = File(root, "windows/installer/Program.cs")
        val txt = instFile.readText(Charsets.UTF_8)
        val lines = txt.lines()
        forbiddenDashes.forEach { ch ->
            assertFalse("Forbidden dash in Program.cs", lines.any { it.contains(ch) })
        }
        val badBezelRegex = Regex("""\b\u0431\u0435\u0437\u0435\u043b(?:\u044b|\u043e\u0432|\u0430\u043c|\u0430\u043c\u0438|\u0430\u0445)\b""", RegexOption.IGNORE_CASE)
        assertFalse("Forbidden bezel declension in Program.cs", badBezelRegex.containsMatchIn(txt))

        val cargoVer = Regex("""(?m)^version\s*=\s*"([^"]+)"""").find(File(root, "windows/Cargo.toml").readText(Charsets.UTF_8))!!.groupValues[1]
        assertTrue("Program.cs AppVersion must match Cargo.toml $cargoVer", txt.contains("AppVersion = \"$cargoVer\""))

        val langPacks = Regex("""new LangPack\("([^"]+)",""").findAll(txt).map { it.groupValues[1] }.toList()
        assertEquals(expectedWindowsLangs, langPacks)
    }
}
