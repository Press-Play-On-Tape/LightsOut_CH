#pragma once

#include "../utils/Constants.h"
#include "../utils/Enums.h"
#include "../utils/GameCookie.h"
#include "../utils/Structs.h"

class PlayGameState {

    private:

        bool grid[Constants::MaxSize][Constants::MaxSize];
        bool orig[Constants::MaxSize][Constants::MaxSize];
        bool create[Constants::MaxSize][Constants::MaxSize];
        uint8_t glow[Constants::MaxSize][Constants::MaxSize];       // frames left of a light's change
        uint8_t reveal = 0;                             // a new puzzle appears from the top left
        Point hint;                                     // a light to press (X = None: no hint showing)
        uint8_t flash = 0;                              // the outlines' frame
        uint16_t won = 0;                               // frames since it was solved
        uint16_t moves = 0;
        uint8_t level = 0;

        Point cursor;
        Point lastMove;                                 // pressing it again takes the move back
        MenuOption menuOption = MenuOption::NewGame;
        ControlMode controlMode = ControlMode::Game;

    private:

        void toggleCell(Point cell);
        void clearMoves();
        void clearPuzzle();
        void resetPuzzle();
        void createPuzzle();
        void showPuzzle();
        void giveHint();
        void burst(Point cell);
        void celebrate();
        Point centre(uint8_t x, uint8_t y) const;
        void renderGrid() const;
        void renderOutline(Point centre, uint8_t reach, uint8_t colour) const;
        void renderCongratulations() const;
        void renderMoves() const;

    public:

        void activate(GameCookie *cookie);
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render();

        bool isComplete() const;
        bool isLit(uint8_t x, uint8_t y) const { return this->grid[y][x]; }
        uint16_t getMoves() const { return this->moves; }
        uint8_t movesLeft() const;                      // at best
        bool isOutlineOn() const { return this->flash < Constants::OutlineOn; }
        Point getHint() const { return this->hint; }
        Point getCursor() const { return this->cursor; }

};
