# YoRadio 4848S040 — SK

- **Board:** 4848S040
- **Version:** `0.9.434m-r2-lvgl-beta.3.10`
- **Date:** 2026-12-27
- **Source commit:** `cee28d650b624a032c4d6c50acb1eab77eb74506`
- **Build variant:** `S3_N16R8`, board `YORADIO_BOARD_4848S040`; only `L10N_LANGUAGE` and the LittleFS AI prompt vary.
- **UI language:** SK (Slovenčina)
- **AI prompt in LittleFS:** `ai/ai_prompt_sk.txt` → `/ai/ai_prompt.txt`
- **Status:** night_build snapshot; Linux build and LittleFS image verified; physical device test of these exact binaries not performed. / Kompilácia v Linuxe a obraz LittleFS overené; tieto binárne súbory neboli otestované na zariadení.

Súbory v tomto priečinku:

| Súbor | Size (bytes) | SHA256 |
|---|---:|---|
| `bootloader.bin` | 22272 | `DFED0E6778018B3F4DFC3F6035E3B8EB117A57DE9C65886F04562A8050F0F949` |
| `partitions.bin` | 3072 | `DF213A5DB8BDF71F4744DF0D33A2A61D481314D9AA5EC2B13835D5F3E0C10240` |
| `boot_app0.bin` | 8192 | `F94C5D786A7A8FAB06AC5D10E33BF37711A6697636DC037559EA19CC410A17F0` |
| `firmware.bin` | 2769280 | `9EB8945DF9DDF839CF1B9865327803C29A9898F103FB203560EF638EDD1517A7` |
| `littlefs.bin` | 8257536 | `DDD828CCF889E0123AE47C3F3C177FB212541BF8FA849E148DB13CBEBCA6CBA0` |

Nemiešajte so súbormi z `RU/`, `EN/` alebo `PL/`.

Úplný návod na flashovanie (Espressif Flash Download Tool, adresy, esptool):
[`../README.md`](../README.md).
