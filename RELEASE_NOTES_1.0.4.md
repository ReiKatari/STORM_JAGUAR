# STORM JAGUAR 1.0.4

## Русский (RU)
- **Block 25 (E318-E322, 322 правила EQ8 Ultra):**
  - Агрессивная двухтаповая стереопанорама без клиппинга (`StormAudioStereoPanorama.hpp` + Windows C#): вогнутая кривая `pow(t, 0.68)`, ширина `1.0x-3.80x`, моно-бас якорь `125 Гц`, буфер задержки `512` сэмплов, двухступенчатый all-pass (`0.65` / `-0.54`), двухтаповый Haas-декоррелятор (`0.72` / `-0.42`), побайтовый pass-through на уровне `0`.
  - Проверенное окно обновлений без схлопывания вложенного скролла (`E318`) и безопасная фиксация флага запроса доступа к памяти строго по действию пользователя (`E320`, API>=30 и API<30).
  - Добавлена ветка запроса прав памяти для API < 30 и авто-пересканирование при выдаче (`E320`), скорости ускорения/перемотки перенесены во вкладку «Управление» клиента Windows (`E322`).

## English (EN)
- **Block 25 (E318-E322, 322 rules EQ8 Ultra):**
  - Aggressive clip-free dual-tap Haas Stereo Panorama DSP (`StormAudioStereoPanorama.hpp` + Windows C#): concave curve `pow(t, 0.68)`, width `1.0x-3.80x`, `125 Hz` mono-bass anchor, `512`-sample delay ring, 2-stage all-pass (`0.65` / `-0.54`), dual-tap decorrelator (`0.72` / `-0.42`), bit-exact level `0` pass-through.
  - Bounded update dialog without nested outer scroll (`E318`) and safe first-launch storage permission dialog (`E320`, API>=30 and API<30, committed on user action).
  - Added API < 30 storage permission branch with auto-rescan on grant (`E320`) and moved FF/Rewind speed controls into Windows Input tab (`E322`).

## Espanol (ES)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322 reglas):** Panorama estereo dual-tap agresivo sin clipping (`pow(t, 0.68)`, `512` muestras), ventana de actualizacion acotada, dialogo seguro de permisos de almacenamiento y controles de velocidad unificados.

## Francais (FR)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322 regles) :** Panorama stereo dual-tap agressif sans ecretage (`pow(t, 0.68)`, `512` echantillons), fenetre de mise a jour bornee, dialogue d'autorisation de stockage sur et vitesses unifiees.

## Deutsch (DE)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322 Regeln):** Aggressives verzerrungsfreies Dual-Tap-Haas-Stereopanorama (`pow(t, 0.68)`, `512` Samples), begrenzte Update-Dialoghoehe, sicherer Speicherberechtigungsdialog und bereinigte Geschwindigkeitseinstellungen.

## Italiano (IT)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322 regole):** Panorama stereo dual-tap aggressivo senza clipping (`pow(t, 0.68)`, `512` campioni), finestra di aggiornamento limitata, dialogo permessi memoria sicuro e impostazioni velocita unificate.

## Portugues do Brasil (pt-BR)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322 regras):** Panorama estereo dual-tap agressivo sem clipping (`pow(t, 0.68)`, `512` amostras), janela de atualizacao limitada, dialogo seguro de permissao de armazenamento e controles de velocidade unificados.

## Bahasa Indonesia (ID)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322 aturan):** Panorama stereo dual-tap agresif tanpa kliping (`pow(t, 0.68)`, `512` sampel), dialog pembaruan terbatas, prompt izin penyimpanan aman, dan pengaturan kecepatan terpadu.

## 日本語 (JA)
- **STORM JAGUAR 1.0.4 (Block 25、E318-E322、322ルール):** クリップレス・デュアルタップHaasステレオパノラマ（`pow(t, 0.68)`、`512`サンプル）、高さ制限付き更新ダイアログ、安全なストレージ権限ダイアログ、速度設定の重複排除に対応しました。

## 한국어 (KO)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322규칙):** 클리핑 없는 듀얼탭 Haas 스테레오 파노라마(`pow(t, 0.68)`, `512`샘플), 높이 제한 업데이트 대화상자, 안전한 저장소 권한 안내 및 속도 설정 통합을 적용했습니다.

## 简体中文 (zh-Hans)
- **STORM JAGUAR 1.0.4（Block 25，E318-E322，322条规则）：** 升级无削波双抽头 Haas 立体声全景 DSP（`pow(t, 0.68)`，`512` 采样）、修复更新弹窗布局约束、完善首次启动存储权限弹窗并统一速度设置位置。

## हिन्दी (HI)
- **STORM JAGUAR 1.0.4 (Block 25, E318-E322, 322 नियम):** क्लिप-रहित डुअल-टैप Haas स्टीरियो पैनोरमा (`pow(t, 0.68)`, `512` सैंपल), सीमित अपडेट संवाद, सुरक्षित स्टोरेज अनुमति प्रॉम्प्ट और एकीकृत गति सेटिंग्स।
