#pragma once

#include "utils/GameCookie.h"
#include "states/States.h"

class Game {

  private:

    TitleScreenState titleScreenState;
    SplashScreenState splashScreenState;
    PlayGameState playGameState;
    HighScoreState highScoreState;
    
    GameCookie *cookie;
    GameStateType currentState;

  public:

    void setup(GameCookie *cookie);
    void loop(void);

    GameStateType getState() const { return this->currentState; }
    const PlayGameState & getPlayGameState() const { return this->playGameState; }

};
