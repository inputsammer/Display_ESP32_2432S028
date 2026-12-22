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
    const int menu_x[] = {58, 160, 262};
    const int menu_y[] = {66, 131, 196};
    assert(touch(108, 66) == Action::NONE);
    assert(ui.page == 0);
    const int first[] = {4, 1, 2, 5, 3, 8, 11, 12, 7};
    for (int i = 0; i < 9; ++i) {
      assert(touch(menu_x[i % 3], menu_y[i / 3]) == Action::NONE);
      assert(ui.page == first[i]);
      assert(touch(270, 18) == Action::NONE);
      assert(ui.page == 0);
    }
    touch(160, 66);
    assert(touch(160, 209) == Action::STOPWATCH);
    assert(touch(160, 150) == Action::NONE);
    touch(270, 18);
    touch(262, 66);
    assert(touch(80, 150) == Action::TIMER_MINUS);
    assert(touch(230, 150) == Action::TIMER_PLUS);
    assert(touch(80, 209) == Action::TIMER_START);
    assert(touch(230, 209) == Action::TIMER_CANCEL);
    assert(touch(160, 209) == Action::NONE);
    touch(270, 18);
    touch(262, 196);
    assert(ui.page == 7);
    assert(touch(40, 60) == Action::BRIGHTNESS_MINUS);
    assert(touch(270, 60) == Action::BRIGHTNESS_PLUS);
    assert(touch(160, 60) == Action::NONE);
    assert(touch(160, 97) == Action::AUTO_BRIGHTNESS);
    assert(touch(160, 135) == Action::DIM_CYCLE);
    assert(touch(80, 173) == Action::CALIBRATE);
    assert(touch(240, 173) == Action::FLIP);
    assert(touch(160, 211) == Action::NONE);
    assert(ui.page == 10);
    assert(touch(160, 60) == Action::SLEEP_AFTER_CYCLE);
    assert(touch(160, 97) == Action::WAKE_CYCLE);
    assert(touch(160, 135) == Action::SLEEP_BLOCK);
    assert(touch(160, 173) == Action::NONE);
    assert(ui.page == 8);
    touch(270, 18);
    assert(touch(270, 18) == Action::NONE && ui.menu_page == 1);
    touch(58, 66);
    assert(ui.page == 9);
    touch(270, 18);
    touch(160, 66);
    assert(ui.page == 6);
    touch(270, 18);
    assert(touch(262, 66) == Action::NONE && ui.page == 0);
    touch(270, 18);
    touch(58, 196);
    assert(ui.page == 11);
    touch(270, 18);
    touch(160, 196);
    assert(ui.page == 12);
    assert(touch(180, 58) == Action::COVER_UP && ui.arg == 0);
    assert(touch(270, 94) == Action::COVER_DOWN && ui.arg == 1);
    assert(touch(180, 130) == Action::COVER_UP && ui.arg == 2);
    assert(touch(80, 166) == Action::COVER_UP && ui.arg == 3);
    assert(touch(250, 166) == Action::COVER_DOWN && ui.arg == 3);
    assert(touch(60, 94) == Action::NONE);
    touch(270, 18);
    assert(ui.menu_page == 0);
    ui.flipped = true;
    touch(319 - 160, 239 - 66);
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
    ui.touch(1700, 1190, 3000, done, matrix);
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
  std::cout << "PASS: calibration, rejection, nine menu targets, actions, rotation, sleep, debounce\n";
}

