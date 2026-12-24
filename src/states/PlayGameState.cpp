#include "PlayGameState.h"
#include "../images/Images.h"
#include "../sounds/Sound.h"
#include "../utils/Utils.h"


// ----------------------------------------------------------------------------
//  Press a light: it and the ones beside, above and below it change.
//
void PlayGameState::toggleCell(Point cell) {

    uint8_t last = Constants::Size[this->level] - 1;
    uint8_t x = cell.X;
    uint8_t y = cell.Y;

    this->grid[y][x] = !this->grid[y][x];

    if (x > 0)      this->grid[y][x - 1] = !this->grid[y][x - 1];
    if (x < last)   this->grid[y][x + 1] = !this->grid[y][x + 1];
    if (y > 0)      this->grid[y - 1][x] = !this->grid[y - 1][x];
    if (y < last)   this->grid[y + 1][x] = !this->grid[y + 1][x];

}

void PlayGameState::clearMoves() {

    this->moves = 0;
    this->lastMove.X = Point::None;
    this->lastMove.Y = Point::None;

}

void PlayGameState::clearPuzzle() {

    memset(this->grid, 0, sizeof(this->grid));
    memset(this->create, 0, sizeof(this->create));

}

void PlayGameState::resetPuzzle() {

    memcpy(this->grid, this->orig, sizeof(this->grid));
    this->clearMoves();

}


// ----------------------------------------------------------------------------
//  A puzzle is a dark board with some lights pressed, so it can be solved.
//
void PlayGameState::createPuzzle() {

    uint8_t gridSize = Constants::Size[this->level];

    do {

        this->clearPuzzle();

        for (uint8_t i = 0; i < Constants::InitMoves[this->level]; ) {

            uint8_t r = Utils::random(gridSize * gridSize);
            Point cell;
            cell.X = r % gridSize;
            cell.Y = r / gridSize;

            if (!this->create[cell.Y][cell.X]) {

                this->toggleCell(cell);
                this->create[cell.Y][cell.X] = true;
                i++;

            }

        }

    } while (this->isComplete());

    memcpy(this->orig, this->grid, sizeof(this->orig));
    this->clearMoves();

}

bool PlayGameState::isComplete() const {

    uint8_t gridSize = Constants::Size[this->level];

    for (uint8_t y = 0; y < gridSize; y++) {
        for (uint8_t x = 0; x < gridSize; x++) {
            if (this->grid[y][x]) return false;
        }
    }

    return true;

}


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void PlayGameState::activate(GameCookie *cookie) {

    this->level = cookie->level;
    this->menuOption = MenuOption::NewGame;
    this->controlMode = ControlMode::Game;
    this->cursor.X = 0;
    this->cursor.Y = 0;

    Utils::randomSeed(micros());
    this->createPuzzle();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
GameStateType PlayGameState::update(GameStateType currentState, GameCookie *cookie) {

    uint8_t last = Constants::Size[this->level] - 1;

    if (this->isComplete()) {

        if (Utils::pressed(A_BUTTON)) {

            cookie->setLastMoves(this->moves);
            currentState = GameStateType::HighScore_Activate;

        }

    }
    else if (this->controlMode == ControlMode::Game) {

        if (Utils::pressed(LEFT_BUTTON) && this->cursor.X > 0)       this->cursor.X--;
        if (Utils::pressed(RIGHT_BUTTON) && this->cursor.X < last)   this->cursor.X++;
        if (Utils::pressed(UP_BUTTON) && this->cursor.Y > 0)         this->cursor.Y--;
        if (Utils::pressed(DOWN_BUTTON) && this->cursor.Y < last)    this->cursor.Y++;

        if (Utils::pressed(A_BUTTON)) {

            this->toggleCell(this->cursor);

            if (this->cursor.X == this->lastMove.X && this->cursor.Y == this->lastMove.Y) {

                this->moves--;
                this->lastMove.X = Point::None;
                this->lastMove.Y = Point::None;

            }
            else {

                if (this->moves < Constants::NoMoves - 1) this->moves++;
                this->lastMove = this->cursor;

            }

            if (this->isComplete())     Sound::end();
            else                        Sound::lightSwitch();

        }
        else if (Utils::pressed(Utils::BUTTON_C)) {

            this->controlMode = ControlMode::Menu;

        }

    }
    else {

        if (Utils::pressed(UP_BUTTON))                      this->menuOption--;
        if (Utils::pressed(DOWN_BUTTON))                    this->menuOption++;
        if (Utils::pressed(B_BUTTON | Utils::BUTTON_C))     this->controlMode = ControlMode::Game;

        if (Utils::pressed(A_BUTTON)) {

            switch (this->menuOption) {

                case MenuOption::NewGame:
                    this->createPuzzle();
                    break;

                case MenuOption::Reset:
                    this->resetPuzzle();
                    break;

                case MenuOption::MainMenu:
                    currentState = GameStateType::TitleScreen_Activate;
                    break;

            }

        }

    }

    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state ..
//
void PlayGameState::renderGrid() const {

    uint8_t gridSize = Constants::Size[this->level];
    uint8_t pitch = Layout::CellSize[this->level] + Layout::CellGap;

    for (uint8_t y = 0; y < gridSize; y++) {
        for (uint8_t x = 0; x < gridSize; x++) {
            Utils::sprite(Images::Tiles[(this->level * 2) + this->grid[y][x]], Layout::BoardX[this->level] + (x * pitch), Layout::BoardY[this->level] + (y * pitch));
        }
    }

}

void PlayGameState::renderMoves() const {

    char buffer[] = "Moves: 0000";
    uint8_t digits[4];
    uint8_t count = this->moves > 999 ? 4 : 3;
    Utils::extractDigits(digits, this->moves);

    for (uint8_t i = 0; i < count; i++) buffer[7 + i] = '0' + digits[count - 1 - i];
    buffer[7 + count] = 0;

    gfx_text((Layout::Screen - ((7 + count) * 6) + 1) / 2, Layout::MovesY, buffer, Colour::Moves);

}

void PlayGameState::render() {

    uint8_t pitch = Layout::CellSize[this->level] + Layout::CellGap;

    Utils::sprite(Images::Background, 0, 0);
    this->renderMoves();
    this->renderGrid();

    if (this->controlMode == ControlMode::Menu) {

        uint8_t option = static_cast<uint8_t>(this->menuOption);

        Utils::sprite(Images::Menu, Layout::MenuX, Layout::MenuY);
        Utils::sprite(Images::Menu_Options[option], Layout::MenuOptionX, Layout::MenuOptionY + (option * Layout::MenuSpacing));

    }
    else {

        Utils::sprite(Images::Hands[this->level],
                      Layout::BoardX[this->level] + (this->cursor.X * pitch) + Layout::HandX[this->level],
                      Layout::BoardY[this->level] + (this->cursor.Y * pitch) + Layout::HandY[this->level]);

    }

    if (this->isComplete()) Utils::sprite(Images::Congratulations, 0, Layout::CongratulationsY);

}
