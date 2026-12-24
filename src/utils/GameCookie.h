#pragma once

#include <CHGame.h>
#include "Constants.h"

// The original kept this in a Pokitto cookie. On CHGame it is a save:: record
// in flash. saveCookie() only marks it changed: flush() writes it, between
// gfx_wait() and the flush (LightsOut_CH.ino), so the game can call
// saveCookie() wherever the original did.

class GameCookie {

    public:

        static constexpr uint32_t Magic = save::magic("LtOt");
        static constexpr uint8_t Version = 1;
        static constexpr uint8_t Initialised = 12;

        uint8_t initialised;
        uint8_t level;
        uint8_t lastMovesIndex;             // the new score's place, or NoScore
        uint8_t initials[Constants::Levels][Constants::Scores][Constants::Initials];
        uint16_t moves[Constants::Levels][Constants::Scores];
        uint16_t lastMoves;

    private:

        static bool dirty;

    public:

        void initialise() {

            this->initialised = Initialised;

            for (uint8_t l = 0; l < Constants::Levels; l++) {

                for (uint8_t x = 0; x < Constants::Scores; x++) {

                    this->moves[l][x] = 210 + (x * 10);

                    for (uint8_t y = 0; y < Constants::Initials; y++) {
                        this->initials[l][x][y] = x + 1;
                    }

                }

            }

            this->lastMoves = 0;
            this->lastMovesIndex = Constants::NoScore;
            this->level = 0;
            this->saveCookie();

        }

        void load() {

            if (!save::load(Magic, Version, *this) || this->initialised != Initialised || this->level >= Constants::Levels) {
                this->initialise();
            }
            else {
                dirty = false;
            }

        }

        void saveCookie() {

            dirty = true;

        }

        void flush() {

            if (dirty) {
                save::store(Magic, Version, *this);
                dirty = false;
            }

        }

        uint8_t getLastMovesIndex() const {

            return this->lastMovesIndex;

        }

        // Puts a score in the level's table, if it is good enough, with its
        // initials still to enter. Returns its place, or NoScore.

        uint8_t setLastMoves(uint16_t numberOfMoves) {

            uint8_t index = Constants::NoScore;
            uint16_t *moves = this->moves[this->level];
            auto &initials = this->initials[this->level];

            for (uint8_t x = 0; x < Constants::Scores; x++) {

                if (numberOfMoves <= moves[x]) {
                    index = x;
                    break;
                }

            }

            if (index != Constants::NoScore) {

                for (uint8_t x = Constants::Scores - 1; x > index; x--) {

                    moves[x] = moves[x - 1];
                    for (uint8_t y = 0; y < Constants::Initials; y++) initials[x][y] = initials[x - 1][y];

                }

                moves[index] = numberOfMoves;
                for (uint8_t y = 0; y < Constants::Initials; y++) initials[index][y] = 0;

            }

            this->lastMoves = numberOfMoves;
            this->lastMovesIndex = index;

            return index;

        }

};

static_assert(sizeof(GameCookie) <= save::MAX_DATA, "the save record is too big for CHGame");
