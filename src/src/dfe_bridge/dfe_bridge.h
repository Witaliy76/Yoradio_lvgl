// DFE page (/dfe) and byte pipe (/dfews) for the radio web server. See README.md.
// Страница DFE (/dfe) и труба байтов (/dfews) для веб-сервера радио. См. README.md.
#pragma once
#include "../AsyncWebServer/ESPAsyncWebServer.h"
#include "dfe_pipe.h"

namespace dfe_bridge {

struct Config {
  DfeLink& link;
  const char* user;      // empty password: no login / пустой пароль: без входа
  const char* password;
};

DfeLink& stub_link();  // no wire: the module never answers / без провода: модуль молчит

bool begin(AsyncWebServer& server, const Config& config);
void loop();
// Call once when a firmware upload starts. The bridge opens again when this request ends, even if cut.
// Вызвать один раз в начале загрузки прошивки. Мост откроется, когда запрос закончится, даже обрывом.
void suspend_for(AsyncWebServerRequest* update);

}  // namespace dfe_bridge
