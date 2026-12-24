#pragma once

// The game's pictures. They are made from art/*.png by scripts/make_art.py
// (Sprites.h); edit the PNGs, not Sprites.*.

#include "Sprites.h"

namespace Images {

    // By level (easy, normal, hard), off then on.
    static const uint8_t * const Tiles[] = {
        Tile_Easy_Off, Tile_Easy_On, Tile_Normal_Off, Tile_Normal_On, Tile_Hard_Off, Tile_Hard_On,
    };

    static const uint8_t * const Hands[] = { Hand, Hand_Small, Hand_Small, };

    static const uint8_t * const Menu_Options[] = { Menu_NewGame, Menu_Reset, Menu_Hint, Menu_MainMenu, };

    // The title's choices: the levels, then the high scores.
    static const uint8_t * const LevelTexts[] = { LevelText_Easy, LevelText_Normal, LevelText_Hard, LevelText_Scores, };

}
