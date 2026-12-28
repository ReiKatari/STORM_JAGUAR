package com.stormjaguar.emulator.sgw

import android.net.Uri
import com.stormjaguar.emulator.model.ConsoleSystem
import com.stormjaguar.emulator.model.RomEntry
import kotlinx.serialization.Serializable
import ru.stormgames.jaguar.NativeCore

enum class SgwPlatform(
    val platformId: Int,
    val displayName: String,
    val linkedGroup: String,
    val queryApi: Boolean = true,
) {
    JAGUAR(45, "Atari Jaguar", "atari_jaguar_lynx_family"),
    LYNX(46, "Atari Lynx", "atari_jaguar_lynx_family"),
    JAGUAR_HOMEBREW(0, "Atari Jaguar Homebrew", "atari_jaguar_lynx_family", queryApi = false),
    JAGUAR_CD(68, "Atari Jaguar CD", "atari_jaguar_lynx_family"),
    COJAG(408, "Atari Cojag", "atari_jaguar_lynx_family"),
    LYNX_II(0, "Atari Lynx II", "atari_jaguar_lynx_family", queryApi = false);

    fun toConsoleSystem(): ConsoleSystem = when (this) {
        JAGUAR -> ConsoleSystem.JAGUAR
        LYNX -> ConsoleSystem.LYNX
        JAGUAR_HOMEBREW -> ConsoleSystem.JAGUAR_HOMEBREW
        JAGUAR_CD -> ConsoleSystem.JAGUAR_CD
        COJAG -> ConsoleSystem.COJAG
        LYNX_II -> ConsoleSystem.LYNX_II
    }

    val sgwId: Int get() = platformId

    fun matchesPlatform(other: SgwPlatform): Boolean =
        this == other || linkedGroup == other.linkedGroup

    companion object {
        fun matchesFilter(filterPlatform: SgwPlatform?, entry: SgwGameEntry): Boolean =
            filterPlatform == null || entry.platform.matchesPlatform(filterPlatform)

        fun fromPlatformId(id: Int): SgwPlatform? =
            entries.firstOrNull { it.platformId == id }

        fun fromConsoleSystem(system: ConsoleSystem): SgwPlatform = when (system) {
            ConsoleSystem.JAGUAR -> JAGUAR
            ConsoleSystem.LYNX -> LYNX
            ConsoleSystem.JAGUAR_HOMEBREW -> JAGUAR_HOMEBREW
            ConsoleSystem.JAGUAR_CD -> JAGUAR_CD
            ConsoleSystem.COJAG -> COJAG
            ConsoleSystem.LYNX_II -> LYNX_II
        }

        fun fromNativePlatform(platform: Int): SgwPlatform = when (platform) {
            NativeCore.PLATFORM_LYNX -> LYNX
            NativeCore.PLATFORM_JAGUAR_HOMEBREW -> JAGUAR_HOMEBREW
            NativeCore.PLATFORM_JAGUAR_CD -> JAGUAR_CD
            NativeCore.PLATFORM_COJAG -> COJAG
            NativeCore.PLATFORM_LYNX_II -> LYNX_II
            else -> JAGUAR
        }
    }
}

enum class SgwSourceKind {
    MAIN_CATALOG,
    TRANSLATION,
}

enum class SgwEntryStatus {
    NOT_INSTALLED,
    INSTALLED,
    UPDATE_AVAILABLE,
}

data class SgwTranslationRelease(
    val id: Int,
    val gameId: Int,
    val version: String,
    val translatorTeam: String,
    val notes: String,
    val fileUrl: String,
    val fileSizeBytes: Long,
    val updatedAt: String,
    val translationType: String? = null,
    val progress: Int? = null,
    val fileName: String? = null,
    val chdSha1: String? = null,
    val md5: String? = null,
    val crc: String? = null,
)

data class SgwGameEntry(
    val id: Int,
    val title: String,
    val normalizedTitle: String,
    val platform: SgwPlatform,
    val version: String,
    val releaseYear: Int?,
    val fileSizeBytes: Long,
    val coverUrl: String?,
    val downloadUrl: String,
    val fallbackDownloadUrl: String?,
    val sourceKind: SgwSourceKind,
    val hasTranslation: Boolean = false,
    val translatorTeam: String? = null,
    val translationReleaseId: Int? = null,
    val isStormTeam: Boolean = false,
    val regions: List<String> = emptyList(),
    val codeName: String? = null,
    val serialId: String? = null,
    val translationVersion: String? = null,
    val translationType: String? = null,
    val translationProgress: Int? = null,
    val translationNotes: String? = null,
    val fallbackDownloadUrls: List<String> = emptyList(),
    val md5: String? = null,
    val crc: String? = null,
    val fileName: String? = null,
    val gameVersion: String? = null,
    val chdSha1: String? = null,
) {
    val entryKey: String
        get() = "${platform.name}_${sourceKind.name}_${id}_${translationReleaseId ?: 0}"
}

data class SgwUpdateCandidate(
    val localRom: RomEntry,
    val localVersion: String?,
    val remoteEntry: SgwGameEntry,
    val updateReason: SgwUpdateReason,
)

enum class SgwUpdateReason {
    NEWER_VERSION,
    RUSSIAN_TRANSLATION_AVAILABLE,
    TRANSLATION_UPDATE,
}

data class SgwCatalogSnapshot(
    val gbGames: List<SgwGameEntry> = emptyList(),
    val gbcGames: List<SgwGameEntry> = emptyList(),
    val gbaGames: List<SgwGameEntry> = emptyList(),
    val pokemonMiniGames: List<SgwGameEntry> = emptyList(),
    val translations: List<SgwGameEntry> = emptyList(),
    val updates: List<SgwUpdateCandidate> = emptyList(),
    val fetchedAtEpochMs: Long = 0L,
    val errorMessage: String? = null,
) {
    val allMainGames: List<SgwGameEntry>
        get() = gbGames + gbcGames + gbaGames + pokemonMiniGames
}

data class SgwDownloadProgress(
    val entryId: Int,
    val title: String,
    val downloadedBytes: Long,
    val totalBytes: Long,
    val statusText: String,
    val isCompleted: Boolean = false,
    val isError: Boolean = false,
)

data class SgwReplaceResult(
    val success: Boolean,
    val newRomUri: Uri? = null,
    val newFileName: String? = null,
    val migratedSavesCount: Int = 0,
    val migratedStatesCount: Int = 0,
    val errorMessage: String? = null,
    val httpStatusCode: Int? = null,
)

@Serializable
data class SgwInstalledMeta(
    val uriString: String = "",
    val gameId: Int = 0,
    val releaseId: Int = 0,
    val platform: SgwPlatform? = null,
    val version: String = "",
    val translationVersion: String? = null,
    val internalBuild: Int = 0,
    val md5: String? = null,
    val crc32: String? = null,
    val chdSha1: String? = null,
    val isRussian: Boolean = false,
    val isTranslated: Boolean = false,
    val isStormTeam: Boolean = false,
    val translatorTeam: String? = null,
    val fileName: String = "",
    val regions: List<String> = emptyList(),
    val installedAtEpochMs: Long = 0L,
)
