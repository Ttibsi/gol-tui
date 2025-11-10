#ifndef GAME_H
#define GAME_H

#include <string>
#include <unordered_map>

#include <rawterm/cursor.h>

using board_t = std::unordered_map<rawterm::Pos, bool>;

board_t generate_blank_board();
board_t generate_initial_cells(const std::string &);
int count_live_neighbors(const board_t &, const rawterm::Pos &);
void compute_next(const board_t &, board_t &);
board_t redraw_board(const board_t &, const board_t &);
void game_loop(const std::string &);

#endif // GAME_H
