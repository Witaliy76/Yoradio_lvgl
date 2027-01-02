#include "../../myoptions.h"
#if DFE_BRIDGE_ENABLE
#include "dfe_bridge.h"
#include <Arduino.h>

namespace dfe_bridge {
namespace {
struct StubLink : DfeLink {
  bool begin() override { return true; }
  size_t read(uint8_t*, size_t, uint32_t wait_ms) override {
    vTaskDelay(pdMS_TO_TICKS(wait_ms));
    return 0;
  }
  size_t write(const uint8_t*, size_t len, uint32_t) override { return len; }
  void reset() override {}
};
}  // namespace

DfeLink& stub_link() {
  static StubLink link;
  return link;
}
}  // namespace dfe_bridge
#endif
