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
        void renderGrid() const;
        void renderMoves() const;

    public:

        void activate(GameCookie *cookie);
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render();

        bool isComplete() const;
        bool isLit(uint8_t x, uint8_t y) const { return this->grid[y][x]; }
        uint16_t getMoves() const { return this->moves; }
        Point getCursor() const { return this->cursor; }

};
