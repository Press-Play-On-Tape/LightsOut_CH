#pragma once

#include <stdint.h>
#include "../images/Sprites.h"

namespace Constants {

    constexpr uint8_t FrameRate = 30;               // the Pokitto's: the game counts frames

    constexpr uint8_t Levels = 3;
    constexpr uint8_t MaxSize = 9;
    constexpr uint8_t Size[Levels] = { 5, 7, 9, };          // lights a side, by level
    constexpr uint8_t InitMoves[Levels] = { 7, 11, 17, };   // lights pressed to make a puzzle

    constexpr uint8_t Scores = 5;                   // high scores a level
    constexpr uint8_t Initials = 3;
    constexpr uint8_t NoScore = 255;
    constexpr uint16_t NoMoves = 9999;              // look at the high scores, with none to add

    // The letters of art/Font.png: _ A ... Z 0 ... 9 . and a space.
    constexpr uint8_t FontZero = 27;
    constexpr uint8_t FontLast = 38;

    constexpr uint8_t RepeatDelay = 16;             // choosing a letter
    constexpr uint8_t RepeatRate = 4;

}

// Where things go on the 128 x 128 screen. The pictures' sizes are in
// src/images/Sprites.h (Images::Name_Width, Name_Height), from art/.
namespace Layout {

    constexpr uint8_t Screen = 128;

    // --- the title

    constexpr uint8_t LevelX = (Screen - Images::LevelText_Easy_Width) / 2;
    constexpr uint8_t TitleLevelY = 114;
    constexpr uint8_t TitleArrowX[Constants::Levels] = { LevelX + 71, LevelX + 85, LevelX + 71, };  // after the word
    constexpr uint8_t TitleArrowUpY = TitleLevelY;
    constexpr uint8_t TitleArrowDownY = TitleLevelY + 6;

    // --- the board, by level: the first light, and from one light to the next.
    // They go in the panel of art/Background.png: 110 x 109, at (9, 3).

    constexpr uint8_t CellSize[Constants::Levels] = { Images::Tile_Easy_On_Width, Images::Tile_Normal_On_Width, Images::Tile_Hard_On_Width, };
    constexpr uint8_t CellGap = 2;
    constexpr uint8_t BoardX[Constants::Levels] = { 10, 12, 11, };
    constexpr uint8_t BoardY[Constants::Levels] = { 3, 6, 4, };

    // The hand, from the light it points at: its fingertip is on the light. On the
    // bottom row the hand must stop short of the moves (MovesY).
    constexpr uint8_t HandX[Constants::Levels] = { 3, 3, 1, };
    constexpr uint8_t HandY[Constants::Levels] = { 2, 5, 2, };

    constexpr uint8_t MovesY = 118;

    // --- the menu, over the board

    constexpr uint8_t MenuX = 47;
    constexpr uint8_t MenuY = 30;
    constexpr uint8_t MenuOptionX = MenuX + 5;      // the chosen line, drawn over the menu's own
    constexpr uint8_t MenuOptionY = MenuY + 5;
    constexpr uint8_t MenuSpacing = 15;

    constexpr uint8_t CongratulationsY = 43;

    // --- the high scores: the panels, MOVES and NAME are art/HighScore.png

    constexpr uint8_t HighScoreLevelY = 9;
    constexpr uint8_t Top5X = 10;
    constexpr uint8_t Top5Y = 26;
    constexpr uint8_t EnterX = (Screen - Images::EnterInitials_Width) / 2;
    constexpr uint8_t EnterY = 10;

    constexpr uint8_t ScoreY = 65;
    constexpr uint8_t ScoreSpacing = 11;
    constexpr uint8_t LetterSpacing = 10;
    constexpr uint8_t ScoreMovesX = 16;
    constexpr uint8_t ScoreNameX = 82;
    constexpr uint8_t MarkerLeftX = 8;              // either side of a new score
    constexpr uint8_t MarkerRightX = 115;

}
