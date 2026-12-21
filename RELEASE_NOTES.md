# STORM JAGUAR 1.0.3

## Русский (RU)
- Исправлена очистка указателей функций в `LibretroApi::close()` после выгрузки библиотеки ядра (устранены сбои при повторной выгрузке и завершении сессии).
- Добавлен резервный поиск дочерних DLL (`storm_jaguar_vj.dll`, `storm_jaguar_handy.dll`) в каталоге `storm_jaguar_core.dll` через `GetModuleHandleExA`.
- Исправлен сбой доступа в ядре Handy (Atari Lynx) при загрузке `.lnx` из памяти без `lynxboot.img` (инициализация `retro_log_callback`, обработка `RETRO_ENVIRONMENT_GET_LOG_INTERFACE`, резервная поддержка `info->data`/`info->size` и защита границ заголовков/банков).
- Расширен `core_smoke_test`: добавлены детерминированные тесты сохранений `VirtualJaguar` (`SSJV`, `2621440` байт, буфер и файл) и безопасной загрузки `Handy`, а также обновлён `README.md` в едином 8-секционном формате со стеком и информацией о бесплатности.

## English (EN)
- Cleared all function pointers in `LibretroApi::close()` after unloading a core library (prevents crashes on double unload or session teardown).
- Added sibling-DLL fallback lookup (`storm_jaguar_vj.dll`, `storm_jaguar_handy.dll`) beside `storm_jaguar_core.dll` via `GetModuleHandleExA`.
- Fixed an access violation in Handy (Atari Lynx) when loading `.lnx` from memory without `lynxboot.img` (initialized `retro_log_callback`, handled `RETRO_ENVIRONMENT_GET_LOG_INTERFACE`, added `info->data`/`info->size` fallback, and guarded header/bank bounds).
- Expanded `core_smoke_test` with deterministic `VirtualJaguar` savestate round-trip checks (`SSJV`, `2621440` bytes, buffer and file) and safe `Handy` load checks, and updated `README.md` to the unified 8-section format.

## Espanol (ES)
- Se limpiaron todos los punteros en `LibretroApi::close()`, se agrego respaldo de busqueda de DLL vecinas (`GetModuleHandleExA`), se corrigio el fallo de acceso de Handy sin `lynxboot.img`, se ampliaron las pruebas deterministas de guardado y se unifico `README.md`.

## Francais (FR)
- Reinitialisation complete des pointeurs dans `LibretroApi::close()`, recherche de secours des DLL voisines (`GetModuleHandleExA`), correction du plantage Handy sans `lynxboot.img`, tests deterministes de sauvegarde ajoutes et `README.md` unifie.

## Deutsch (DE)
- Alle Funktionszeiger in `LibretroApi::close()` werden geloescht, Fallback-Suche nach Nachbar-DLLs (`GetModuleHandleExA`) hinzugefuegt, Zugriffsverletzung in Handy ohne `lynxboot.img` behoben, deterministische Savestate-Tests ergaenzt und `README.md` vereinheitlicht.

## Italiano (IT)
- Azzerati tutti i puntatori in `LibretroApi::close()`, aggiunto fallback per le DLL adiacenti (`GetModuleHandleExA`), corretta la violazione di accesso in Handy senza `lynxboot.img`, estesi i test deterministici di salvataggio e unificato `README.md`.

## Portugues do Brasil (pt-BR)
- Zerados todos os ponteiros em `LibretroApi::close()`, adicionado fallback de busca de DLLs vizinhas (`GetModuleHandleExA`), corrigida a violacao de acesso no Handy sem `lynxboot.img`, ampliados os testes deterministicos de savestate e unificado o `README.md`.

## Bahasa Indonesia (ID)
- Semua pointer fungsi di `LibretroApi::close()` dibersihkan, fallback pencarian DLL berdampingan (`GetModuleHandleExA`) ditambahkan, pelanggaran akses Handy tanpa `lynxboot.img` diperbaiki, pengujian savestate deterministik diperluas, dan `README.md` disatukan.

## 日本語 (JA)
- `LibretroApi::close()`ですべての関数ポインタをクリアし、`GetModuleHandleExA`による隣接DLL検索フォールバックを追加しました。`lynxboot.img`なしのHandyアクセス違反を修正し、決定論的セーブステートテストを追加して`README.md`を統一しました。

## 한국어 (KO)
- `LibretroApi::close()`에서 모든 함수 포인터를 초기화하고 `GetModuleHandleExA` 인접 DLL 검색 폴백을 추가했습니다. `lynxboot.img` 없는 Handy 접근 위반을 수정하고 결정론적 세이브스테이트 테스트를 확장했으며 `README.md`를 통합했습니다.

## 简体中文 (zh-Hans)
- 在 `LibretroApi::close()` 中清零全部函数指针，新增 `GetModuleHandleExA` 同目录 DLL 查找回退，修复 Handy 在缺少 `lynxboot.img` 时的访问冲突，扩展确定性即时存档测试并统一 `README.md`。

## हिन्दी (HI)
- `LibretroApi::close()` में सभी फ़ंक्शन पॉइंटर शून्य किए गए, `GetModuleHandleExA` के माध्यम से पड़ोसी DLL फ़ॉलबैक जोड़ा गया, `lynxboot.img` के बिना Handy एक्सेस उल्लंघन ठीक किया गया, निर्धारक सेवस्टेट परीक्षण जोड़े गए और `README.md` को एकीकृत किया गया।
