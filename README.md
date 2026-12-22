<p align="center"><img src="logo.png" width="220" alt="STORM JAGUAR Logo" /></p>
<h1 align="center">STORM JAGUAR</h1>
<img src="https://img.shields.io/badge/Platform-Android%20%7C%20Windows%20x64-0EA5E9" alt="Platform" />
<img src="https://img.shields.io/badge/Core-VirtualJaguar%20%2B%20Handy-10B981" alt="Core" />
<img src="https://img.shields.io/badge/Android-Kotlin%20%2B%20Compose-7F52FF" alt="Android" />
<img src="https://img.shields.io/badge/Desktop-.NET%2010%20%2B%20Avalonia-512BD4" alt="Desktop" />
<img src="https://img.shields.io/badge/Graphics-Vulkan%201.1%20%7C%20GLES%203.2%20%7C%20librashader-F59E0B" alt="Graphics" />
<img src="https://img.shields.io/badge/License-GPL%20%2F%20MPL%20%2F%20Zlib-22C55E" alt="License" />

> 100% бесплатный открытый эмулятор **Atari Jaguar**, **Atari Jaguar CD** и **Atari Lynx** для Android и Windows x64 на базе изолированных ядер VirtualJaguar и Handy с детерминированными быстрыми сохранениями, перемоткой времени назад, Vulkan 1.1 / OpenGL ES 3.2, шейдерами RetroArch librashader и RetroAchievements.

**Версия:** `1.0.4` | **GitHub:** [ReiKatari/STORM_JAGUAR](https://github.com/ReiKatari/STORM_JAGUAR) | **Релизы:** [1.0.4](https://github.com/ReiKatari/STORM_JAGUAR/releases/tag/1.0.4) | **STORM GAMES WORLD:** [Страница проекта](https://stormgamesworld.ru/programs?repo=STORM_JAGUAR) | **Конфиденциальность:** [PRIVACY_POLICY.md](PRIVACY_POLICY.md) | **Лицензии:** [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md)

## О проекте

**STORM JAGUAR** - кроссплатформенный эмулятор домашних и портативных консолей **Atari Jaguar**, **Atari Jaguar CD** и **Atari Lynx** для **Android 8.0+ (API 26+)** и **Windows 10/11 (x64)**. Проект построен в единой дизайн-системе **Watermelon** (Android) и **AuroraFluid** (Windows), запускается в полноэкранном режиме без системных панелей и объединяет нативные бэкенды **VirtualJaguar** и **Handy** с фирменным ускорением **STORM COMPILER**.

В версии **1.0.4** устранено удержание висячих указателей функций в `LibretroApi::close()` после выгрузки библиотеки ядра, добавлен резервный поиск дочерних DLL по каталогу `storm_jaguar_core.dll` через `GetModuleHandleExA`, исправлен сбой доступа в `Handy` при загрузке `.lnx` из памяти без `lynxboot.img`, а также подтверждена побайтовая детерминированность быстрых сохранений (`SSJV`, `2621440` байт) и файлового цикла сохранения/загрузки в нативных тестах `core_smoke_test`.

## Технологический стек

- **Ядро и нативная часть**: C++17, C11, CMake, Ninja, VirtualJaguar (Atari Jaguar / CD), Handy (Atari Lynx), libchdr, rcheevos (RetroAchievements), STORM COMPILER (SIMD SSE2 / AVX2 / NEON, FastMemCache `alignas(64)`)
- **Android-клиент**: Kotlin, Jetpack Compose, Material 3, Android NDK 28, SDK 36 (`minSdk 26`), Coil, Scoped Storage (`/storage/emulated/0/STORM JAGUAR/`)
- **Windows-клиент**: .NET 10, Avalonia UI, SkiaSharp, XInput, WinMM Audio, Inno Setup
- **Графика и шейдеры**: Vulkan 1.1, OpenGL ES 3.2 с автоматическим откатом, RetroArch librashader (`.glsl`, `.glslp`, `.slang`, `.slangp`), libadrenotools (кастомные драйверы Turnip / Qualcomm), 3D-скины и системные безелы
- **Аудио и обработка**: Google Oboe (AAudio / OpenSL ES), двухступенчатая стереопанорама (`StormAudioStereoPanorama.hpp` с моно-бас якорем и кэшированием коэффициентов)
- **Экосистема и данные**: RetroAchievements Softcore / Hardcore, каталог STORM GAMES WORLD, Libretro Thumbnails, встроенное обновление релизов, локализация на 12 языков

## Поддерживаемые платформы и форматы

| Платформа | Расширения файлов | Ядро | BIOS и особенности |
| --- | --- | --- | --- |
| **Atari Jaguar** | `.j64`, `.jag`, `.rom`, `.abs`, `.cof`, `.bin`, `.zip`, `.7z` | `VirtualJaguar` | Встроенный HLE-загрузчик (опциональный оригинальный BIOS), сворачиваемая 12-клавишная клавиатура (`0-9`, `*`, `#`), 3D-скины и безелы |
| **Atari Jaguar CD** | `.cdi`, `.cue`, `.chd`, `.zip` | `VirtualJaguar` | Поддержка дисковых образов CD и сжатых архивов `CHD` через `libchdr` |
| **Atari Lynx** | `.lnx`, `.lyx`, `.o`, `.zip`, `.7z` | `Handy` | Встроенная HLE-инициализация при отсутствии `lynxboot.img`, выделенные кнопки `OPT1`, `OPT2`, `Pause`, автоповорот и палитры LCD |

### Релизные пакеты

| Платформа | Файл | Описание |
| --- | --- | --- |
| **Android (Universal)** | `STORM_JAGUAR_1.0.3.apk` | Подписанный APK (`arm64-v8a`, `armeabi-v7a`, `x86_64`, V1+V2+V3) |
| **Windows x64 (Установщик)** | `STORM_JAGUAR_1.0.3_Setup.exe` | Автономный мастер установки для Windows 10/11 x64 |
| **Windows x64 (Портативная)** | `STORM_JAGUAR_1.0.3_Windows.zip` | Портативный архив без установки |

## Ключевые возможности

- **Изолированные нативные ядра и STORM COMPILER**: динамическая загрузка **VirtualJaguar** и **Handy** с безопасной очисткой всех указателей функций при выгрузке, резервным поиском DLL рядом с `storm_jaguar_core.dll`, SIMD-преобразованием кадров (`SSE2` / `AVX2` / `NEON`), `FastMemCache` с выравниванием 64 байта и нулевыми лишними аллокациями в горячем пути (`rewind_scratch`).
- **Детерминированные Quick Save/Load и Rewind**: мгновенное сохранение и загрузка в **слот 0** (кнопки на виртуальном оверлее Android, `F5` / `F8` на Windows) и ручные слоты `1..10` с миниатюрами PNG и сохранением состояния RetroAchievements (`.raprog`). Включает побайтово проверенную сериализацию `SSJV` (`2621440` байт) для VirtualJaguar и безопасную перемотку времени назад (блокируется в Hardcore-режиме).
- **Графика, шейдеры и драйверы GPU**: **Vulkan 1.1** и **OpenGL ES 3.2** с безопасным откатом, многопроходные шейдеры **RetroArch librashader** с живым предпросмотром, поддержка пользовательских драйверов **Turnip / Qualcomm** через `libadrenotools`, аутентичные 3D-скины, безелы и испытательные таблицы ТВ (`UEIT-0167`, `TIT-0249`, `SMPTE RP 219`, `Philips PM5544`, `EBU`, `Telefunken FuBK`, `RCA Indian Head`).
- **Звук студийного уровня**: вывод через **Google Oboe** (Android) и **WinMM** (Windows) с двухступенчатой **стереопанорамой** (`0` = `Выключено`, уровни `1..12`, моно-бас якорь, мягкий лимитер и кэширование коэффициентов фильтра).
- **Единый каталог данных Android (`/storage/emulated/0/STORM JAGUAR/`)**: стандартные подпапки `bios`, `saves`, `states`, `cheats`, `covers`, `screenshots`, `shaders`, `bezels`, `roms`, `logs`, `settings`, `drivers`, `cache` с неразрушающей миграцией и откатом на Scoped Storage.
- **Читы, RAM-поиск, RetroAchievements и мультиплеер**: встроенный поиск значений в памяти, IPS/UPS/BPS-патчи, **RetroAchievements** (`rcheevos`, Softcore и Hardcore), заготовка сетевого транспорта (LAN / Netplay), интеграция каталога **STORM GAMES WORLD** и автообновление.
- **Локализация на 12 языков**: `en`, `ru`, `es`, `fr`, `de`, `it`, `pt-BR`, `id`, `ja`, `ko`, `zh-Hans`, `hi` без сокращений и с единой терминологией.

## Инструкция по использованию и горячие клавиши

### Быстрый старт (Android и Windows)
1. Запустите **STORM JAGUAR** и укажите папку с ROM в разделе **«Настройки -> Библиотека, обложки и бейджи -> Папки с ROM»** (на Android поддерживается системный выбор SAF, на Windows - перетаскивание файлов `.j64`, `.jag`, `.cdi`, `.chd`, `.lnx`, `.lyx`, `.zip`, `.7z`).
2. Сохранения, состояния, BIOS, шейдеры и логи на Android хранятся в `/storage/emulated/0/STORM JAGUAR/` (или в закрытом каталоге приложения при отсутствии разрешения «Доступ ко всем файлам»).
3. Для игр **Atari Jaguar** раскройте сворачиваемую 12-клавишную цифровую клавиатуру прямо в оверлее; для **Atari Lynx** используйте выделенные кнопки **`OPT1` / `OPT2`**.
4. Быстрое сохранение и загрузка доступны прямо в игровом оверлее Android (слот `0`) и через меню паузы / физический геймпад (слоты `1..10`).
5. При необходимости выберите **3D-скин**, **безел**, **шейдер RetroArch** и **уровень стереопанорамы** отдельно для Jaguar и Lynx.

### Горячие клавиши (Windows)
- **Управление**: Стрелки / `WASD` (D-Pad), `Z` / `J` (`B`), `X` / `K` (`A`), `C` / `L` (`C`), `Q` / `E` (`OPT1` / `OPT2`), `Enter` (`Start` / `Pause`), `Backspace` (`Option`), геймпады **XInput**
- **`F5`** - Быстрое сохранение в активный слот (по умолчанию слот 0)
- **`F8`** - Быстрая загрузка из активного слота
- **`F6` / `F7`** - Предыдущий / следующий слот сохранения (`1..10`)
- **`Esc`** - Открыть / закрыть меню паузы
- **`F11`** - Полноэкранный режим
- **`Space`** - Ускорение эмуляции (Fast-Forward)
- **`R`** - Перемотка времени назад (Rewind)
- **`F12`** - Скриншот в PNG

## Сборка из исходного кода

### Требования
- **Android**: JDK 21, Android SDK 36 (`minSdk = 26`), NDK `28.0.13004108`, CMake `3.22.1+`, Ninja
- **Windows x64**: Visual Studio 2022 / Insiders (MSVC), CMake, Ninja, Windows SDK 10.0, .NET 10 SDK, Inno Setup 6

### Команды сборки
```bash
git clone https://github.com/ReiKatari/STORM_JAGUAR.git
cd STORM_JAGUAR

# 1. Нативное ядро и детерминированные smoke-тесты (низкая нагрузка на ЦП)
cmake -S core -B core/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build core/build_win --parallel 2
./core/build_win/core_smoke_test.exe

# 2. Клиент Windows x64 (.NET 10 + Avalonia)
dotnet publish windows/src/StormJaguar.Desktop/StormJaguar.Desktop.csproj -c Release -r win-x64 --self-contained true -m:2

# 3. Релизный Android APK (низкая нагрузка на ЦП)
./gradlew :app:assembleRelease --max-workers=2 -Dorg.gradle.priority=low
```

## Благодарности и открытые проекты (Credits)

Проект **STORM JAGUAR** создан благодаря тестированию сообщества и открытому труду авторов библиотек и эмуляторов:

- **[master1274 (4PDA)](https://4pda.to/forum/index.php?showuser=5042804)** - особая благодарность за тестирование, подробные отчёты об ошибках и предложения по улучшению интерфейса и удобства использования.
- **[VirtualJaguar](https://github.com/libretro/virtualjaguar-libretro)** (**Shamus**, **James Hammons**, команда libretro и участники) - ядро эмуляции **Atari Jaguar** и **Atari Jaguar CD**.
- **[Handy](https://github.com/libretro/libretro-handy)** (**K. Wilkins**, **D. J. H.**, команда libretro и участники) - ядро эмуляции **Atari Lynx**.
- **[RetroAchievements / rcheevos](https://github.com/RetroAchievements/rcheevos)** (**Jamiras** и сообщество RetroAchievements) - официальная C-библиотека хеширования ROM, достижений Softcore / Hardcore, таблиц лидеров и Rich Presence.
- **[librashader](https://github.com/SnowflakePowered/librashader)** (**Ronny Chan / SnowflakePowered**) - движок шейдеров RetroArch `.slangp` для OpenGL ES 3 и Vulkan.
- **[Google Oboe](https://github.com/google/oboe)** - низколатентный вывод аудио AAudio / OpenSL ES на Android.
- **[WatermelonDS](https://github.com/SapphireRhodonite/WatermelonDS)** (**SapphireRhodonite**) - референс визуальной дизайн-системы, структуры настроек и меню паузы.
- **[Avalonia UI](https://avaloniaui.net/)** - кроссплатформенный UI-фреймворк клиента Windows x64.
- **[SkiaSharp](https://github.com/mono/SkiaSharp)** - высокоскоростной 2D-рендеринг интерфейса и эффектов на Windows.
- **[Jetpack Compose](https://developer.android.com/compose)** - декларативный UI-инструментарий Android.
- **[Coil](https://github.com/coil-kt/coil)** - асинхронная загрузка и кэширование обложек ROM.
- **[Libretro Thumbnails](https://github.com/libretro-thumbnails/libretro-thumbnails)** - источник обложек и скриншотов игр для библиотеки.

## Лицензия, конфиденциальность и информация о бесплатности

**STORM JAGUAR** - **100% бесплатное программное обеспечение с открытым исходным кодом**. В приложении нет рекламы, встроенных покупок, платных подписок и скрытой телеметрии. Эмулятор не включает защищённые авторским правом BIOS-файлы или игровые образы.

- Лицензии проекта и компонентов: [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) (включая GPL / MPL-2.0 / Zlib-компоненты)
- Политика конфиденциальности: [PRIVACY_POLICY.md](PRIVACY_POLICY.md)
- Страница проекта и официальные загрузки: [STORM GAMES WORLD](https://stormgamesworld.ru/programs?repo=STORM_JAGUAR)
