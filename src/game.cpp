#include "game.h"

#include <array>
#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <thread>

#include <nlohmann/json.h>
#include <rawterm/color.h>
#include <rawterm/core.h>
#include <rawterm/screen.h>
#include <rawterm/text.h>

using json = nlohmann::json;

static const std::string alive_str = rawterm::set_background(" ", rawterm::Color(0xFF, 0xDD, 0x33));
static const std::string dead_str = rawterm::set_background(" ", rawterm::Color(0x18, 0x18, 0x18));

static const std::array<rawterm::Pos, 8> relative_cords = {
    rawterm::Pos(-1, -1), rawterm::Pos(-1, 0),  rawterm::Pos(-1, 1), rawterm::Pos(0, -1),
    rawterm::Pos(0, +1),  rawterm::Pos(+1, -1), rawterm::Pos(+1, 0), rawterm::Pos(+1, +1),
};

// TODO: handle off the screen

board_t generate_blank_board() {
    board_t ret;

    auto term_sz = rawterm::get_term_size();
    ret.reserve(term_sz.vertical * term_sz.horizontal);

    auto term_size = rawterm::get_term_size();
    for (int i = 1; i < term_size.vertical; i++) {
        for (int j = 1; j < term_size.horizontal; j++) {
            ret.emplace(rawterm::Pos(i, j), false);
        }
    }

    return ret;
}

board_t generate_initial_cells(const std::string& file_name) {
    board_t ret = generate_blank_board();

    std::ifstream f(file_name);
    json data = json::parse(f);

    for (auto&& d : data) {
        ret[rawterm::Pos(d["y"], d["x"])] = true;
    }

    return ret;
}

int count_live_neighbors(const board_t& board, const rawterm::Pos& pos) {
    int cnt = 0;
    for (const auto& off : relative_cords) {
        rawterm::Pos nb(pos.vertical + off.vertical, pos.horizontal + off.horizontal);

        auto it = board.find(nb);
        if (it != board.end() && it->second) {
            ++cnt;
            if (cnt > 3) {
                break;
            }
        }
    }
    return cnt;
}

void compute_next(const board_t& current, board_t& next) {
    // Clear the next board first
    next.clear();

    // Collect all unique positions to check
    std::unordered_set<rawterm::Pos> positions_to_check;
    for (const auto& [pos, _] : current) {
        positions_to_check.insert(pos);
        // Also add neighbor positions
        for (const auto& off : relative_cords) {
            positions_to_check.insert(
                rawterm::Pos(pos.vertical + off.vertical, pos.horizontal + off.horizontal));
        }
    }

    // Check each position
    for (const auto& pos : positions_to_check) {
        auto it = current.find(pos);
        bool alive = (it != current.end() && it->second);

        int live = count_live_neighbors(current, pos);
        bool will_live = alive ? (live == 2 || live == 3) : (live == 3);

        if (will_live) {
            next[pos] = true;
        }
    }
}

board_t redraw_board(const board_t& prev_cells, const board_t& next_cells) {
    // Collect all unique positions from both current and next boards
    std::unordered_set<rawterm::Pos> all_positions;
    for (const auto& [pos, _] : prev_cells) {
        all_positions.insert(pos);
    }
    for (const auto& [pos, _] : next_cells) {
        all_positions.insert(pos);
    }

    std::ostringstream out;

    for (const auto& pos : all_positions) {
        bool prev_alive = false;
        bool next_alive = false;

        auto prev_it = prev_cells.find(pos);
        if (prev_it != prev_cells.end()) {
            prev_alive = prev_it->second;
        }

        auto next_it = next_cells.find(pos);
        if (next_it != next_cells.end()) {
            next_alive = next_it->second;
        }

        // Always redraw if state changed
        if (prev_alive != next_alive) {
            out << "\x1B[" << std::to_string(pos.vertical) << ';' << std::to_string(pos.horizontal)
                << 'H';
            out << (next_alive ? alive_str : dead_str);
        }
    }

    std::cout << out.str() << std::flush;
    return next_cells;
}

void game_loop(const std::string& filename) {
    using namespace std::chrono_literals;
    board_t current = generate_initial_cells(filename);
    board_t next = generate_blank_board();

    while (true) {
        next.clear();
        compute_next(current, next);
        current = redraw_board(current, next);

        auto k = rawterm::process_keypress();

        // TODO: u/d arrows to increase/decrease sleep time (runtime speed)
        if (k.has_value()) {
            if (k.value() == rawterm::Key('q')) {
                break;
            } else if (k.value() == rawterm::Key(' ', rawterm::Mod::Space)) {
                rawterm::wait_for_input();
            }
        }

        std::this_thread::sleep_for(50ms);
    }
}
