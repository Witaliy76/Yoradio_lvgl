## Русская часть

# build_bin — готовые прошивки YoRadio LVGL

- **Проект:** [YoRadio LVGL](https://github.com/Witaliy76/Yoradio_lvgl)
- **Версия:** `0.9.434m-r2-lvgl-beta.3.10`
- **Дата:** 27 декабря 2026
- **Source commit:** `cee28d650b624a032c4d6c50acb1eab77eb74506`
- **Поддерживаемая плата:** ESP32-4848S040
- **Языки:** [`RU`](4848S040/RU/) / [`EN`](4848S040/EN/) / [`PL`](4848S040/PL/) / [`SK`](4848S040/SK/)
- **Файловая система:** LittleFS
- **Статус:** снимок night_build; сборка и образ LittleFS проверены, физическая проверка именно этих бинарников не выполнялась

Каждая языковая папка содержит согласованный комплект из пяти файлов
(`bootloader.bin`, `partitions.bin`, `boot_app0.bin`, `firmware.bin`, `littlefs.bin`).
**Не смешивайте** `firmware.bin` и `littlefs.bin` из разных языковых пакетов.

Полная карта адресов, настройки Espressif Flash Download Tool и screenshot:

→ [`4848S040/README.md`](4848S040/README.md)

---

## English section

# build_bin — pre-built YoRadio LVGL firmware

- **Project:** [YoRadio LVGL](https://github.com/Witaliy76/Yoradio_lvgl)
- **Version:** `0.9.434m-r2-lvgl-beta.3.10`
- **Date:** 2026-12-27
- **Source commit:** `cee28d650b624a032c4d6c50acb1eab77eb74506`
- **Supported board:** ESP32-4848S040
- **Languages:** [`RU`](4848S040/RU/) / [`EN`](4848S040/EN/) / [`PL`](4848S040/PL/) / [`SK`](4848S040/SK/)
- **Filesystem:** LittleFS
- **Status:** night_build snapshot; build and LittleFS image verified, these exact binaries have not been tested on hardware

Do not mix `firmware.bin` and `littlefs.bin` across language packages.

Full flash map, Espressif Flash Download Tool settings, and screenshot:

→ [`4848S040/README.md`](4848S040/README.md)
