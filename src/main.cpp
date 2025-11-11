#include <cmath>
#include <iostream>
#include <vector>

#include <rawterm/color.h>
#include <rawterm/core.h>
#include <rawterm/cursor.h>

#include "game.h"

int main(int argc, char* argv[]) {
    rawterm::enable_raw_mode();
    rawterm::enter_alt_screen();
    rawterm::enable_signals();

    rawterm::Cursor c = rawterm::Cursor();
    rawterm::Cursor::cursor_hide();
    c.reset();

    rawterm::set_terminal_background(rawterm::Color(0x18, 0x18, 0x18));

    std::string filename = "config.json";

    if (argc > 1) {
        filename = std::string(argv[1]);
    }

    game_loop(filename);

    rawterm::exit_alt_screen();
    rawterm::Cursor::cursor_show();
    return 0;
}
