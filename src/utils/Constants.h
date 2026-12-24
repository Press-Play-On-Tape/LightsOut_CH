#pragma once

#include <stdint.h>
#include "../images/Sprites.h"

namespace Constants {

    constexpr uint8_t FrameRate = 30;               // the Pokitto's: the game counts frames

    constexpr uint8_t Levels = 3;
    constexpr uint8_t MaxSize = 9;
    constexpr uint8_t Size[Levels] = { 5, 7, 9, };          // lights a side, by level
    constexpr uint8_t InitMoves[Levels] = { 7, 11, 17, };   // lights pressed to make a puzzle

    // The outlines, in frames: the lights a press will change, then a gap, when
    // the hint shows if there is one.
    constexpr uint8_t OutlineOn = 10;
    constexpr uint8_t OutlineOff = 7;

    constexpr uint8_t HintCost = 1;                 // moves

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
    constexpr uint8_t TitleLevelY = 113;
    constexpr uint8_t TitleArrowX[Constants::Levels + 1] = { LevelX + 71, LevelX + 85, LevelX + 71, LevelX + 85, };  // after the word
    constexpr uint8_t TitleArrowUpY = TitleLevelY + 1;
    constexpr uint8_t TitleArrowDownY = TitleLevelY + 7;

    // --- the board, by level: the first light, and from one light to the next.
    // They go in the tray of art/Background.png: 112 x 110, at (8, 1).

    constexpr uint8_t CellSize[Constants::Levels] = { Images::Tile_Easy_On_Width, Images::Tile_Normal_On_Width, Images::Tile_Hard_On_Width, };
    constexpr uint8_t CellGap = 2;
    constexpr uint8_t BoardX[Constants::Levels] = { 12, 12, 11, };
    constexpr uint8_t BoardY[Constants::Levels] = { 5, 5, 3, };

    constexpr uint8_t Sink = 2;                     // how far a key goes down when pressed

    // The hand, from the light it points at: its fingertip is on the light. On the
    // bottom row the hand must stop short of the moves (MovesY).
    constexpr uint8_t HandX[Constants::Levels] = { 3, 3, 1, };
    constexpr uint8_t HandY[Constants::Levels] = { 2, 5, 2, };

    constexpr uint8_t MovesX = 73;                  // the figures: MOVES is in art/Background.png
    constexpr uint8_t MovesY = 118;
    constexpr uint8_t FigureSpacing = 6;            // figures are 5 wide, letters up to 7, in frames of 8
    constexpr uint8_t LetterSpacing = 8;

    // --- the menu, over the board

    constexpr uint8_t MenuX = 52;
    constexpr uint8_t MenuY = 28;
    constexpr uint8_t MenuOptionX = MenuX + 4;      // the chosen line, drawn over the menu's own
    constexpr uint8_t MenuOptionY = MenuY + 4;
    constexpr uint8_t MenuSpacing = 12;

    constexpr uint8_t CongratulationsY = 43;

    // --- the high scores: the panels, MOVES and NAME are art/HighScore.png

    constexpr uint8_t HighScoreLevelY = 8;
    constexpr uint8_t HighScoreArrowLeftX = LevelX - 9;     // either side of the longest name
    constexpr uint8_t HighScoreArrowRightX = LevelX + Images::LevelText_Easy_Width + 6;
    constexpr uint8_t HighScoreArrowY = HighScoreLevelY + 4;
    constexpr uint8_t Top5X = (Screen - Images::Top5Scores_Width) / 2;
    constexpr uint8_t Top5Y = 26;
    constexpr uint8_t EnterX = (Screen - Images::EnterInitials_Width) / 2;
    constexpr uint8_t EnterY = 12;

    constexpr uint8_t ScoreY = 65;
    constexpr uint8_t ScoreSpacing = 11;
    constexpr uint8_t ScoreMovesX = 24;
    constexpr uint8_t ScoreNameX = 84;
    constexpr uint8_t MarkerLeftX = 15;             // either side of a new score
    constexpr uint8_t MarkerRightX = 113;

}
