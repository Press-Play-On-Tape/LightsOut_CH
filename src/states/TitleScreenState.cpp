#include "TitleScreenState.h"
#include "../images/Images.h"
#include "../effects/Effects.h"
#include "../sounds/Sound.h"
#include "../utils/Utils.h"

// The title with the spotlight off: each of its colours, dimmed.
static const uint8_t SpotlightOff[16] = {
    Colour::Black, Colour::Navy, Colour::Burgundy, Colour::Black, Colour::Burgundy, Colour::Black, Colour::DarkGrey, Colour::LightGrey,
    Colour::Red, Colour::Red, Colour::Black, Colour::Tan, Colour::Blue, Colour::LightGrey, Colour::Pink, 15,
};

constexpr uint8_t SpotlightOn = 14;                 // frames until it comes on


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void TitleScreenState::activate() {

    this->counter = 0;
    Effects::clear();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
GameStateType TitleScreenState::update(GameStateType currentState, GameCookie *cookie) {

    uint8_t level = cookie->level;

    if (Utils::pressed(UP_BUTTON) && cookie->level > 0)                          cookie->level--;
    if (Utils::pressed(DOWN_BUTTON) && cookie->level < Constants::Levels - 1)    cookie->level++;

    if (level != cookie->level) {

        for (uint8_t i = 0; i < 5; i++) Effects::sparks(38 + (i * 13), Layout::TitleLevelY, 3, Effects::brightColour(i));

    }

    this->counter++;
    if (this->counter == SpotlightOn) Sound::lamp();
    if (this->counter > SpotlightOn && this->counter % 3 == 0) Effects::dust();

    if (Utils::pressed(A_BUTTON)) {

        currentState = GameStateType::PlayGame_Activate;

    }
    else if (Utils::pressed(B_BUTTON)) {

        cookie->setLastMoves(Constants::NoMoves);
        currentState = GameStateType::HighScore_Activate;

    }

    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state ..
//
void TitleScreenState::render(GameCookie *cookie) {

    uint8_t level = cookie->level;
    uint8_t arrowX = Layout::TitleArrowX[level];

    gfx_clear(Colour::Black);

    // The spotlight comes on, and now and then it flickers.

    uint8_t blink = this->counter % 256;
    bool off = this->counter < SpotlightOn || (blink >= 200 && blink < 203) || (blink >= 212 && blink < 214);

    Utils::sprite(Images::Title, 0, 0, off ? SpotlightOff : nullptr);
    Utils::sprite(Images::LevelTexts[level], Layout::LevelX, Layout::TitleLevelY);
    Utils::sprite(level == 0 ? Images::Arrow_Up_Dark : Images::Arrow_Up, arrowX, Layout::TitleArrowUpY);
    Utils::sprite(level == Constants::Levels - 1 ? Images::Arrow_Down_Dark : Images::Arrow_Down, arrowX, Layout::TitleArrowDownY);

    Effects::render();

}
