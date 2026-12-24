#pragma once

#include "../utils/Enums.h"
#include "../utils/GameCookie.h"

class SplashScreenState {

    private:

        static constexpr uint8_t Leaving = 255;
        uint8_t counter = 0;

    public:

        void activate();
        GameStateType update(GameStateType currentState, GameCookie *cookie);
        void render();

};
