#include <chrono>
#include <cmath>
#include <iostream>
#include <thread>
#include <vector>

#include <rawterm/color.h>
#include <rawterm/core.h>
#include <rawterm/cursor.h>

#include "game.h"

int main() {
  using namespace std::chrono_literals;

  rawterm::enable_raw_mode();
  rawterm::enter_alt_screen();
  rawterm::enable_signals();

  rawterm::Cursor c = rawterm::Cursor();
  rawterm::Cursor::cursor_hide();
  c.reset();

  rawterm::set_terminal_background(rawterm::Colors::gray);

  board_t current = generate_initial_cells();
  board_t next = generate_blank_board();

  while (true) {
    next.clear();
    compute_next(current, next);
    current = redraw_board(current, next);

    auto k = rawterm::process_keypress();

    if (k.has_value()) {
      if (k.value() == rawterm::Key('q')) {
        break;
      } else if (k.value() == rawterm::Key(' ', rawterm::Mod::Space)) {
        rawterm::wait_for_input();
      }
    }

    std::this_thread::sleep_for(50ms);
  }

  rawterm::exit_alt_screen();
  rawterm::Cursor::cursor_show();
  return 0;
}
