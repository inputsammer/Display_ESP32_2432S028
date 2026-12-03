#include "display_weather.h"

#include "esphome/components/json/json_util.h"
#include "esphome/components/wifi/wifi_component.h"
#include "esphome/core/log.h"
#include "esp_crt_bundle.h"
#include "esp_http_client.h"

#include <cmath>
#include <cstring>

namespace esphome::display_weather {

static const char *const TAG = "display_weather";
static const char *const URL =
    "https://api.open-meteo.com/v1/forecast?latitude=48.5372&longitude=12.1518"
    "&current=temperature_2m,weather_code&timezone=Europe%2FBerlin";

void DisplayWeather::setup() {
  results_ = xQueueCreate(1, sizeof(Result));
  if (results_ == nullptr) {
    fail_("Kein Speicher fuer Wetter");
    mark_failed();
  }
}

void DisplayWeather::dump_config() {
  ESP_LOGCONFIG(TAG, "Open-Meteo Landshut; HTTPS geprueft; Abruf im Hintergrund");
}

void DisplayWeather::fail_(const char *message) {
  status_ = message;
  if (has_data_) status_ += " (alter Wert)";
  changed_ = true;
  ESP_LOGW(TAG, "%s", status_.c_str());
}

void DisplayWeather::request() {
  if (busy_) return;
  if (results_ == nullptr) { fail_("Wetter nicht bereit"); return; }
  if (!wifi::global_wifi_component->is_connected()) { fail_("Kein WLAN"); return; }
  busy_ = true;
  status_ = "Aktualisiere...";
  changed_ = true;
  // Only this worker uses the HTTP client; the UI and ESPHome entities stay on the main task.
  if (xTaskCreate(worker_, "display_weather", 8192, this, 1, nullptr) != pdPASS) {
    busy_ = false;
    fail_("Kein Speicher fuer Abruf");
  }
}

void DisplayWeather::worker_(void *argument) {
  auto *self = static_cast<DisplayWeather *>(argument);
  Result result;
  esp_http_client_config_t config{};
  config.url = URL;
  config.timeout_ms = 8000;
  config.crt_bundle_attach = esp_crt_bundle_attach;
  config.user_data = &result;
  config.event_handler = [](esp_http_client_event_t *event) -> esp_err_t {
    if (event->event_id == HTTP_EVENT_ON_DATA) {
      auto *out = static_cast<Result *>(event->user_data);
      if (event->data_len > 2048 - out->length) {
        out->error = ESP_ERR_INVALID_SIZE;
        return ESP_FAIL;
      }
      std::memcpy(out->body + out->length, event->data, event->data_len);
      out->length += event->data_len;
    }
    return ESP_OK;
  };
  auto client = esp_http_client_init(&config);
  if (client == nullptr) {
    result.error = ESP_ERR_NO_MEM;
  } else {
    const esp_err_t error = esp_http_client_perform(client);
    if (result.error == 0) result.error = error;
    result.http_status = esp_http_client_get_status_code(client);
    esp_http_client_cleanup(client);
  }
  // One request is in flight, so the one-slot queue cannot be occupied here.
  xQueueSend(self->results_, &result, portMAX_DELAY);
  vTaskDelete(nullptr);
}

void DisplayWeather::loop() {
  if (!busy_ || results_ == nullptr) return;
  Result result;
  if (xQueueReceive(results_, &result, 0) != pdTRUE) return;
  busy_ = false;
  if (result.error != 0 || result.http_status != 200 || result.length == 0) {
    ESP_LOGW(TAG, "Abruf fehlgeschlagen: error=%d HTTP=%d bytes=%d",
             result.error, result.http_status, result.length);
    fail_("Wetterabruf fehlgeschlagen");
    return;
  }
  bool parsed = json::parse_json(std::string(result.body, result.length), [this](JsonObject root) {
    JsonObject current = root["current"];
    if (current.isNull() || !current["temperature_2m"].is<float>() ||
        !current["weather_code"].is<int>()) return false;
    const float temperature = current["temperature_2m"].as<float>();
    const int code = current["weather_code"].as<int>();
    if (!std::isfinite(temperature)) return false;
    const char *description = nullptr;
    if (code == 0) description = "Klar";
    else if (code == 1 || code == 2) description = "Heiter";
    else if (code == 3) description = "Bewoelkt";
    else if (code == 45 || code == 48) description = "Nebel";
    else if (code >= 51 && code <= 57) description = "Niesel";
    else if (code >= 61 && code <= 67) description = "Regen";
    else if (code >= 71 && code <= 77) description = "Schnee";
    else if (code >= 80 && code <= 82) description = "Schauer";
    else if (code == 85 || code == 86) description = "Schneeschauer";
    else if (code == 95 || code == 96 || code == 99) description = "Gewitter";
    if (description == nullptr) return false;
    temperature_ = temperature;
    description_ = description;
    return true;
  });
  if (!parsed) { fail_("Ungueltige Wetterdaten"); return; }
  has_data_ = true;
  status_ = "Aktuell / Open-Meteo";
  changed_ = true;
  ESP_LOGI(TAG, "Landshut: %.1f C, %s", temperature_, description_.c_str());
}

}  // namespace esphome::display_weather
