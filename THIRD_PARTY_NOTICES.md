# Third-Party Notices - STORM JAGUAR

**STORM JAGUAR** incorporates or interacts with open-source software, emulation cores, libraries, standards, and utilities developed by their respective authors. All trademarks and copyrights belong to their respective owners.

## Attributed Components and Upstream Projects

### Ядра эмуляции и референсы

- **[VirtualJaguar](https://github.com/libretro/virtualjaguar-libretro)** (**Shamus**, **James Hammons**, команда libretro и участники) - ядро эмуляции **Atari Jaguar** и **Atari Jaguar CD**.
- **[Handy](https://github.com/libretro/libretro-handy)** (**K. Wilkins**, **D. J. H.**, команда libretro и участники) - ядро эмуляции **Atari Lynx**.

### Форматы, архивы, аудио и образы

- **[Google Oboe](https://github.com/google/oboe)** - низколатентный вывод аудио AAudio / OpenSL ES на Android.

### Шейдеры, графика и масштабирование

- **[librashader](https://github.com/SnowflakePowered/librashader)** (**Ronny Chan / SnowflakePowered**) - движок шейдеров RetroArch `.slangp` для OpenGL ES 3 и Vulkan.
- **[Libretro Thumbnails](https://github.com/libretro-thumbnails/libretro-thumbnails)** - источник обложек и скриншотов игр для библиотеки.

### Библиотеки, интерфейсные фреймворки и рантаймы

- **[WatermelonDS](https://github.com/SapphireRhodonite/WatermelonDS)** (**SapphireRhodonite**) - референс визуальной дизайн-системы, структуры настроек и меню паузы.
- **[Jetpack Compose](https://developer.android.com/compose)** - декларативный UI-инструментарий Android.
- **[Coil](https://github.com/coil-kt/coil)** - асинхронная загрузка и кэширование обложек ROM.
- **Rust, Tao, Wry, Axum, Tokio, WebView2, WASAPI, XInput, WebGL2:** авторы и сообщества соответствующих открытых проектов - основа нового настольного клиента Windows.

### Драйверы GPU

- **libadrenotools и драйверы Vulkan / Turnip для устройств Qualcomm Adreno на Android.**

### Инструменты, сервисы и тестирование

- **[master1274 (4PDA)](https://4pda.to/forum/index.php?showuser=5042804)** - особая благодарность за тестирование, подробные отчёты об ошибках и предложения по улучшению интерфейса и удобства использования.
- **[RetroAchievements / rcheevos](https://github.com/RetroAchievements/rcheevos)** (**Jamiras** и сообщество RetroAchievements) - официальная C-библиотека хеширования ROM, достижений Softcore / Hardcore, таблиц лидеров и Rich Presence.

## Prebuilt Native Libraries (Android `jniLibs`)

The repository includes prebuilt native shared libraries required for reproducible Android APK packaging:

- `app/src/main/jniLibs/arm64-v8a/liblibrashader.so`
- `app/src/main/jniLibs/armeabi-v7a/liblibrashader.so`
- `app/src/main/jniLibs/x86_64/liblibrashader.so`

## License Compliance

Upstream third-party components retain their original licenses (MIT, Apache-2.0, BSD, MPL-2.0, LGPL, or GPL as specified in their respective source trees and upstream repositories).
