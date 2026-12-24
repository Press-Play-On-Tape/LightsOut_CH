#pragma once

#include "../utils/Enums.h"
#include "../utils/GameCookie.h"

class TitleScreenState {

    public:

        void activate();
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render(GameCookie *cookie);

};
