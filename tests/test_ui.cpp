#include "../components/display_ui/display_ui.h"

#include <cassert>
#include <iostream>

using display_ui::Action;
using display_ui::UI;

static std::array<float, 6> calibrate(UI &ui, bool &done, bool swapped) {
  std::array<float, 6> matrix{};
  ui.calibrate();
  // Synthetic raw coordinates, not measurements of the physical panel.
  const int x[] = {24, 296, 24, 296}, y[] = {24, 24, 216, 216};
  for (int i = 0; i < 4; ++i) {
    int rx = swapped ? 3900 - 15 * y[i] : 100 + 10 * x[i];
    int ry = swapped ? 200 + 10 * x[i] : 200 + 15 * y[i];
    assert(ui.touch(rx, ry, 1000 + i * 250, done, matrix) == Action::NONE);
    assert(done == (i == 3));
  }
  assert(ui.calibration_step == -1 && ui.page == 0);
  assert(UI::valid(matrix));
  return matrix;
}

int main() {
  for (bool swapped : {false, true}) {
    UI ui;
    bool done = false;
    auto matrix = calibrate(ui, done, swapped);
    uint32_t now = 3000;
    auto touch = [&](int x, int y) {
      now += 250;
      return ui.touch(swapped ? 3900 - 15 * y : 100 + 10 * x,
                      swapped ? 200 + 10 * x : 200 + 15 * y, now, done, matrix);
    };
    for (int page = 1; page <= 8; ++page) {
      assert(touch(page % 2 == 1 ? 80 : 230, 58 + (page - 1) / 2 * 46) == Action::NONE);
      assert(ui.page == page);
      assert(touch(270, 18) == Action::NONE);
      assert(ui.page == 0);
    }
    touch(80, 58);
    assert(touch(160, 209) == Action::STOPWATCH);
    assert(touch(160, 150) == Action::NONE);
    touch(270, 18);
    touch(230, 58);
    assert(touch(80, 150) == Action::TIMER_MINUS);
    assert(touch(230, 150) == Action::TIMER_PLUS);
    assert(touch(80, 209) == Action::TIMER_START);
    assert(touch(230, 209) == Action::TIMER_CANCEL);
    assert(touch(160, 209) == Action::NONE);
    touch(270, 18);
    ui.flipped = true;
    touch(319 - 80, 239 - 58);
    assert(ui.page == 1);
    assert(touch(319 - 160, 239 - 209) == Action::STOPWATCH);
    ui.sleeping = true;
    assert(touch(319 - 160, 239 - 209) == Action::NONE);
  }
  {
    UI ui;
    bool done = false;
    std::array<float, 6> matrix{};
    ui.calibrate();
    for (int i = 0; i < 3; ++i) ui.touch(1000, 1000, 1000 + i * 250, done, matrix);
    assert(!done && ui.calibration_step == 0);
    ui.touch(340, 560, 2000, done, matrix);
    ui.touch(3060, 560, 2250, done, matrix);
    ui.touch(340, 3440, 2500, done, matrix);
    ui.touch(1600, 1600, 2750, done, matrix);
    assert(!done && ui.calibration_step == 0);
  }
  {
    UI ui;
    bool done = false;
    auto matrix = calibrate(ui, done, false);
    ui.touch(900, 1070, 3000, done, matrix);
    assert(ui.page == 1);
    assert(ui.touch(1700, 3335, 3050, done, matrix) == Action::NONE);
    assert(ui.touch(1700, 3335, 3250, done, matrix) == Action::STOPWATCH);
  }
  for (int error : {18, 19}) {
    UI ui;
    bool done = false;
    std::array<float, 6> matrix{};
    ui.calibrate();
    ui.touch(340, 560, 1000, done, matrix);
    ui.touch(3060, 560, 1250, done, matrix);
    ui.touch(340, 3440, 1500, done, matrix);
    ui.touch(3060 + error * 10, 3440, 1750, done, matrix);
    assert(done == (error == 18));
  }
  std::cout << "PASS: calibration, rejection, eight menu targets, actions, rotation, sleep, debounce\n";
}
