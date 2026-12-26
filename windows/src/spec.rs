// Generated per emulator by the STORM Rust migration generator.
// Do not put secrets or personal tokens in this file.

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[allow(dead_code)]
pub enum AbiKind {
    Standard,
    Saturn,
    Spectrum,
    Windos,
    StormDs,
    Libretro3ds,
}

#[derive(Debug, Clone, Copy)]
#[allow(dead_code)]
pub struct EmulatorSpec {
    pub abi_kind: AbiKind,
    pub app_name: &'static str,
    pub slug: &'static str,
    pub gh_repo: &'static str,
    pub sgw_slug: &'static str,
    pub dll_name: &'static str,
    pub companion_dlls: &'static [&'static str],
    pub symbol_prefix: &'static str,
    pub platforms: &'static [&'static str],
    pub sgw_platform_ids: &'static [u32],
    pub libretro_systems: &'static [&'static str],
    pub rom_extensions: &'static [&'static str],
    pub has_dual_screen: bool,
    pub has_touch: bool,
    pub has_lightgun: bool,
    pub has_mic: bool,
    pub has_nfc: bool,
    pub has_disc_swap: bool,
    pub has_rumble: bool,
    pub has_vmu: bool,
    pub has_keyboard: bool,
    pub has_12key: bool,
    pub has_turbo: bool,
    pub has_lid_close: bool,
    pub default_aspect: &'static str,
    pub buttons_spec_json: &'static str,
}

pub const APP_NAME: &str = "STORM JAGUAR";
pub const SLUG: &str = "JAGUAR";
pub const GH_REPO: &str = "STORM_JAGUAR";
pub const SGW_SLUG: &str = "STORM_JAGUAR";

pub const SPEC: EmulatorSpec = EmulatorSpec {
    abi_kind: AbiKind::Standard,
    app_name: "STORM JAGUAR",
    slug: "JAGUAR",
    gh_repo: "STORM_JAGUAR",
    sgw_slug: "STORM_JAGUAR",
    dll_name: "storm_jaguar_core.dll",
    companion_dlls: &["storm_jaguar_vj.dll", "storm_jaguar_handy.dll"],
    symbol_prefix: "storm_jaguar",
    platforms: &["Atari Jaguar", "Atari Jaguar CD", "Atari Lynx"],
    sgw_platform_ids: &[45, 46, 68, 408],
    libretro_systems: &["Atari_-_Jaguar", "Atari_-_Lynx"],
    rom_extensions: &["j64", "jag", "rom", "abs", "cof", "cue", "chd", "lnx", "lyx", "zip", "7z"],
    has_dual_screen: false,
    has_touch: false,
    has_lightgun: true,
    has_mic: false,
    has_nfc: false,
    has_disc_swap: false,
    has_rumble: true,
    has_vmu: false,
    has_keyboard: false,
    has_12key: true,
    has_turbo: false,
    has_lid_close: false,
    default_aspect: "4:3",
    buttons_spec_json: r#"{"short_name": "JAGUAR", "buttons": ["UP", "DOWN", "LEFT", "RIGHT", "SELECT", "START", "A", "B", "C", "KEY_1"], "has_turbo": false, "has_keypad": true, "has_dual_screen": false, "has_vmu": false}"#,
};
