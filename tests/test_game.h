#include <array>
#include <format>

#include <rawterm/core.h>

#include "../src/game.h"
#include "enumerate.h"

int test_generate_blank_board(Willow::Test* test) {
    board_t board = generate_blank_board();
    auto term_sz = rawterm::get_term_size();

    if (int32_t(board.size()) >= term_sz.horizontal * term_sz.vertical) {
        Willow::alert(
            test, std::format(
                      "Board size is {}, expected {}\n", board.size(),
                      term_sz.horizontal * term_sz.vertical));
        return 1;
    }
    return 0;
}

int test_generate_initial_cells([[maybe_unused]] Willow::Test* test) {
    board_t board = generate_initial_cells("tests/test_config.json");
    std::array<rawterm::Pos, 4> cells = {
        rawterm::Pos(2, 5), rawterm::Pos(2, 6), rawterm::Pos(3, 5), rawterm::Pos(3, 6)};

    for (auto&& [idx, cell] : enumerate<rawterm::Pos>(cells, 1)) {
        if (board.find(cell) == board.end()) {
            return idx;
        }
    }

    return 0;
}

int test_count_live_neighbors([[maybe_unused]] Willow::Test* test) {
    board_t board = generate_blank_board();
    board[{1, 1}] = true;
    board[{1, 3}] = true;
    board[{5, 5}] = true;

    rawterm::Pos pos = {2, 2};
    const int count = count_live_neighbors(board, pos);
    if (count != 2) {
        return 1;
    }
    return 0;
}

int test_compute_next([[maybe_unused]] Willow::Test* test) {
    board_t board = generate_blank_board();
    board[{1, 1}] = true;
    board[{2, 2}] = true;
    board[{3, 1}] = true;
    board[{3, 2}] = true;
    board[{3, 3}] = true;

    board_t next = generate_blank_board();
    compute_next(board, next);

    std::array<rawterm::Pos, 5> expected = {
        rawterm::Pos(2, 1), rawterm::Pos(2, 3), rawterm::Pos(3, 2), rawterm::Pos(3, 3),
        rawterm::Pos(4, 2)};

    for (auto&& [idx, cell] : enumerate<rawterm::Pos>(expected, 1)) {
        if (board.find(cell) == board.end()) {
            return idx;
        }
    }

    return 0;
}

int test_redraw_board(Willow::Test* test) {
    board_t board = generate_blank_board();
    board[{1, 1}] = true;
    board[{2, 2}] = true;
    board[{3, 1}] = true;
    board[{3, 2}] = true;
    board[{3, 3}] = true;

    board_t next = generate_blank_board();
    next[{2, 2}] = true;
    next[{3, 2}] = true;
    next[{3, 3}] = true;

    // Redirect cout to capture output
    std::streambuf* old_cout = std::cout.rdbuf();
    std::ostringstream capture_output;
    std::cout.rdbuf(capture_output.rdbuf());

    board_t result = redraw_board(board, next);

    // Restore cout
    std::cout.rdbuf(old_cout);

    if (result != next) {
        Willow::alert(test, "Returned board does not match the next board");
        return 1;
    }

    // Check that the output contains ANSI escape sequences for changed cells
    std::string output = capture_output.str();

    if (output.find("\x1B[1;1H") == std::string::npos ||
        output.find("\x1B[3;1H") == std::string::npos) {
        Willow::alert(test, "Missing ANSI escape sequences for removed cells");
        return 2;
    }

    return 0;
}
