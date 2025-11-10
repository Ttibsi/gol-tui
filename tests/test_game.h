#include <array>
#include <format>

#include "../src/game.h"
#include "enumerate.h"

#include <rawterm/core.h>

int test_generate_blank_board(Willow::Test *test) {
  board_t board = generate_blank_board();
  auto term_sz = rawterm::get_term_size();

  if (int32_t(board.size()) >= term_sz.horizontal * term_sz.vertical) {
    Willow::alert(test,
                  std::format("Board size is {}, expected {}\n", board.size(),
                              term_sz.horizontal * term_sz.vertical));
    return 1;
  }
  return 0;
}

int test_generate_initial_cells([[maybe_unused]] Willow::Test *test) {
  board_t board = generate_initial_cells("tests/test_config.json");
  std::array<rawterm::Pos, 4> cells = {rawterm::Pos(2, 5), rawterm::Pos(2, 6),
                                       rawterm::Pos(3, 5), rawterm::Pos(3, 6)};

  for (auto &&[idx, cell] : enumerate<rawterm::Pos>(cells, 1)) {
    if (board.find(cell) == board.end()) {
      return idx;
    }
  }

  return 0;
}

int test_count_live_neighbors(Willow::Test *test) { return 1; }

int test_compute_next(Willow::Test *test) { return 1; }

int test_redraw_board(Willow::Test *test) { return 1; }
