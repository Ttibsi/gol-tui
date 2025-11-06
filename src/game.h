#ifndef GAME_H
#define GAME_H

#include <string>
#include <unordered_map>

#include <rawterm/cursor.h>

using board_t = std::unordered_map<rawterm::Pos, bool>;

board_t generate_blank_board();
board_t generate_initial_cells(const std::string &);
void compute_next(const board_t &, board_t &);
board_t redraw_board(const board_t &, const board_t &);

#endif // GAME_H
