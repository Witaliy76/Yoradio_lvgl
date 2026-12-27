# YoRadio 4848S040 — EN

- **Board:** 4848S040
- **Version:** `0.9.434m-r2-lvgl-beta.3.10`
- **Date:** 2026-12-27
- **Source commit:** `cee28d650b624a032c4d6c50acb1eab77eb74506`
- **Build variant:** `S3_N16R8`, board `YORADIO_BOARD_4848S040`; only `L10N_LANGUAGE` and the LittleFS AI prompt vary.
- **UI language:** EN (English)
- **AI prompt in LittleFS:** `ai/ai_prompt_en.txt` → `/ai/ai_prompt.txt`
- **Status:** night_build snapshot; Linux build and LittleFS image verified; physical device test of these exact binaries not performed.

Files in this folder:

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `bootloader.bin` | 22272 | `CF2C1CB2737408FF3EBC88DD14E3B8B81B462513DBB35ADFC8890C4292C50CE2` |
| `partitions.bin` | 3072 | `DF213A5DB8BDF71F4744DF0D33A2A61D481314D9AA5EC2B13835D5F3E0C10240` |
| `boot_app0.bin` | 8192 | `F94C5D786A7A8FAB06AC5D10E33BF37711A6697636DC037559EA19CC410A17F0` |
| `firmware.bin` | 2768576 | `628EC895B774EC4B9C3460BAF3650852FBA2F59E7C95E81BD0B4AF8A7BF4DA6A` |
| `littlefs.bin` | 8257536 | `466FFCC54BE2F6807934911DFB616200068FD5E7E9D84B4BDC22B6E75CFFD062` |

Do not mix with files from `RU/`, `PL/`, or `SK/`.

Full flashing guide (Espressif Flash Download Tool, addresses, esptool):
[`../README.md`](../README.md).
