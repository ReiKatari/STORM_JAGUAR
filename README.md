<p align="center">
  <img src="logo.png" width="220" alt="STORM JAGUAR Logo" />
</p>

<h1 align="center">STORM JAGUAR</h1>

<p align="center">
  <strong>Кроссплатформенный эмулятор Atari Jaguar, Atari Jaguar CD и Atari Lynx для Android и Windows x64 (VirtualJaguar + Handy + Vulkan 1.1 + OpenGL ES 3.2 + RetroArch librashader + 3D-скины + системные безелы + RetroAchievements + интерфейс Watermelon / AuroraFluid)</strong><br />
  Версия <code>1.0.2</code> | Платформы: <code>Android (arm64-v8a, armeabi-v7a, x86_64)</code> и <code>Windows x64</code>
</p>

<p align="center">
  <a href="https://github.com/ReiKatari/STORM_JAGUAR">GitHub Repository</a> -
  <a href="https://github.com/ReiKatari/STORM_JAGUAR/releases/tag/1.0.2">Релиз STORM JAGUAR 1.0.2</a> -
  <a href="https://stormgamesworld.ru/programs?repo=STORM_JAGUAR">Страница на STORM GAMES WORLD</a> -
  <a href="PRIVACY_POLICY.md">Политика конфиденциальности (Privacy Policy)</a> -
  <a href="THIRD_PARTY_LICENSES.md">Лицензии и компоненты (Third-Party Licenses)</a>
</p>

---

## О проекте

**STORM JAGUAR** - это 100% бесплатный эмулятор с открытым исходным кодом (без рекламы, без подписок и без телеметрии) для домашних и портативных консолей **Atari Jaguar**, **Atari Jaguar CD** и **Atari Lynx** на **Android 8.0+ (API 26+)** и **Windows 10/11 (x64)**.

Проект выполнен в фирменном визуальном стиле экосистемы **STORM** (единая дизайн-система **Watermelon** на Android и **AuroraFluid** на Windows), открывается в полноэкранном режиме без системных панелей, объединяет изолированные нативные бэкенды **VirtualJaguar** и **Handy**, ускорение **Vulkan 1.1 / OpenGL ES 3.2**, шейдеры **RetroArch librashader (`.glsl` / `.glslp` / `.slang` / `.slangp`)**, процедурные **3D-скины** и **безелы**, аутентичную **12-клавишную цифровую клавиатуру Atari Jaguar** и кнопки **`OPT1` / `OPT2` Atari Lynx**, **двухступенчатую стереопанораму**, **калибровочные таблицы ТВ**, **достижения RetroAchievements** и встроенный каталог **STORM GAMES WORLD**.

---

## Что нового в версии 1.0.2

- **Уникальная неоновая иконка без рамок:** заменены временные ресурсы иконки на собственный фирменный логотип `STORM JAGUAR` для Android (`logo.png`, `drawable/storm_jaguar_logo.png`, адаптивные `mipmap-*/ic_launcher*.png`) и Windows (`assets/icon_512.png`, `assets/AppIcon.ico`).
- **Полная русская документация и благодарности:** оформлен подробный `README.md` по эталонной структуре с описанием платформ, форматов, управления, сборки и полным списком авторов открытых библиотек.
- **Полный паритет Block 24 (316 правил):** единая номенклатура 12 локалей, `FlowRow` вместо горизонтальных скролл-лент, сворачиваемая 12-клавишная клавиатура Jaguar и кнопки `OPT1`/`OPT2` Lynx, `alignas(64)`, переиспользуемый `rewind_scratch`, кэширование `std::exp` в `StormAudioStereoPanorama.hpp` и флаги оптимизации Release (`/Gy /OPT:REF /OPT:ICF`, `--gc-sections`).

---

## Поддерживаемые платформы и форматы

| Платформа | Расширения файлов | Бэкенд | Особенности |
| --- | --- | --- | --- |
| **Atari Jaguar** | `.j64`, `.jag`, `.rom`, `.abs`, `.cof`, `.bin`, `.zip`, `.7z` | `VirtualJaguar` | 64-битный картриджный режим, сворачиваемая 12-клавишная цифровая клавиатура (`0-9`, `*`, `#`), аутентичные 3D-скины и безелы |
| **Atari Jaguar CD** | `.cdi`, `.cue`, `.chd`, `.zip` | `VirtualJaguar` | Поддержка дисковых образов и CHD |
| **Atari Lynx** | `.lnx`, `.lyx`, `.o`, `.zip`, `.7z` | `Handy` | Кнопки `OPT1`, `OPT2`, `Pause`, автоориентация и калиброванные палитры LCD |

---

## Ключевые возможности

- **Графика и шейдеры:** **Vulkan 1.1** и **OpenGL ES 3.2** с безопасным автоматическим откатом, многопроходные шейдеры **RetroArch** (`.glsl`, `.glslp`, `.slang`, `.slangp`, `.zip`) через **librashader**, живой предпросмотр до применения и 3D-корпуса / системные безелы с автоадаптацией под портрет и ландшафт.
- **Звук и перемотка времени назад:** низколатентный вывод **Google Oboe** (AAudio / OpenSL ES), двухступенчатый DSP-эффект **«Стереопанорама»** (`0` = `Выключено`, уровни `1..12`, моно-бас якорь ~140 Гц, кэширование коэффициентов при смене частоты дискретизации), плавное ускорение и перемотка времени назад (`rewind_scratch`, без лишних выделений памяти каждый кадр).
- **Интерфейс и локализация на 12 языков:** полная поддержка `en`, `ru`, `es`, `fr`, `de`, `it`, `pt-BR`, `id`, `ja`, `ko`, `zh-Hans`, `hi`; аутентичные испытательные таблицы ТВ (`UEIT-0167`, `TIT-0249`, `SMPTE RP 219`, `Philips PM5544`, `EBU`, `Telefunken FuBK`, `RCA Indian Head`); единые фильтры, сортировка, магазин **STORM GAMES WORLD** и встроенное обновление релизов.
- **RetroAchievements и сохранения:** поддержка **Softcore** и **Hardcore** режимов через `rcheevos`, мгновенные слоты сохранений, автосохранение, чит-коды и безопасные разрешения хранилища Android 13+.

---

## Инструкция по использованию и горячие клавиши

### Быстрый старт (Android и Windows)
1. Запустите **STORM JAGUAR** и добавьте папку с играми в **«Настройки -> Библиотека, обложки и бейджи -> Папки с ROM»** (на Android поддерживается системный выбор SAF, на Windows - перетаскивание файлов `.j64`, `.jag`, `.lnx`, `.lyx`, `.cdi`, `.zip`, `.7z` в окно программы).
2. Для игр **Atari Jaguar** откройте сворачиваемую панель 12-клавишной цифровой клавиатуры прямо из игрового оверлея; для **Atari Lynx** используйте выделенные кнопки **`OPT1` / `OPT2`**.
3. Настройте **3D-скин**, **безел**, **шейдер RetroArch**, **разрешение** и **раскладку** отдельно для Jaguar и Lynx в настройках или в меню паузы.
4. Переназначьте физический геймпад или клавиатуру в разделе **«Настройки -> Управление, экраны и 3D-скины»**.

### Горячие клавиши (Windows)
- **Управление:** Стрелки / `WASD` (D-Pad), `Z` / `J` (B), `X` / `K` (A), `C` / `L` (C), `Q` / `E` (`OPT1` / `OPT2`), `Enter` (Start / Pause), `Backspace` (Option), поддержка геймпадов **XInput**.
- **`Esc`** - Открыть / закрыть меню паузы
- **`F5` / `F8`** - Быстрое сохранение / Быстрая загрузка
- **`Space`** - Ускорение эмуляции (Fast-Forward)
- **`R`** - Перемотка времени назад (Rewind)
- **`F11`** - Полноэкранный режим
- **`F12`** - Сохранить скриншот в PNG

---

## Сборка из исходного кода

### Требования
- **Android:** JDK 21, Android SDK 36 (`minSdk = 26`), NDK `28.0.13004108`, CMake `3.22.1+`, Ninja.
- **Windows x64:** Visual Studio 2022 / Insiders (MSVC), CMake, Ninja, Windows SDK 10.0, .NET 10 SDK.

### Команды сборки
```bash
git clone https://github.com/ReiKatari/STORM_JAGUAR.git
cd STORM_JAGUAR

# 1. Нативное ядро и тесты (Windows x64, низконагруженная сборка)
cmake -S core -B core/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build core/build_win --parallel 4
./core/build_win/core_smoke_test.exe

# 2. Клиент Windows x64 (.NET 10 + Avalonia)
dotnet publish windows/src/StormJaguar.Desktop/StormJaguar.Desktop.csproj -c Release -r win-x64 --self-contained true -m:2

# 3. Релизная сборка Android APK (низконагруженная сборка)
./gradlew :app:assembleRelease --max-workers=2 -Dorg.gradle.priority=low
```

Готовые артефакты сохраняются в `releases/`:
- `releases/STORM_JAGUAR_1.0.2.apk`
- `releases/STORM_JAGUAR_1.0.2_Windows.zip`
- `releases/STORM_JAGUAR_1.0.2_Setup.exe`

---

## Благодарности и открытые проекты (Credits)

Проект **STORM JAGUAR** создан благодаря тестированию сообщества и выдающейся работе авторов открытых проектов:

- **[master1274 (4PDA)](https://4pda.to/forum/index.php?showuser=5042804)** - особая благодарность за тестирование, подробные отчёты об ошибках и предложения по улучшению интерфейса и удобства использования.
- **[VirtualJaguar](https://github.com/libretro/virtualjaguar-libretro)** (**Shamus**, **James Hammons**, команда libretro и участники) - ядро эмуляции **Atari Jaguar** и **Atari Jaguar CD**.
- **[Handy](https://github.com/libretro/libretro-handy)** (**K. Wilkins**, **D. J. H.**, команда libretro и участники) - ядро эмуляции **Atari Lynx**.
- **[RetroAchievements / rcheevos](https://github.com/RetroAchievements/rcheevos)** (**Jamiras** и сообщество RetroAchievements) - официальная C-библиотека хеширования ROM, достижений Softcore/Hardcore, таблиц лидеров и Rich Presence.
- **[librashader](https://github.com/SnowflakePowered/librashader)** (**Ronny Chan / SnowflakePowered**) - высокопроизводительный движок шейдеров RetroArch `.slangp` для OpenGL ES 3 и Vulkan.
- **[Google Oboe](https://github.com/google/oboe)** - низколатентный вывод аудио AAudio / OpenSL ES на Android.
- **[WatermelonDS](https://github.com/SapphireRhodonite/WatermelonDS)** (**SapphireRhodonite**) - референс визуальной дизайн-системы, структуры настроек и меню паузы.
- **[Avalonia UI](https://avaloniaui.net/)** - кроссплатформенный UI-фреймворк клиента Windows x64.
- **[SkiaSharp](https://github.com/mono/SkiaSharp)** - высокоскоростной 2D-рендеринг интерфейса и шейдерных эффектов на Windows.
- **[Jetpack Compose](https://developer.android.com/compose)** - современный декларативный UI-инструментарий Android.
- **[Coil](https://github.com/coil-kt/coil)** - асинхронная загрузка и кэширование обложек ROM.
- **[Libretro Thumbnails](https://github.com/libretro-thumbnails/libretro-thumbnails)** - источник обложек и скриншотов игр для библиотеки.

Политика конфиденциальности: [PRIVACY_POLICY.md](PRIVACY_POLICY.md) (данные не собираются и не передаются третьим лицам). Сторонние лицензии (включая MPL-2.0 / GPL-компоненты): [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md). Страница проекта: [STORM GAMES WORLD](https://stormgamesworld.ru/programs?repo=STORM_JAGUAR).
