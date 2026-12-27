# YoRadio 4848S040 — RU

- **Board:** 4848S040
- **Version:** `0.9.434m-r2-lvgl-beta.3.10`
- **Date:** 2026-12-27
- **Source commit:** `cee28d650b624a032c4d6c50acb1eab77eb74506`
- **Build variant:** `S3_N16R8`, board `YORADIO_BOARD_4848S040`; only `L10N_LANGUAGE` and the LittleFS AI prompt vary.
- **UI language:** RU (Русский)
- **AI prompt in LittleFS:** `ai/ai_prompt_ru.txt` → `/ai/ai_prompt.txt`
- **Status:** night_build snapshot; Linux build and LittleFS image verified; physical device test of these exact binaries not performed. / Снимок night_build: сборка Linux и образ LittleFS проверены; именно эти бинарники на плате не испытаны.

Файлы в этой папке:

| Файл | Size (bytes) | SHA256 |
|---|---:|---|
| `bootloader.bin` | 22272 | `CF3B9A6E4EDD6397B85D978BA9F7F7B1261E74E2BD2F9392C22CFE717695BB5B` |
| `partitions.bin` | 3072 | `DF213A5DB8BDF71F4744DF0D33A2A61D481314D9AA5EC2B13835D5F3E0C10240` |
| `boot_app0.bin` | 8192 | `F94C5D786A7A8FAB06AC5D10E33BF37711A6697636DC037559EA19CC410A17F0` |
| `firmware.bin` | 2771680 | `FFA9893D47367A6DBA454DD260479DB87855BA9B54ACADB054B9AC42DAAD8F86` |
| `littlefs.bin` | 8257536 | `AD8BF6D7D1741E0DA4A22CA5F8E5A7244D5A1BA5B2444156A13A2A6794A1635D` |

Не смешивайте с файлами из `EN/`, `PL/` или `SK/`.

Полная инструкция прошивки (Espressif Flash Download Tool, адреса, esptool):
[`../README.md`](../README.md).
