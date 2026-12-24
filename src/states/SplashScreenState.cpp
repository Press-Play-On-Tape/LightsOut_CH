#include "SplashScreenState.h"
#include "../images/Images.h"
#include "../sounds/Sound.h"
#include "../utils/Utils.h"


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash: Regicide's pictures (art/Splash_*.png),
//  animation and palette (Palettes::Splash, loaded in setup()). The game's
//  palette comes in when it is left.
//
void SplashScreenState::activate() {

    this->counter = 0;
    Sound::intro();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
GameStateType SplashScreenState::update(GameStateType currentState, GameCookie *cookie) {

    (void)cookie;

    if (this->counter < 16) this->counter++;        // a moment before a button can skip it

    if (this->counter == 16 && Utils::pressed(A_BUTTON | B_BUTTON | Utils::BUTTON_C)) {

        Utils::randomSeed(micros() ^ chgame.frameCount);
        this->counter = Leaving;
        pal::init(Palettes::Game);
        pal::setCycling(false);
        currentState = GameStateType::TitleScreen_Activate;

    }

    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state ..
//
void SplashScreenState::render() {

    constexpr int16_t CentreY = 32;

    gfx_clear(0);

    if (this->counter == Leaving) return;           // not the splash in the game's colours for a frame

    Utils::sprite(Images::Splash_PPOT, 32, CentreY + 17);

    uint8_t y = 17;

    switch (chgame.frameCount % 48) {

        case 12 ... 23:
            y = 30;
            [[fallthrough]];

        case 0 ... 11:
            Utils::sprite(Images::Splash_Arrow, 91, CentreY + 25);
            break;

        case 24 ... 35:
            y = 31;
            break;

        default: // 36 ... 47:
            y = 32;
            break;

    }

    // At y = 17 the dot sits on the tape's border, so it is not drawn.

    if (y != 17) gfx_pixel(52, CentreY + y, Palettes::SplashColour::White);

    if (y % 2 == 0) {
        Utils::sprite(Images::Splash_Spindle, 45, CentreY + 28);
    }

}
