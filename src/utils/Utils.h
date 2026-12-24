#pragma once

#include <CHGame.h>
#include <CHGfx.h>
#include <stddef.h>
#include "Constants.h"
#include "Palettes.h"

namespace Utils {

    // --- frames ------------------------------------------------------------------

    static inline bool getFrameCountHalf(uint16_t mod) {
        return (chgame.frameCount % mod) > (mod / 2);
    }


    // --- buttons -----------------------------------------------------------------
    //
    // The Pokitto's A and B are A and B. Its third button, C (the menu), is
    // START or SELECT here.

    constexpr uint8_t BUTTON_C = START_BUTTON | SELECT_BUTTON;

    static inline bool pressed(uint8_t button) {            // just now
        return chgame.justPressed(button);
    }

    // Pressed, then again every few frames while held.
    static inline bool repeat(uint8_t button) {
        return chgame.repeat(button, Constants::RepeatDelay, Constants::RepeatRate);
    }


    // --- random numbers (the library's rnd() is for show, from a fixed seed) ------

    extern uint32_t seed;

    static inline void randomSeed(uint32_t value) {
        seed ^= value;
        if (seed == 0) seed = 1;                            // xorshift would stick at 0
    }

    static inline uint16_t random(uint16_t max) {           // 0 ... max - 1
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return (seed >> 8) % max;
    }


    // --- drawing -----------------------------------------------------------------

    static inline void sprite(const uint8_t *image, int16_t x, int16_t y, const uint8_t *remap = nullptr) {
        sprite4(image, x, y, remap);
    }

    // A sprite with one or two of its colours changed.
    struct Remap {

        uint8_t colours[16];

        Remap(uint8_t from, uint8_t to) {
            for (uint8_t i = 0; i < 16; i++) this->colours[i] = i;
            this->colours[from] = to;
        }

        Remap(uint8_t from, uint8_t to, uint8_t from2, uint8_t to2) : Remap(from, to) {
            this->colours[from2] = to2;
        }

    };

    // Extract individual digits, the units first.
    template <size_t size> void extractDigits(uint8_t (&buffer)[size], uint16_t value) {

        for (size_t i = 0; i < size; ++i) {
            buffer[i] = value % 10;
            value /= 10;
        }

    }

}
