#pragma once

#include "../utils/Enums.h"
#include "../utils/GameCookie.h"

class HighScoreState {

    private:

        uint8_t cursor = 0;

    public:

        void activate();
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render(GameCookie *cookie);

};
