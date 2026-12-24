#include "Solver.h"

#include <stdlib.h>
#include <string.h>

// Pressing a light twice does nothing and the order does not matter, so a
// solution is just which lights to press: one equation for each light, over 0
// and 1 (exclusive or), solved by elimination. Some boards have presses that
// change nothing together (2 sets of them on 5 x 5, 8 on 9 x 9): every mix of
// those is tried to find the solution with the fewest presses.

namespace Solver {

    constexpr uint8_t MaxCells = Constants::MaxSize * Constants::MaxSize;
    constexpr uint8_t MaxFree = 8;

    struct Bits {

        uint32_t w[3];                                  // 81 lights, and the answer

        bool get(uint8_t i) const { return (this->w[i >> 5] >> (i & 31)) & 1; }
        void set(uint8_t i)       { this->w[i >> 5] |= 1UL << (i & 31); }
        void flip(const Bits &b)  { for (uint8_t i = 0; i < 3; i++) this->w[i] ^= b.w[i]; }

        uint8_t count() const {
            uint8_t n = 0;
            for (uint32_t v : this->w) for (; v; v &= v - 1) n++;
            return n;
        }

    };

    static Bits rows[MaxCells];

    uint8_t solve(const bool (&grid)[Constants::MaxSize][Constants::MaxSize], uint8_t size, Point from, Point &next) {

        const uint8_t cells = size * size;
        uint8_t pivots[MaxCells];
        uint8_t frees[MaxFree];
        uint8_t rank = 0;
        uint8_t freeCount = 0;

        memset(rows, 0, sizeof(rows));

        for (uint8_t i = 0; i < cells; i++) {

            uint8_t x = i % size;
            uint8_t y = i / size;
            rows[i].set(i);
            if (x > 0)          rows[i].set(i - 1);
            if (x < size - 1)   rows[i].set(i + 1);
            if (y > 0)          rows[i].set(i - size);
            if (y < size - 1)   rows[i].set(i + size);
            if (grid[y][x])     rows[i].set(cells);

        }

        for (uint8_t c = 0; c < cells; c++) {

            uint8_t r = rank;
            while (r < cells && !rows[r].get(c)) r++;

            if (r == cells) {
                if (freeCount < MaxFree) frees[freeCount++] = c;
                continue;
            }

            Bits swap = rows[r];
            rows[r] = rows[rank];
            rows[rank] = swap;

            for (uint8_t i = 0; i < cells; i++) {
                if (i != rank && rows[i].get(c)) rows[i].flip(swap);
            }

            pivots[rank++] = c;

        }

        for (uint8_t r = rank; r < cells; r++) {
            if (rows[r].get(cells)) return 0;           // no presses can do it
        }

        Bits first = {};
        Bits quiet[MaxFree] = {};                       // presses that change nothing

        for (uint8_t r = 0; r < rank; r++) {
            if (rows[r].get(cells)) first.set(pivots[r]);
            for (uint8_t f = 0; f < freeCount; f++) {
                if (rows[r].get(frees[f])) quiet[f].set(pivots[r]);
            }
        }

        for (uint8_t f = 0; f < freeCount; f++) quiet[f].set(frees[f]);

        Bits best = first;
        uint8_t bestCount = first.count();

        for (uint16_t mix = 1; mix < (1U << freeCount); mix++) {

            Bits b = first;
            for (uint8_t f = 0; f < freeCount; f++) {
                if (mix & (1U << f)) b.flip(quiet[f]);
            }

            uint8_t n = b.count();
            if (n < bestCount) {
                best = b;
                bestCount = n;
            }

        }

        uint8_t nearest = 255;

        for (uint8_t i = 0; i < cells; i++) {

            if (!best.get(i)) continue;

            uint8_t x = i % size;
            uint8_t y = i / size;
            uint8_t distance = abs(x - from.X) + abs(y - from.Y);

            if (distance < nearest) {
                nearest = distance;
                next.X = x;
                next.Y = y;
            }

        }

        return bestCount;

    }

}
