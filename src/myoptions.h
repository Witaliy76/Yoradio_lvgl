// ===============================================
// YoRadio user options / Пользовательские настройки YoRadio
// ===============================================
// Board facts (panel, touch, GPIO, default I2S pins, SD map) come from the board
// profile selected below: see src/src/platform/board/profiles/<board>/README.md.
// This file holds only user choices and overrides.
// Факты платы (панель, тач, GPIO, пины I2S по умолчанию, карта SD) берутся из
// профиля, выбранного ниже: src/src/platform/board/profiles/<плата>/README.md.
// Здесь только пользовательский выбор и переопределения.
//   Author: Witaliy76 - https://github.com/Witaliy76
#ifndef myoptions_h
#define myoptions_h

/* ===============================================
   BOARD SELECTION / ВЫБОР ПЛАТЫ
   Concrete board identity. The PlatformIO environment selects the build family
   (SoC, flash/PSRAM class, toolchain, partitions); this line selects the board.
   Known ids: src/src/platform/board/board_id.h
   Идентичность конкретной платы. Окружение PlatformIO задаёт build family
   (SoC, класс flash/PSRAM, тулчейн, разделы); эта строка задаёт плату.
   Boards of the S3_N16R8 family / Платы семейства S3_N16R8:
     YORADIO_BOARD_4848S040     — ESP32-4848S040 (ST7701 480x480, GT911)
     YORADIO_BOARD_UEDX48480040 — VIEWE UEDX48480040E-WB-A (GC9503 480x480, FT6336U);
                                  external I2S DAC: BCLK 19, WS 48, DOUT 20; logs and
                                  flashing through the CH340 "UART" port.
   =============================================== */
#define YORADIO_BOARD YORADIO_BOARD_4848S040

/* Audio library debug level / Уровень отладки аудиобиблиотеки */
/* 0=no debug, 1=error, 2=warn, 3=info, 4=debug, 5=verbose */
#define CORE_DEBUG_LEVEL 0

/* ===============================================
   DISPLAY
   =============================================== */
// The panel is a board fact (BoardProfile): DSP_MODEL is retired and rejected.
// Панель — факт платы (BoardProfile): DSP_MODEL выведен и отвергается.

// Display / touch GPIO of the selected board come from its BoardProfile.
// To re-pin any of the 28 lines, use the CUSTOM WIRING section below.
// GPIO дисплея/тача выбранной платы задаёт BoardProfile.
// Переназначение любого из 28 линий — в разделе CUSTOM WIRING ниже.

// Fixed panel orientation applied during panel init, before the RGB stream starts.
// Runtime WebUI flip is not reliable on this panel; touch remains configured separately.
// This is display POLICY, not one of the 24 physical GPIO, so it stays a user option.
#define DISPLAY_BOOT_ORIENTATION_180 false   // former name ST7701_BOOT_ORIENTATION_180 is still accepted

// ============================================================
// CUSTOM WIRING — GPIO overrides
// ============================================================
// 0 = заводская разводка выбранной платы
// 1 = разрешить индивидуальные переопределения GPIO
//
// Для изменения пина:
// 1. Установите YORADIO_CUSTOM_WIRING = 1
// 2. Раскомментируйте нужную строку
// 3. Укажите свой GPIO
//
// Заводские GPIO выбранной платы смотрите в README её профиля:
//   src/src/platform/board/profiles/<профиль>/README.md
// Factory GPIO of the selected board are listed in its profile README (path above).
// I2S_DOUT/BCLK/LRC, WAKE_PIN, MUTE_PIN, IR и SD здесь не дублируются —
// они остаются в своих разделах myoptions.h.
// ============================================================

#define YORADIO_CUSTOM_WIRING 0

// RGB DISPLAY — BLUE
// #define DISP_B0     <GPIO>
// #define DISP_B1     <GPIO>
// #define DISP_B2     <GPIO>
// #define DISP_B3     <GPIO>
// #define DISP_B4     <GPIO>

// RGB DISPLAY — GREEN
// #define DISP_G0     <GPIO>
// #define DISP_G1     <GPIO>
// #define DISP_G2     <GPIO>
// #define DISP_G3     <GPIO>
// #define DISP_G4     <GPIO>
// #define DISP_G5     <GPIO>

// RGB DISPLAY — RED
// #define DISP_R0     <GPIO>
// #define DISP_R1     <GPIO>
// #define DISP_R2     <GPIO>
// #define DISP_R3     <GPIO>
// #define DISP_R4     <GPIO>

// RGB DISPLAY — SYNCHRONIZATION
// #define DISP_HSYNC  <GPIO>
// #define DISP_VSYNC  <GPIO>
// #define DISP_DE     <GPIO>
// #define DISP_PCLK   <GPIO>

// DISPLAY — COMMAND BUS / BACKLIGHT
// #define DISP_CS     <GPIO>
// #define DISP_SCK    <GPIO>
// #define DISP_SDA    <GPIO>
// #define DISP_BL     <GPIO>

// TOUCH (controller pins; 255 = not connected for INT / RST)
// #define TOUCH_SDA   <GPIO>
// #define TOUCH_SCL   <GPIO>
// #define TOUCH_INT   <GPIO or 255>
// #define TOUCH_RST   <GPIO or 255>

/* ===============================================
   I2S DAC (Audio output)
   =============================================== */
// Значение по умолчанию берётся из профиля платы (YORADIO_BD_I2S_*);
// раскомментируйте строку и укажите GPIO, чтобы переопределить.
// Default comes from the board profile (YORADIO_BD_I2S_*);
// uncomment a line and set a GPIO to override it.
// #define I2S_DOUT     <GPIO>   // I2S Data Out
// #define I2S_BCLK     <GPIO>   // I2S Bit Clock
// #define I2S_LRC      <GPIO>   // I2S Left/Right Clock

/* ===============================================
   DISABLED FEATURES
   =============================================== */
#define VS1053_CS     255                 // Disable VS1053 (not used)

/* ===============================================
   PHYSICAL MUTE BUTTON (optional) - INPUT
   Momentary button to GND, internal pull-up (BTN_INTERNALPULLUP).
   255 disables the feature cleanly - no GPIO is claimed for the product build.
   Set to the GPIO actually wired on YOUR board before hardware testing.
   Кнопка MUTE на GND, внутренняя подтяжка. 255 выключает без побочных эффектов.
   Указать реальный GPIO вашей платы перед аппаратной проверкой.
   =============================================== */
#define BTN_MUTE      255                 // optional user input - not wired by default

/* ===============================================
   AMPLIFIER MUTE / ENABLE LINE (optional) - OUTPUT
   3.3 V GPIO output, driven by Player::setOutputPins() (see options.h for the polarity
   contract - MUTE_VAL/MUTE_LOCK). MUTE_VAL is the level written when the amplifier must
   be silent: stopped, connecting, or PLAYING + semantic MUTE.
   255 disables the feature cleanly - no GPIO is claimed, no digitalWrite() is issued.
   Not the same input as BTN_MUTE above - this is an OUTPUT to external amp hardware.
   3.3-В GPIO выход, управляется Player::setOutputPins(). MUTE_VAL - уровень, при котором
   усилитель должен молчать: стоп, подключение, либо PLAYING + семантический MUTE.
   255 выключает без побочных эффектов - GPIO не занимается, digitalWrite() не вызывается.
   Не путать со входом BTN_MUTE выше - это ВЫХОД на внешний усилитель.
   =============================================== */
#define MUTE_PIN      255                 // amplifier-enable output - not wired by default

/* ===============================================
   DEEP-SLEEP WAKE PIN (optional) - INPUT
   Compile-time integrator option. Not a Settings control and not a runtime button.
   255 disables GPIO wake; existing sleep-timer deep sleep is unchanged.
   ESP32-4848S040: the stock BOOT button sits on GPIO0 and shorts it to GND, so the
   board wakes on WAKE_PIN=0 with WAKE_LEVEL=LOW - no extra wiring and no external pull.
   GPIO0 is shared with the RGB panel as factory display R4, so it is only safe to press BOOT
   once the device has fully entered Deep Sleep (display and backlight already off).
   Press BOOT briefly and release; after wake sleep_wakeup_early_init() returns the pin
   from RTC IO to digital GPIO before display init. Do NOT press BOOT while the display
   is running, and do NOT hold BOOT through a hardware Reset - that enters download mode.
   Other boards: pick a free RTC GPIO (ESP32-S3: 0-21) with a stable hardware pull -
   pull-up for WAKE_LEVEL=LOW, pull-down for WAKE_LEVEL=HIGH.
   Опция платы на этапе компиляции. Не пункт Settings и не runtime-кнопка.
   255 выключает GPIO-wake; текущий deep sleep по sleep timer не меняется.
   ESP32-4848S040: штатная кнопка BOOT сидит на GPIO0 и замыкает его на GND, поэтому
   пробуждение работает при WAKE_PIN=0 и WAKE_LEVEL=LOW - без доп. проводов и подтяжки.
   GPIO0 одновременно используется RGB-панелью как заводская линия display R4, поэтому нажимать BOOT
   можно только после полного входа в Deep Sleep (экран и подсветка уже выключены).
   Нажать BOOT коротко и отпустить; после пробуждения sleep_wakeup_early_init()
   возвращает пин из RTC IO в digital GPIO до инициализации дисплея. НЕ нажимать
   BOOT при работающем дисплее и НЕ удерживать его во время аппаратного Reset -
   это включает download mode.
   Другие платы: взять свободный RTC GPIO (ESP32-S3: 0-21) со стабильной аппаратной
   подтяжкой: вверх для WAKE_LEVEL=LOW, вниз для WAKE_LEVEL=HIGH.
   =============================================== */
#define WAKE_PIN      0                   // BOOT button on ESP32-4848S040; 255 disables GPIO wake
#define WAKE_LEVEL    LOW                 // LOW or HIGH; BOOT shorts GPIO0 to GND -> LOW

/* ===============================================
   BRIGHTNESS CONTROL
   =============================================== */
#define BRIGHTNESS_PIN 255                // Don't use standard brightness pin
#define ENABLE_BRIGHTNESS_CONTROL         // Enable brightness control in web interface

/* ===============================================
   GENERAL SETTINGS
   =============================================== */
#define PLAYER_FORCE_MONO false           // Mono mode (disabled)
#define L10N_LANGUAGE RU                  // Interface language (Russian)
// Block 8.1F-B: config.store.vumeter / usespectrum kept for future LVGL widgets (WebUI toggles).
// Block 8.1F-B: config.store.vumeter / usespectrum — будущие LVGL-виджеты (переключатели WebUI).
#define EXT_WEATHER       false           // Extended weather (network.cpp)

/* ===============================================
   SYSTEM & DEBUG
   =============================================== */
#define BATTERY_OFF                       // Disable battery display
#define WDT_TIMEOUT 30                    // Watchdog timeout (seconds)
/* MemWatchdog: автоперезапуск при деградации RAM (TLS). Отключить: закомментировать. */
#define MEM_WATCHDOG_AUTOREBOOT

/* ===============================================
   BUILTIN LED
   =============================================== */
// Значение по умолчанию берётся из профиля платы (YORADIO_BD_USE_BUILTIN_LED);
// раскомментируйте строку, чтобы переопределить. Почему для выбранной платы по умолчанию
// стоит это значение и какой пин затрагивает builtin LED — в README профиля платы.
// Default comes from the board profile (YORADIO_BD_USE_BUILTIN_LED); uncomment to override.
// Why the selected board has this default and which pin the builtin LED touches:
// see the board profile README.
// #define USE_BUILTIN_LED false

/* ===============================================
   SD CARD
   =============================================== */
// 1 = SD разрешена (как в B073). 0 = не монтировать SD и не резервировать пины слота SD.
// 1 = SD permitted (B073 behavior). 0 = do not mount SD or reserve the SD slot pins.
// Линии команд дисплея, общие со слотом SD, остаются за дисплеем. Legacy USE_SD не используется.
// Display command lines shared with the SD slot stay with the display. Legacy USE_SD is not the switch.
#define YORADIO_SD_ENABLE 1

// SD slot pins come from the board profile / Storage Contract, not from this file:
// see the board profile README and src/src/platform/storage/README.md.
// The Owner uses that map only when YORADIO_SD_ENABLE is 1. The legacy macros below stay unused.
// Пины слота SD задаёт профиль платы / Storage Contract, а не этот файл: см. README профиля
// платы и src/src/platform/storage/README.md. Owner использует эту карту только при
// YORADIO_SD_ENABLE 1. Legacy-макросы ниже остаются неиспользуемыми.
//#define USE_SD                              // SD card support disabled
//#define SDC_CS        <GPIO>                // Chip Select
//#define SD_SCK        <GPIO>                // SCK pin
//#define SD_MISO       <GPIO>                // MISO pin
//#define SD_MOSI       <GPIO>                // MOSI pin
//#define SD_HSPI       true                  // Use HSPI to avoid conflicts
//#define SD_DEBUG_ENABLED true               // SD card debug
//#define SDSPISPEED    20000000              // SPI speed (20 MHz)

// Compatibility with SD cards that time out when reading SD Status (SSR).
// 1 = allow mounting after this specific timeout; log a warning.
//     All remaining initialization and filesystem checks still apply.
// 0 = strict mode: this timeout prevents mounting.
// Applies only to builds that include this compatibility mechanism.
// Does not enable writing to the card.
//
// Совместимость с SD-картами, у которых чтение SD Status (SSR)
// завершается таймаутом. Помогает некоторым старым картам.
// 1 = продолжить монтирование после этого таймаута, выдать предупреждение.
//     Остальные проверки карты и файловой системы остаются обязательными.
// 0 = строгий режим: при таком таймауте карта не монтируется.
// Действует только в сборках, включающих этот механизм совместимости.
// Запись на карту эта настройка не разрешает.
#define YORADIO_SD_SSR_TIMEOUT_FALLBACK 1

/* ===============================================
   TOUCHSCREEN
   =============================================== */
// The touch controller is a board fact (BoardProfile): TS_MODEL is retired and rejected.
// Uncomment to run without touch on a board that has one:
// Контроллер тача — факт платы (BoardProfile): TS_MODEL выведен и отвергается.
// Раскомментируйте, чтобы работать без тача на плате, где он есть:
// #define YORADIO_HAS_TOUCH 0

// Touch pins are owned by the BoardProfile. Re-pin them in CUSTOM WIRING below
// with TOUCH_SDA / TOUCH_SCL / TOUCH_INT / TOUCH_RST. Do not define TS_* here.
// Пины тача принадлежат BoardProfile. Переназначение — в CUSTOM WIRING ниже
// именами TOUCH_*. Не определяйте TS_* здесь.

/* ===============================================
   DISPLAY OPTIONS
   =============================================== */
// RGB panel bounce buffers (ESP32-S3 RGB transport):
//   1 = use two INTERNAL RGB565 bounce buffers, each panel_width x 10 pixels.
//       This improves scanout tolerance to short PSRAM bandwidth stalls, but
//       reserves about 19.2 KB of INTERNAL RAM on a 480-pixel-wide panel.
//   0 = disable bounce buffers and let RGB DMA read the framebuffer from PSRAM.
// Значение по умолчанию берётся из профиля платы (YORADIO_BD_RGB_BOUNCE10);
// раскомментируйте строку, чтобы переопределить.
// Default comes from the board profile (YORADIO_BD_RGB_BOUNCE10); uncomment to override.
// #define YORADIO_RGB_BOUNCE10 0

// RGB flash guard (direct RGB without bounce buffers):
//   1 = before SaveManager writes settings to NVS, lower the RGB pixel clock
//       10 -> 6 MHz, write only after the change is confirmed, then return to
//       10 MHz after a short pause. Prevents the horizontal picture shift that
//       flash writes can cause. Prints [RGB-GUARD] / [SAVE] lines on Serial.
//   0 = write NVS at 10 MHz (diagnostic comparison only).
// Bounce buffers (YORADIO_RGB_BOUNCE10 1) bypass the guard.
// Значение по умолчанию берётся из профиля платы (YORADIO_BD_RGB_FLASH_GUARD);
// раскомментируйте строку, чтобы переопределить.
// Default comes from the board profile (YORADIO_BD_RGB_FLASH_GUARD); uncomment to override.
// #define YORADIO_RGB_FLASH_GUARD 1

// DspTask stack size:
//   1 = 12 KB stack for additional runtime headroom.
//   0 = historical 10 KB stack.
// This option does not change the task core, priority, period, or entry point.
#ifndef YORADIO_DSPTASK_12K
#define YORADIO_DSPTASK_12K 1
#endif

// AsyncTCP worker stack size:
//   1 = accepted measured 16 KB stack; 0 = historical 32 KB fallback.
#ifndef YORADIO_ASYNCTCP_STACK_16K
#define YORADIO_ASYNCTCP_STACK_16K 1
#endif

// Block 8-E5C: carousel PageChain slide (MOVE_LEFT/RIGHT). Boot fade unchanged.
// Block 8-E5C: slide-анимация карусели при свайпе. 0 = мгновенно (partial 4848); 1 = slide 300 ms.
// Future Settings / ESP32-P4 may enable 1 at runtime; not stored in NVS yet.
// Будущие Settings / быстрые платы — runtime; в NVS пока не сохраняется.
// Не используется на 4848S040, но остаётся для совместимости.
#define YORADIO_LVGL_PAGE_TRANSITION_ANIM_DEFAULT 0

// 1: lightweight paged Station list; 0/undefined: legacy continuous scroll
#define STATION_LIST_SIMPLE_PAGED 1

// Day of week uppercase (true = uppercase, false = lowercase)
//#define DOW_UPPERCASE true                     // Uncomment and set to true/false if needed


/* ===============================================
   DEBUG
   =============================================== */
//#define DEBUG_DISPLAY                          // Display debug

/* AI Layer debug logs / Логи отладки AI Layer */
// 0 = release (only important logs), 1 = debug (all logs)
// 0 = релиз (только важные логи), 1 = отладка (все логи)
#define AI_LAYER_DEBUG 0
#define YORADIO_PPM_PCM_TELEMETRY_DIAG 0
/* ===============================================
   DFE MODULE PAGE (experiment) / СТРАНИЦА МОДУЛЯ DFE (проба)
   =============================================== */
// 1 = page /dfe and byte pipe /dfews, without a wire yet. See src/src/dfe_bridge/README.md.
// 1 = страница /dfe и труба /dfews, пока без провода. См. src/src/dfe_bridge/README.md.
#ifndef DFE_BRIDGE_ENABLE
#define DFE_BRIDGE_ENABLE 0
#endif
#define DFE_BRIDGE_USER     "dfe"
#define DFE_BRIDGE_PASSWORD ""        // empty: no login / пусто: без входа

#endif
