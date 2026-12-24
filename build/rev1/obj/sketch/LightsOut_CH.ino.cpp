#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/LightsOut_CH/LightsOut_CH.ino"
// Lights Out, for CHGame.
//
// Press a light and it changes, with the ones beside, above and below it.
// Turn them all off in as few moves as you can: 5 x 5, 7 x 7 or 9 x 9. The
// original is Press Play On Tape's Lights Out for the Pokitto (its files are
// kept in original/).
//
// The game is in src/, with the original's files and names. The art is in
// art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Game.h"
#include "src/utils/Constants.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("LITE 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A / FX_B
    chgame.setFrameRate(Constants::FrameRate);

    cookie.load();
    game.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: draw this one
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    game.loop();                        // the original updates and draws in one pass

    gfx_flushAsync();

}
