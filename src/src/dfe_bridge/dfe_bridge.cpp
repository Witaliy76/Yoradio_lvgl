#include "../../myoptions.h"
#if DFE_BRIDGE_ENABLE
#include "dfe_bridge.h"
#include <Arduino.h>
#include <esp_heap_caps.h>

// The name depends on how the project embeds the file. See README.md.
// Имя зависит от способа вшивания. См. README.md.
#ifndef DFE_PAGE_SYMBOL
#define DFE_PAGE_SYMBOL "_binary_dfe_page_html_gz"
#endif
extern const uint8_t page_start[] asm(DFE_PAGE_SYMBOL "_start");
extern const uint8_t page_end[] asm(DFE_PAGE_SYMBOL "_end");

namespace dfe_bridge {
namespace {

constexpr size_t TO_MODULE_BYTES = 4 * 1024;
constexpr size_t TO_PAGE_BYTES = 16 * 1024;
constexpr uint16_t BUSY_CODE = 4001, FAILED_CODE = 4002;
constexpr uint32_t REPORT_MS = 60000;

AsyncWebSocket socket("/dfews");
Pipe pipe;
DfeLink* link = nullptr;
uint8_t* batch = nullptr;

void on_socket(AsyncWebSocket*, AsyncWebSocketClient* client, AwsEventType type, void*, uint8_t* data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    client->keepAlivePeriod(5);
    if (!pipe.claim(client->id(), millis())) client->close(BUSY_CODE, "another page is open");
  } else if (type == WS_EVT_DATA) {
    pipe.from_page(client->id(), data, len, millis());
  } else if (type == WS_EVT_DISCONNECT) {
    pipe.release(client->id());
  }
}

void bridge_task(void*) {
  while (!link->begin()) vTaskDelay(pdMS_TO_TICKS(1000));
  for (;;) {
    if (!pipe.step(*link, 10)) vTaskDelay(pdMS_TO_TICKS(10));
  }
}

bool same_origin(AsyncWebServerRequest* request) {
  return request->hasHeader("Origin") && origin_allowed(request->getHeader("Origin")->value().c_str(), request->host().c_str());
}

void send_page(AsyncWebServerRequest* request) {
  AsyncWebServerResponse* response = request->beginResponse_P(200, "text/html", page_start, page_end - page_start);
  response->addHeader("Content-Encoding", "gzip");
  response->addHeader("Cache-Control", "no-cache");
  request->send(response);
}

void report() {
  static uint32_t last = 0;
  if (millis() - last < REPORT_MS) return;
  last = millis();
  const Counters c = pipe.counters();
  Serial.printf("##[DFE]#\tin %u out %u overflow %u sessions %u refused %u heap_min %u\n", (unsigned)c.from_page,
                (unsigned)c.to_page, (unsigned)c.overflows, (unsigned)c.sessions, (unsigned)c.refused,
                (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL));
}

}  // namespace

bool begin(AsyncWebServer& server, const Config& config) {
  if (!link) {
    auto* memory = static_cast<uint8_t*>(heap_caps_malloc(TO_MODULE_BYTES + TO_PAGE_BYTES + Pipe::BATCH_BYTES, MALLOC_CAP_SPIRAM));
    if (!memory) return false;
    pipe.attach(memory, TO_MODULE_BYTES, memory + TO_MODULE_BYTES, TO_PAGE_BYTES);
    batch = memory + TO_MODULE_BYTES + TO_PAGE_BYTES;
    link = &config.link;
    if (xTaskCreatePinnedToCore(bridge_task, "dfe_bridge", 4096, nullptr, 1, nullptr, 0) != pdPASS) {
      heap_caps_free(memory);
      link = nullptr;
      return false;
    }
    socket.onEvent(on_socket);
    socket.setFilter(same_origin);
  }
  // /dfe also catches /dfe/..., so the socket has its own name. / /dfe ловит и /dfe/...
  AsyncWebHandler& page = server.on("/dfe", HTTP_GET, send_page);
  if (config.password[0]) {
    socket.setAuthentication(config.user, config.password);
    page.setAuthentication(config.user, config.password);
  }
  server.addHandler(&socket);
  return true;
}

void loop() {
  if (!link) return;
  const uint32_t now = millis();
  if (const uint32_t failed = pipe.take_failed(now)) socket.close(failed, FAILED_CODE, "stream lost");
  report();
  // The library would keep unsent messages in internal memory, so wait for room in TCP:
  // until then bytes stay in our PSRAM ring. / Ждём места в TCP: до этого байты лежат в PSRAM.
  AsyncWebSocketClient* page = socket.client(pipe.client());
  if (!page || !page->client() || page->queueIsFull() || page->client()->space() < Pipe::BATCH_BYTES + 8) return;
  const size_t len = pipe.take_for_page(batch, Pipe::BATCH_BYTES, now);
  if (len) page->binary(batch, len);
}

void suspend_for(AsyncWebServerRequest* update) {
  pipe.suspend(true);
  update->onDisconnect([] { pipe.suspend(false); });
}

}  // namespace dfe_bridge
#endif
