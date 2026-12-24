#pragma once

#include "../utils/Enums.h"
#include "../utils/GameCookie.h"

class TitleScreenState {

    private:

        uint16_t counter = 0;               // frames since the title came up
        bool scores = false;                // SCORES is chosen, after the levels

    public:

        void activate();
        bool isOnScores() const { return this->scores; }
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render(GameCookie *cookie);

};
