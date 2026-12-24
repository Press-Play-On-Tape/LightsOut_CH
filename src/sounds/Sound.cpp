#include "Sound.h"
#include "Sounds.h"

namespace Sound {

    void begin()        { audio::begin(Sounds::EFFECTS, sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]), true); }
    void intro()        { audio::melody(Sounds::INTRO, false); }
    void end()          { audio::melody(Sounds::END, false); }

    void lightSwitch(uint8_t column, uint8_t columns) {

        static const uint8_t Scale[] = { 0, 2, 4, 7, 9, 12 };       // five notes that sound well in any order
        audio::sfx(static_cast<uint8_t>(0), Scale[(column * 5) / (columns - 1)]);

    }

    void explosion()    { audio::sfx(static_cast<uint8_t>(1)); }
    void pop()          { audio::sfx(static_cast<uint8_t>(2)); }
    void hint()         { audio::sfx(static_cast<uint8_t>(4)); }
    void lamp()         { audio::sfx(static_cast<uint8_t>(3)); }

}
