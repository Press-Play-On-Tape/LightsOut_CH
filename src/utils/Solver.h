#pragma once

#include "Constants.h"
#include "Structs.h"

// Works out the fewest presses that turn every light off, for the menu's Hint.
namespace Solver {

    // How many presses are left at best (0: solved, or it cannot be), and one
    // of them, the nearest to `from`, in `next`.
    uint8_t solve(const bool (&grid)[Constants::MaxSize][Constants::MaxSize], uint8_t size, Point from, Point &next);

}
