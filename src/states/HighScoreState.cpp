#include "HighScoreState.h"
#include "../images/Images.h"
#include "../effects/Effects.h"
#include "../sounds/Sound.h"
#include "../utils/Utils.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void HighScoreState::activate(uint8_t level) {

    this->level = level;
    this->cursor = 0;
    Effects::clear();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
GameStateType HighScoreState::update(GameStateType currentState, GameCookie *cookie) {

    uint8_t index = cookie->getLastMovesIndex();

    if (index != Constants::NoScore) {

        if (chgame.frameCount % (index == 0 ? 3 : 7) == 0) Effects::confetti();     // the more, the better the score

        uint8_t *initials = cookie->initials[cookie->level][index];
        uint8_t &letter = initials[this->cursor];

        if (Utils::repeat(UP_BUTTON))           letter = (letter == Constants::FontLast ? 0 : letter + 1);
        else if (Utils::repeat(DOWN_BUTTON))    letter = (letter == 0 ? Constants::FontLast : letter - 1);

        if (Utils::pressed(LEFT_BUTTON) && this->cursor > 0)                                this->cursor--;
        if (Utils::pressed(RIGHT_BUTTON) && this->cursor < Constants::Initials - 1)         this->cursor++;

        if (Utils::pressed(A_BUTTON) && initials[0] != 0 && initials[1] != 0 && initials[2] != 0) {

            cookie->setLastMoves(Constants::NoMoves);
            cookie->saveCookie();

            uint8_t rowY = Layout::ScoreY + (index * Layout::ScoreSpacing) + 4;
            Effects::explosion(Layout::ScoreNameX + 12, rowY, 30);
            Effects::explosion(Layout::ScoreMovesX + 12, rowY, 30);
            Sound::explosion();

        }

    }
    else {

        if (Utils::pressed(LEFT_BUTTON) && this->level > 0)                                 this->level--;
        if (Utils::pressed(RIGHT_BUTTON) && this->level < Constants::Levels - 1)            this->level++;

        if (Utils::pressed(A_BUTTON | B_BUTTON)) currentState = GameStateType::TitleScreen_Activate;

    }

    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state ..
//
void HighScoreState::render(GameCookie *cookie) {

    bool flash = Utils::getFrameCountHalf(32);
    uint8_t index = cookie->getLastMovesIndex();
    uint8_t level = this->level;

    Utils::sprite(Images::HighScore, 0, 0);
    Effects::render();                      // behind the letters

    if (index != Constants::NoScore) {

        Utils::sprite(Images::EnterInitials, Layout::EnterX, Layout::EnterY);

    }
    else {

        Utils::sprite(Images::LevelTexts[level], Layout::LevelX, Layout::HighScoreLevelY);
        Utils::sprite(level == 0 ? Images::Arrow_Left_Dark : Images::Arrow_Left, Layout::HighScoreArrowLeftX, Layout::HighScoreArrowY);
        Utils::sprite(level == Constants::Levels - 1 ? Images::Arrow_Right_Dark : Images::Arrow_Right, Layout::HighScoreArrowRightX, Layout::HighScoreArrowY);
        Utils::sprite(Images::Top5Scores, Layout::Top5X, Layout::Top5Y);

    }

    for (uint8_t y = 0; y < Constants::Scores; y++) {

        uint8_t rowY = Layout::ScoreY + (y * Layout::ScoreSpacing);

        // The best score is gold; a new one runs through the colours.

        const Utils::Remap gold(Colour::White, Colour::Yellow);
        const Utils::Remap party(Colour::White, Effects::brightColour(chgame.frameCount / 6));
        const uint8_t *remap = (y == index ? party.colours : y == 0 ? gold.colours : nullptr);

        uint8_t digits[4];
        Utils::extractDigits(digits, cookie->moves[level][y]);

        for (uint8_t x = 0; x < 4; x++) {
            Utils::sprite(Images::Font[digits[3 - x] + Constants::FontZero], Layout::ScoreMovesX + (x * Layout::FigureSpacing), rowY, remap);
        }

        for (uint8_t x = 0; x < Constants::Initials; x++) {

            if (y == index && x == this->cursor && !flash) continue;        // the letter being chosen flashes
            Utils::sprite(Images::Font[cookie->initials[level][y][x]], Layout::ScoreNameX + (x * Layout::LetterSpacing), rowY, remap);

        }

        if (y == index) {

            Utils::sprite(Images::HighScore_Marker, Layout::MarkerLeftX, rowY - 1);
            Utils::sprite(Images::HighScore_Marker, Layout::MarkerRightX, rowY - 1);

        }

    }

}
