#pragma once

#include "../utils/Enums.h"
#include "../utils/GameCookie.h"

class HighScoreState {

    private:

        uint8_t cursor = 0;
        uint8_t level = 0;                  // the table showing

    public:

        void activate(uint8_t level);
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render(GameCookie *cookie);

};
