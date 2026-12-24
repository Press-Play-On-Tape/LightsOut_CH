#pragma once

#include <stdint.h>

// The game's sounds (the tables are in Sounds.h, compiled in Sound.cpp alone).
namespace Sound {

    void begin();
    void intro();           // the theme, once through (the Pokitto's lights1.raw)
    void end();             // a puzzle solved (lights2.raw)
    void lightSwitch(uint8_t column, uint8_t columns);   // a light pressed: a note, higher to the right
    void explosion();
    void hint();
    void pop();             // a firework
    void lamp();            // the title's spotlight coming on

}
