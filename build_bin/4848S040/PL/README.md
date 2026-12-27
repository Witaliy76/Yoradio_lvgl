# YoRadio 4848S040 — PL

- **Board:** 4848S040
- **Version:** `0.9.434m-r2-lvgl-beta.3.10`
- **Date:** 2026-12-27
- **Source commit:** `cee28d650b624a032c4d6c50acb1eab77eb74506`
- **Build variant:** `S3_N16R8`, board `YORADIO_BOARD_4848S040`; only `L10N_LANGUAGE` and the LittleFS AI prompt vary.
- **UI language:** PL (Polski)
- **AI prompt in LittleFS:** `ai/ai_prompt_pl.txt` → `/ai/ai_prompt.txt`
- **Status:** night_build snapshot; Linux build and LittleFS image verified; physical device test of these exact binaries not performed. / Kompilacja w Linux i obraz LittleFS zweryfikowane; tych plików binarnych nie testowano na urządzeniu.

Pliki w tym katalogu:

| Plik | Size (bytes) | SHA256 |
|---|---:|---|
| `bootloader.bin` | 22272 | `58B6FF65F4CD3B5EBF981582296E61571F7F44C7E7AF0F5668C85F51D1335992` |
| `partitions.bin` | 3072 | `DF213A5DB8BDF71F4744DF0D33A2A61D481314D9AA5EC2B13835D5F3E0C10240` |
| `boot_app0.bin` | 8192 | `F94C5D786A7A8FAB06AC5D10E33BF37711A6697636DC037559EA19CC410A17F0` |
| `firmware.bin` | 2769344 | `4729681182E7060B2DC89663C1203D4685B4DAC938348C6B93F2A5EDB2E7B359` |
| `littlefs.bin` | 8257536 | `5E731896B4F0EECA97DAF4C83251785B55723FE77ECDC98BBE03E6BD279C5D68` |

Nie mieszaj z plikami z `RU/`, `EN/` lub `SK/`.

Pełna instrukcja flashowania (Espressif Flash Download Tool, adresy, esptool):
[`../README.md`](../README.md).
