#pragma once

#include <stdint.h>

namespace Palettes {

    // The game's colours, RGB444 (0xRGB): the Pokitto original's PICO-8
    // palette, with the colours it never drew replaced (scripts/palette.py
    // says by what). The same colours as PAL in scripts/palette.py (and
    // art/palette/LightsOut.clr): change both together.
    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0x235,      //  1 navy
        0x725,      //  2 burgundy
        0x761,      //  3 beam
        0xB74,      //  4 amber
        0x655,      //  5 dark grey
        0xBBC,      //  6 light grey
        0xFEE,      //  7 paper
        0xF05,      //  8 red
        0xFA0,      //  9 orange
        0xFE2,      // 10 yellow
        0xCA9,      // 11 tan
        0x2AF,      // 12 blue
        0xFFF,      // 13 white
        0xF7A,      // 14 pink
        0xF0F,      // 15 clear: never drawn
    };

    // The splash screen's own colours (Press Play On Tape's splash, as
    // Regicide has it), loaded while it shows. SPLASH_PAL in
    // scripts/palette.py.
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }

}

// The game's colours by name (Palettes::Game), for what the code draws itself.
namespace Colour {

    constexpr uint8_t Black = 0;
    constexpr uint8_t Moves = 6;                // "Moves: 000"

}
