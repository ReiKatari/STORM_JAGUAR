# Third-Party Licenses - STORM JAGUAR

STORM JAGUAR integrates the following open-source libraries and emulation cores:

- **Virtual Jaguar (libretro)** - Atari Jaguar / Jaguar CD / Cojag core
  - Repository: https://github.com/libretro/virtualjaguar-libretro
  - Pinned commit: `f0f6e0e0f82cecb9ec1157ec60a22492a23e7fcb`
  - License: GPL-3.0-or-later (original authors: David Raingeard, James Hammons, libretro contributors)
- **Handy (libretro)** - Atari Lynx core
  - Repository: https://github.com/libretro/libretro-handy
  - Pinned commit: `bc55d462f0b2d6b073ea93dc552ebd73cec60fd1`
  - License: Zlib (original author: Keith Wilkins, libretro contributors)
- **libchdr / lzma / miniz / zstd** - Disc image compression support (vendored inside Virtual Jaguar)
  - License: BSD-3-Clause / Public Domain / MIT
- **rcheevos** - RetroAchievements hashing and runtime (`RC_CONSOLE_ATARI_JAGUAR=17`, `RC_CONSOLE_ATARI_JAGUAR_CD=77`, `RC_CONSOLE_ATARI_LYNX=13`)
  - License: MIT
- **Oboe** - Low-latency Android audio engine
  - License: Apache-2.0
- **librashader** - Cross-platform slang shader runtime
  - License: MPL-2.0 / MIT
- **libadrenotools** - Custom Adreno Vulkan driver loader (arm64-v8a)
  - License: BSD-3-Clause
- **Avalonia UI / SkiaSharp** - Windows x64 desktop frontend
  - License: MIT

---

Mozilla Public License Version 2.0
==================================

Copyright (c) 2026 STORM TEAM (https://stormgamesworld.ru / https://github.com/ReiKatari/STORM_JAGUAR)

This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
If a copy of the MPL was not distributed with this file, You can obtain one at
https://mozilla.org/MPL/2.0/.

Third-Party Components and Notices (see THIRD_PARTY_LICENSES.md for pinned commits):
- Virtual Jaguar (https://github.com/libretro/virtualjaguar-libretro): GNU General Public License v3.0 or later (GPL-3.0-or-later) (Atari Jaguar / CD)
- Handy (https://github.com/libretro/libretro-handy): zlib / libpng License (Atari Lynx / Lynx II)
- RetroAchievements rcheevos (https://github.com/RetroAchievements/rcheevos): MIT License
- zlib 1.3.2 (https://zlib.net): zlib License
- Google Oboe (https://github.com/google/oboe): Apache License 2.0
- libadrenotools: BSD-2-Clause License
- librashader: MPL-2.0 / MIT License
- STORM AURORA FLUID UI & STORM JAGUAR original code: MPL-2.0
