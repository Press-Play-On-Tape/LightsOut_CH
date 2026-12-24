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

    // Easy, normal, hard, scores. On scores, the level stays the last one chosen.

    uint8_t choice = this->scores ? Constants::Levels : cookie->level;
    uint8_t old = choice;

    if (Utils::pressed(UP_BUTTON) && choice > 0)                        choice--;
    if (Utils::pressed(DOWN_BUTTON) && choice < Constants::Levels)      choice++;

    if (choice != old) {

        this->scores = (choice == Constants::Levels);
        if (!this->scores) cookie->level = choice;

        for (uint8_t i = 0; i < 5; i++) Effects::sparks(38 + (i * 13), Layout::TitleLevelY, 3, Effects::brightColour(i));

    }

    this->counter++;
    if (this->counter == SpotlightOn) Sound::lamp();
    if (this->counter > SpotlightOn && this->counter % 3 == 0) Effects::dust();

    if (Utils::pressed(A_BUTTON) && !this->scores) {

        currentState = GameStateType::PlayGame_Activate;

    }
    else if (Utils::pressed(A_BUTTON | B_BUTTON)) {

        cookie->setLastMoves(Constants::NoMoves);
        currentState = GameStateType::HighScore_Activate;

    }

    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state ..
//
void TitleScreenState::render(GameCookie *cookie) {

    uint8_t choice = this->scores ? Constants::Levels : cookie->level;
    uint8_t arrowX = Layout::TitleArrowX[choice];

    gfx_clear(Colour::Black);

    // The spotlight comes on, and now and then it flickers.

    uint8_t blink = this->counter % 256;
    bool off = this->counter < SpotlightOn || (blink >= 200 && blink < 203) || (blink >= 212 && blink < 214);

    Utils::sprite(Images::Title, 0, 0, off ? SpotlightOff : nullptr);
    Utils::sprite(Images::LevelTexts[choice], Layout::LevelX, Layout::TitleLevelY);
    Utils::sprite(choice == 0 ? Images::Arrow_Up_Dark : Images::Arrow_Up, arrowX, Layout::TitleArrowUpY);
    Utils::sprite(choice == Constants::Levels ? Images::Arrow_Down_Dark : Images::Arrow_Down, arrowX, Layout::TitleArrowDownY);

    Effects::render();

}
