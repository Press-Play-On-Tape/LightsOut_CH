#include "Sound.h"
#include "Sounds.h"

namespace Sound {

    void begin()        { audio::begin(Sounds::EFFECTS, sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]), true); }
    void intro()        { audio::melody(Sounds::INTRO, false); }
    void end()          { audio::melody(Sounds::END, false); }
    void lightSwitch()  { audio::sfx(static_cast<uint8_t>(0)); }

}
