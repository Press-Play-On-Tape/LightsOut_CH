#include "TitleScreenState.h"
#include "../images/Images.h"
#include "../utils/Utils.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void TitleScreenState::activate() { }


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
GameStateType TitleScreenState::update(GameStateType currentState, GameCookie *cookie) {

    if (Utils::pressed(UP_BUTTON) && cookie->level > 0)                          cookie->level--;
    if (Utils::pressed(DOWN_BUTTON) && cookie->level < Constants::Levels - 1)    cookie->level++;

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

    Utils::sprite(Images::Title, 0, 0);
    Utils::sprite(Images::LevelTexts[level], Layout::LevelX, Layout::TitleLevelY);
    Utils::sprite(level == 0 ? Images::Arrow_Up_Dark : Images::Arrow_Up, arrowX, Layout::TitleArrowUpY);
    Utils::sprite(level == Constants::Levels - 1 ? Images::Arrow_Down_Dark : Images::Arrow_Down, arrowX, Layout::TitleArrowDownY);

}
