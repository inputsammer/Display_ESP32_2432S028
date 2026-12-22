#pragma once

#include <array>
#include <cmath>
#include <cstdint>

namespace display_ui {

enum class Action { NONE, STOPWATCH, TIMER_START, TIMER_CANCEL, TIMER_MINUS,
                    TIMER_PLUS, WEATHER, TEMPERATURE, FLIP, CALIBRATE, SLEEP,
                    BRIGHTNESS_MINUS, BRIGHTNESS_PLUS, AUTO_BRIGHTNESS, DIM_CYCLE,
                    SLEEP_AFTER_CYCLE, WAKE_CYCLE, SLEEP_BLOCK, COVER_UP, COVER_DOWN };

struct UI {
  int page{0};
  int menu_page{0};
  // Seitennummer je Menue-Kachel (0 = leer)
  static int menu_entry(int mp, int i) {
    static const int map[2][9] = {{4, 1, 2, 5, 3, 8, 11, 12, 7},
                                  {9, 6, 0, 0, 0, 0, 0, 0, 0}};
    return (mp < 0 || mp > 1 || i < 0 || i > 8) ? 0 : map[mp][i];
  }
  int arg{0};
  int calibration_step{-1};
  bool dirty{true};
  bool flipped{false};
  bool sleeping{false};
  const char *calibration_message{"Kreuz antippen, dann loslassen"};
  std::array<float, 3> raw_x{};
  std::array<float, 3> raw_y{};
  std::array<float, 6> candidate{};
  uint32_t last_touch{0};

  void calibrate() {
    calibration_step = 0;
    calibration_message = "Kreuz antippen, dann loslassen";
    dirty = true;
  }

  static bool valid(const std::array<float, 6> &c) {
    for (float v : c)
      if (!std::isfinite(v)) return false;
    return std::fabs(c[0] * c[4] - c[1] * c[3]) > 0.0001f;
  }

  bool calibration_touch(int x, int y, std::array<float, 6> &saved) {
    if (calibration_step < 3) {
      raw_x[calibration_step] = x;
      raw_y[calibration_step] = y;
      ++calibration_step;
      if (calibration_step == 3) {
        // Three non-collinear points handle swapped axes, mirroring and skew.
        float dx1 = raw_x[1] - raw_x[0], dy1 = raw_y[1] - raw_y[0];
        float dx2 = raw_x[2] - raw_x[0], dy2 = raw_y[2] - raw_y[0];
        float det = dx1 * dy2 - dx2 * dy1;
        if (std::fabs(det) < 100000.f) {
          calibration_step = 0;
          calibration_message = "Punkte ungueltig. Bitte erneut.";
          return false;
        }
        candidate = {272.f * dy2 / det, -272.f * dx2 / det, 0.f,
                     -192.f * dy1 / det, 192.f * dx1 / det, 0.f};
        candidate[2] = 24.f - candidate[0] * raw_x[0] - candidate[1] * raw_y[0];
        candidate[5] = 24.f - candidate[3] * raw_x[0] - candidate[4] * raw_y[0];
        calibration_message = "Pruefung: letztes Kreuz antippen";
      }
      return false;
    }
    float px = candidate[0] * x + candidate[1] * y + candidate[2];
    float py = candidate[3] * x + candidate[4] * y + candidate[5];
    if (!valid(candidate) || std::hypot(px - 296.f, py - 216.f) > 18.f) {
      calibration_step = 0;
      calibration_message = "Abweichung zu gross. Bitte erneut.";
      return false;
    }
    saved = candidate;
    calibration_step = -1;
    page = 0;
    return true;
  }

  Action touch(int raw_x_value, int raw_y_value, uint32_t now,
               bool &calibrated, std::array<float, 6> &saved) {
    if (sleeping || now - last_touch < 180) return Action::NONE;
    last_touch = now;
    dirty = true;
    if (calibration_step >= 0) {
      if (calibration_touch(raw_x_value, raw_y_value, saved)) calibrated = true;
      return Action::NONE;
    }
    if (!calibrated || !valid(saved)) {
      calibrated = false;
      calibrate();
      return Action::NONE;
    }
    int x = std::lround(saved[0] * raw_x_value + saved[1] * raw_y_value + saved[2]);
    int y = std::lround(saved[3] * raw_x_value + saved[4] * raw_y_value + saved[5]);
    if (flipped) { x = 319 - x; y = 239 - y; }
    if (x < 0 || x >= 320 || y < 0 || y >= 240) return Action::NONE;
    if (page != 0 && x >= 232 && y < 36) { page = 0; return Action::NONE; }
    if (page == 0) {
      if (x >= 232 && y < 36) { menu_page = 1 - menu_page; return Action::NONE; }
      int row = y >= 37 && y < 95 ? 0 : y >= 102 && y < 160 ? 1 :
                y >= 167 && y < 225 ? 2 : -1;
      int col = x >= 10 && x < 106 ? 0 : x >= 112 && x < 208 ? 1 :
                x >= 214 && x < 310 ? 2 : -1;
      if (row < 0 || col < 0) return Action::NONE;
      const int index = row * 3 + col;
      const int target = menu_entry(menu_page, index);
      if (target > 0) page = target;
      return Action::NONE;
    }
    if (page == 12) {
      if (x < 10 || x >= 310) return Action::NONE;
      const int row = (y - 42) / 36;
      if (y < 42 || row > 3 || (y - 42) % 36 >= 32) return Action::NONE;
      arg = row;
      if (row < 3) {
        if (x >= 140 && x < 225) return Action::COVER_UP;
        if (x >= 230) return Action::COVER_DOWN;
        return Action::NONE;
      }
      return x < 155 ? Action::COVER_UP : x >= 165 ? Action::COVER_DOWN : Action::NONE;
    }
    if (page == 2 && y >= 130 && y < 174) {
      if (x >= 10 && x < 150) return Action::TIMER_MINUS;
      if (x >= 170 && x < 310) return Action::TIMER_PLUS;
    }
    if (page == 7) {
      if (x < 10 || x >= 310) return Action::NONE;
      if (y >= 42 && y < 76) {
        if (x < 90) return Action::BRIGHTNESS_MINUS;
        if (x >= 230) return Action::BRIGHTNESS_PLUS;
        return Action::NONE;
      }
      if (y >= 80 && y < 114) return Action::AUTO_BRIGHTNESS;
      if (y >= 118 && y < 152) return Action::DIM_CYCLE;
      if (y >= 156 && y < 190) return x < 160 ? Action::CALIBRATE : Action::FLIP;
      if (y >= 194 && y < 228) { page = 10; return Action::NONE; }
      return Action::NONE;
    }
    if (page == 10) {
      if (x < 10 || x >= 310) return Action::NONE;
      if (y >= 42 && y < 76) return Action::SLEEP_AFTER_CYCLE;
      if (y >= 80 && y < 114) return Action::WAKE_CYCLE;
      if (y >= 118 && y < 152) return Action::SLEEP_BLOCK;
      if (y >= 156 && y < 190) { page = 8; return Action::NONE; }
      return Action::NONE;
    }
    if (y < 188 || y >= 230) return Action::NONE;
    switch (page) {
      case 1: return x >= 10 && x < 310 ? Action::STOPWATCH : Action::NONE;
      case 2:
        if (x >= 10 && x < 150) return Action::TIMER_START;
        if (x >= 170 && x < 310) return Action::TIMER_CANCEL;
        break;
      case 3: return x >= 10 && x < 310 ? Action::TEMPERATURE : Action::NONE;
      case 5: return x >= 10 && x < 310 ? Action::WEATHER : Action::NONE;
      case 8: return x >= 10 && x < 310 ? Action::SLEEP : Action::NONE;
    }
    return Action::NONE;
  }
};

}  // namespace display_ui
