#pragma once

// The game's sounds (the tables are in Sounds.h, compiled in Sound.cpp alone).
namespace Sound {

    void begin();
    void intro();           // the theme, once through (the Pokitto's lights1.raw)
    void end();             // a puzzle solved (lights2.raw)
    void lightSwitch();     // a light pressed (sfx_Switch)

}
