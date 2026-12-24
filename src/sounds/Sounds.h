#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The Pokitto original streamed two recordings from its SD card (lights1.raw
//  from the splash on, lights2.raw when a puzzle is solved: original/Banner
//  and Icons for POP/music/) and played one sample, a light switch. CHGame
//  plays one note at a time, so the two tunes here are short ones written for
//  it, not the recordings, and the switch is a click of two steps.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    AUDIO_STEPS(SWITCH) = { AUDIO_STEP(2400, 1500, 10), AUDIO_REST(14), AUDIO_STEP(1100, 600, 16) };

    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(SWITCH, 1),
    };

    // (MIDI note, length) pairs, 0 = a rest.
    static const uint8_t INTRO_NOTES[] = {
        69,2, 72,2, 76,2, 81,4, 79,2, 76,4,
        65,2, 69,2, 72,2, 77,4, 76,2, 72,4,
        67,2, 71,2, 74,2, 79,4, 77,2, 74,4,
        76,2, 74,2, 72,2, 71,4, 68,2, 71,4,
        69,2, 72,2, 76,2, 81,4, 83,2, 84,4,
        77,2, 81,2, 84,2, 83,4, 81,2, 79,4,
        76,2, 77,2, 76,2, 74,2, 72,2, 71,2, 69,8,
    };

    static const audio::Melody INTRO = { INTRO_NOTES, sizeof(INTRO_NOTES) / 2, 110, 14 };

    static const uint8_t END_NOTES[] = {
        72,1, 76,1, 79,1, 84,2, 79,1, 84,1, 88,6,
    };

    static const audio::Melody END = { END_NOTES, sizeof(END_NOTES) / 2, 90, 12 };

}
