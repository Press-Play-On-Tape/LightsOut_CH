#pragma once

#include "../utils/Enums.h"
#include "../utils/GameCookie.h"

class TitleScreenState {

    private:

        uint16_t counter = 0;               // frames since the title came up

    public:

        void activate();
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render(GameCookie *cookie);

};
