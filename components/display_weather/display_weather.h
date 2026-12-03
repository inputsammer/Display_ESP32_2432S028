#pragma once

#include "esphome/core/component.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#include <string>

namespace esphome::display_weather {

class DisplayWeather : public Component {
 public:
  void setup() override;
  void loop() override;
  void dump_config() override;
  void request();
  bool has_data() const { return has_data_; }
  float temperature() const { return temperature_; }
  const char *description() const { return description_.c_str(); }
  const char *status() const { return status_.c_str(); }
  bool consume_changed() {
    bool changed = changed_;
    changed_ = false;
    return changed;
  }

 private:
  struct Result {
    int error{0};
    int http_status{0};
    int length{0};
    char body[2049]{};
  };
  static void worker_(void *argument);
  void fail_(const char *message);
  QueueHandle_t results_{nullptr};
  bool busy_{false};
  bool has_data_{false};
  bool changed_{true};
  float temperature_{0};
  std::string description_{"Noch keine Wetterdaten"};
  std::string status_{"Warte auf WLAN / Zeit"};
};

}  // namespace esphome::display_weather
