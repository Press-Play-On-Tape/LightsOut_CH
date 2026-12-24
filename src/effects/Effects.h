#pragma once

#include <stdint.h>

// Sparks, explosions, fireworks and confetti: one pool of particles, moved
// once a frame (Game::loop()) and drawn by each screen where it wants them.
// For show only: nothing here changes the game or its random numbers.
namespace Effects {

    constexpr uint8_t MaxParticles = 120;       // when they are all in use, no more are added

    void clear();
    void update();
    void render();

    uint8_t brightColour(uint8_t i);                                                // the party colours, round and round

    void sparks(int16_t x, int16_t y, uint8_t count, uint8_t colour);               // a light coming on
    void embers(int16_t x, int16_t y, uint8_t count, uint8_t colour);               // a light going out: a few fall
    void explosion(int16_t x, int16_t y, uint8_t count);                            // big, in every colour
    void firework(int16_t x, int16_t y, uint8_t colour);                            // a ring that hangs, then falls
    void confetti();                                                                // one piece, from the top
    void dust();                                                                    // a mote in the title's beam

}
