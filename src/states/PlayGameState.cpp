#include "PlayGameState.h"
#include "../images/Images.h"
#include "../effects/Effects.h"
#include "../sounds/Sound.h"
#include "../utils/Solver.h"
#include "../utils/Utils.h"

constexpr uint8_t GlowFrames = 8;
constexpr uint8_t RevealFrames = (2 * Constants::MaxSize) + 2;
constexpr uint8_t CongratulationsAt = 14;           // frames after the explosion

// CONGRATULATIONS! drops in and settles: how far it is from its place.
static const int8_t Drop[] = { -70, -60, -46, -28, -8, 0, -7, -10, -10, -7, 0, -3, -3, 0, };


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
    this->showPuzzle();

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

    this->showPuzzle();

}


// ----------------------------------------------------------------------------
//  The show: sparks as the lights change, and a party when they are all out.
//
void PlayGameState::showPuzzle() {

    memset(this->glow, 0, sizeof(this->glow));
    this->reveal = 0;
    this->hint.X = Point::None;
    this->won = 0;

}

uint8_t PlayGameState::movesLeft() const {

    Point next;
    return Solver::solve(this->grid, Constants::Size[this->level], this->cursor, next);

}

// The hint costs a move, or the high scores would be no contest.

void PlayGameState::giveHint() {

    if (Solver::solve(this->grid, Constants::Size[this->level], this->cursor, this->hint) == 0) return;

    this->moves += Constants::HintCost;
    if (this->moves >= Constants::NoMoves) this->moves = Constants::NoMoves - 1;
    this->controlMode = ControlMode::Game;
    this->flash = Constants::OutlineOn;             // the hint first
    Sound::hint();

}

Point PlayGameState::centre(uint8_t x, uint8_t y) const {

    uint8_t size = Layout::CellSize[this->level];
    Point p;
    p.X = Layout::BoardX[this->level] + (x * (size + Layout::CellGap)) + (size / 2);
    p.Y = Layout::BoardY[this->level] + (y * (size + Layout::CellGap)) + (size / 2);
    return p;

}

void PlayGameState::burst(Point cell) {

    static const int8_t Around[5][2] = { { 0, 0 }, { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, };

    for (const int8_t *d : Around) {

        uint8_t x = cell.X + d[0];              // off the left or the top, 255
        uint8_t y = cell.Y + d[1];
        if (x >= Constants::Size[this->level] || y >= Constants::Size[this->level]) continue;

        Point p = this->centre(x, y);
        this->glow[y][x] = GlowFrames;
        if (this->grid[y][x])   Effects::sparks(p.X, p.Y, 6, Colour::Flash);
        else                    Effects::embers(p.X, p.Y, 4, Colour::Fade);

    }

}

void PlayGameState::celebrate() {

    if (this->won == 0) {

        Point p = this->centre(this->cursor.X, this->cursor.Y);
        Effects::explosion(p.X, p.Y, 60);
        fx::shake(16, 4);

    }
    else if (this->won == 5 || this->won == 10) {       // and two more go up with it

        Effects::explosion(fx::rndRange(24, 104), fx::rndRange(20, 96), 30);

    }
    else if (this->won > 20 && this->won % 16 == 0) {

        // Above or below the band, in turn.
        int16_t y = (this->won % 32 == 0) ? fx::rndRange(12, 36) : fx::rndRange(80, 104);
        Effects::firework(fx::rndRange(20, 108), y, Effects::brightColour(this->won / 16));
        Sound::pop();

    }

    if (this->won < 60000) this->won++;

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

    Effects::clear();
    Utils::randomSeed(micros());
    this->createPuzzle();

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
GameStateType PlayGameState::update(GameStateType currentState, GameCookie *cookie) {

    uint8_t last = Constants::Size[this->level] - 1;

    if (this->reveal < RevealFrames) this->reveal++;
    if (++this->flash >= Constants::OutlineOn + Constants::OutlineOff) this->flash = 0;

    for (auto &row : this->glow) {
        for (uint8_t &g : row) {
            if (g > 0) g--;
        }
    }

    if (this->isComplete()) {

        this->celebrate();

        if (Utils::pressed(A_BUTTON)) {

            cookie->setLastMoves(this->moves);
            currentState = GameStateType::HighScore_Activate;

        }

    }
    else if (this->controlMode == ControlMode::Game) {

        Point before = this->cursor;

        if (Utils::pressed(LEFT_BUTTON) && this->cursor.X > 0)       this->cursor.X--;
        if (Utils::pressed(RIGHT_BUTTON) && this->cursor.X < last)   this->cursor.X++;
        if (Utils::pressed(UP_BUTTON) && this->cursor.Y > 0)         this->cursor.Y--;
        if (Utils::pressed(DOWN_BUTTON) && this->cursor.Y < last)    this->cursor.Y++;

        if (this->cursor.X != before.X || this->cursor.Y != before.Y) this->flash = 0;      // show them at once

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

            this->hint.X = Point::None;
            this->burst(this->cursor);

            if (this->isComplete()) {

                Sound::explosion();
                Sound::end();

            }
            else {

                Sound::lightSwitch(this->cursor.X, last + 1);

            }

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

                case MenuOption::Hint:
                    this->giveHint();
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

            if (x + y >= this->reveal) continue;

            bool on = this->grid[y][x];
            bool fresh = this->glow[y][x] > GlowFrames / 2 || x + y + 3 > this->reveal;

            if (this->won > CongratulationsAt) {

                // A dance floor: rings of light, out from the last light pressed.

                uint8_t distance = abs(x - this->cursor.X) + abs(y - this->cursor.Y);
                uint16_t step = (this->won / 5) + 64 - distance;
                on = (step % 4 == 0);
                fresh = false;

            }

            // As painted, but for a moment as it changes: on, a flash; off, it dies away.

            const Utils::Remap flash(Colour::White, Colour::Flash);
            const Utils::Remap dying(Colour::DarkGrey, Colour::Fade);
            const uint8_t *remap = on ? (fresh ? flash.colours : nullptr) : this->glow[y][x] > 0 ? dying.colours : nullptr;

            uint8_t left = Layout::BoardX[this->level] + (x * pitch);
            uint8_t top = Layout::BoardY[this->level] + (y * pitch);
            bool down = this->controlMode == ControlMode::Game && this->won == 0 && x == this->cursor.X && y == this->cursor.Y && chgame.pressed(A_BUTTON);

            if (down) {                         // the key goes into the tray, its edge out of sight

                uint8_t size = Layout::CellSize[this->level];
                gfx_setClip(left, top, size, size);
                Utils::sprite(Images::Tiles[(this->level * 2) + on], left, top + Layout::Sink, remap);
                gfx_resetClip();

            }
            else {

                Utils::sprite(Images::Tiles[(this->level * 2) + on], left, top, remap);

            }

        }
    }

}

// One line round a light (reach 0), or round the cross of lights a press on it
// changes (reach 1), in the gaps between the keys. Each key draws its sides
// that face out of the shape, and carries them on across the gap to the next.

void PlayGameState::renderOutline(Point centre, uint8_t reach, uint8_t colour) const {

    const uint8_t gridSize = Constants::Size[this->level];
    const uint8_t size = Layout::CellSize[this->level];
    const uint8_t gap = Layout::CellGap;

    auto inside = [&](int8_t x, int8_t y) {
        return x >= 0 && y >= 0 && x < gridSize && y < gridSize && abs(x - centre.X) + abs(y - centre.Y) <= reach;
    };

    for (int8_t y = centre.Y - reach; y <= centre.Y + reach; y++) {

        for (int8_t x = centre.X - reach; x <= centre.X + reach; x++) {

            if (!inside(x, y)) continue;

            bool left = inside(x - 1, y), right = inside(x + 1, y);
            bool up = inside(x, y - 1), down = inside(x, y + 1);

            int16_t x0 = Layout::BoardX[this->level] + (x * (size + gap));
            int16_t y0 = Layout::BoardY[this->level] + (y * (size + gap));
            int16_t fromX = x0 - (left ? gap : 0), width = x0 + size + (right ? gap : 0) - fromX;
            int16_t fromY = y0 - (up ? gap : 0), height = y0 + size + (down ? gap : 0) - fromY;

            if (!up)    gfx_hline(fromX, y0 - 1, width, colour);
            if (!down)  gfx_hline(fromX, y0 + size, width, colour);
            if (!left)  gfx_vline(x0 - 1, fromY, height, colour);
            if (!right) gfx_vline(x0 + size, fromY, height, colour);

        }

    }

}

// CONGRATULATIONS!, its letters (8 pixels each) in every colour, on the move.

void PlayGameState::renderCongratulations() const {

    uint16_t frame = this->won - CongratulationsAt;
    int16_t y = Layout::CongratulationsY + (frame < sizeof(Drop) ? Drop[frame] : 0);

    Utils::sprite(Images::Congratulations, 0, y);

    for (uint8_t i = 0; i < 16; i++) {

        const Utils::Remap party(Colour::White, Effects::brightColour(i + 100 - ((this->won / 4) % 100)));
        gfx_setClip(2 + (i * 8), y + 4, 8, 20);
        Utils::sprite(Images::Congratulations, 0, y, party.colours);

    }

    gfx_resetClip();

}

void PlayGameState::renderMoves() const {

    uint8_t digits[4];
    uint8_t count = this->moves > 999 ? 4 : 3;
    Utils::extractDigits(digits, this->moves);

    for (uint8_t i = 0; i < count; i++) {
        Utils::sprite(Images::Font[digits[count - 1 - i] + Constants::FontZero], Layout::MovesX - 1 + (i * Layout::FigureSpacing), Layout::MovesY);
    }

}

void PlayGameState::render() {

    uint8_t pitch = Layout::CellSize[this->level] + Layout::CellGap;

    Utils::sprite(Images::Background, 0, 0);
    this->renderMoves();
    this->renderGrid();

    if (this->won > 0) {

        Effects::render();
        if (this->won >= CongratulationsAt) this->renderCongratulations();
        return;

    }

    if (this->controlMode == ControlMode::Game && this->reveal >= RevealFrames) {

        // The lights a press would change.

        if (this->isOutlineOn())                    this->renderOutline(this->cursor, 1, Colour::Outline);
        else if (this->hint.X != Point::None)       this->renderOutline(this->hint, 0, Colour::Hint);

    }

    Effects::render();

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

}
