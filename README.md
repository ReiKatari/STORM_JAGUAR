# STORM JAGUAR 1.0.0

Multi-system Atari Jaguar, Atari Jaguar CD, Atari Cojag, and Atari Lynx emulator for Android and Windows x64 built by STORM TEAM.

## Supported Platforms and SGW IDs
- Atari Jaguar (`atari_jaguar`, SGW ID `45`) - Virtual Jaguar core
- Atari Jaguar CD (`atari_jaguar_cd`, SGW ID `68`) - Virtual Jaguar core (with CHD/libchdr)
- Atari Cojag (`atari_cojag`, SGW ID `408`) - Virtual Jaguar core
- Atari Lynx (`atari_lynx`, SGW ID `46`) - Handy core (optional `lynxboot.img` BIOS)

## Quality Standard
Certified against the STORM Emulator Standard (`storm.emu.qa/1`, 308 rules, E001-E308, EQ8 Ultra):
- Safe post-frame storage permission dialog and API 33 `SDK_INT` guard (E301)
- Authentic TV calibration test cards including Indian Head and live transparent background (E302, E307)
- Accurate upstream core attributions (E303)
- Empty-library scan guard and uniform onboarding actions (E304)
- SGW catalog hash merge (`md5`, `crc`, `fileSizeBytes`, `chdSha1`) with `/dl/<releaseId>` priority (E305)
- Clean MOD dropdown filtering without duplicate entries (E306)
- Dual-Stage Stereo Panorama DSP with live audio updates and Windows x64 parity (E308)

## RetroAchievements Console IDs
- Atari Lynx: `13`
- Atari Jaguar: `17`
- Atari Jaguar CD: `77`
