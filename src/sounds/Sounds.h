#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The Pokitto original streamed two recordings from its SD card (lights1.raw
//  from the splash on, lights2.raw when a puzzle is solved: LightsOut_Pokitto/Banner
//  and Icons for POP/music/) and played one sample, a light switch. CHGame
//  plays one note at a time, so the two tunes here are short ones written for
//  it, not the recordings, and the switch is a click and a note.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    AUDIO_STEPS(SWITCH) = { AUDIO_STEP(2400, 1500, 8), AUDIO_STEP(520, 520, 90) };          // a click, then a note
    AUDIO_STEPS(HINT) = { AUDIO_STEP(780, 780, 60), AUDIO_STEP(1040, 1040, 60), AUDIO_STEP(1560, 1560, 100) };

    AUDIO_STEPS(EXPLOSION) = { AUDIO_STEP(900, 200, 50), AUDIO_STEP(420, 100, 90), AUDIO_STEP(200, 60, 130) };
    AUDIO_STEPS(POP) = { AUDIO_STEP(1600, 400, 24), AUDIO_REST(16), AUDIO_STEP(700, 200, 20) };
    AUDIO_STEPS(LAMP) = { AUDIO_STEP(300, 160, 20), AUDIO_REST(20), AUDIO_STEP(120, 120, 60) };

    // In the order Sound.cpp numbers them.
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(SWITCH, 1),
        AUDIO_EFFECT(EXPLOSION, 3),
        AUDIO_EFFECT(POP, 0 | audio::SOFT),
        AUDIO_EFFECT(LAMP, 1),
        AUDIO_EFFECT(HINT, 2),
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
