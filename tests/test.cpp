#include <willow/reporters.h>
#include <willow/willow.h>

#include "test_game.h"

auto main() -> int {
    Willow::PreCommitReporter reporter = {};

    return Willow::runTests(
        {
            {"generate_blank_board", test_generate_blank_board},
            {"generate_initial_cells", test_generate_initial_cells},
            {"count_live_neighbors", test_count_live_neighbors},
            {"compute_next", test_compute_next},
            {"redraw_board", test_redraw_board},
        },
        reporter);
}
