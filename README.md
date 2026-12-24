# Lights Out for CHGame

Press a light and it changes, with the ones beside, above and below it. Turn them all off in as few moves as you can. There are three boards: easy (5 × 5), normal (7 × 7) and hard (9 × 9), each with its own top five.

This is Press Play On Tape's Lights Out for the Pokitto, ported to CHGame. The Pokitto project is kept, untouched, in [original/](original/). The licence is the original's, BSD 3-Clause ([LICENSE](LICENSE)). The splash screen is Regicide's.

## Controls

| Button | Title | Puzzle | Menu | Entering initials |
|---|---|---|---|---|
| D-pad | Up / down: the level | Move the hand | Up / down: choose | Up / down: the letter. Left / right: which one |
| A | Play | Press the light | Choose | Done, once all three are in |
| B | High scores | | Back to the puzzle | |
| START or SELECT | | Open the menu | Back to the puzzle | |
| START, held 3 s | Back to the CHGame menu | Same | Same | Same |

Pressing the light you have just pressed takes the move back.

## Art

Every picture is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data and the game:

```
python3 scripts/make_art.py
sh scripts/build.sh
```

`make_art.py` writes `src/images/Sprites.h` and `Sprites.cpp`, plus `art/sheet.png` (every sprite, 4×) so you can check the result. Don't edit `sheet.png`: it is not read.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** 16, in [art/palette/LightsOut.clr](art/palette/) for the Mac colour picker (Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`). `LightsOut.ase` and `.gpl` are the same for other paint programs. `LightsOut_Splash.*` hold the splash's colours. Any other colour becomes the nearest of the 16. Blue and pink are not used yet, so they are free to change.
- **Changing the colours themselves:** they are in two places that must agree, `GAME` in [scripts/palette.py](scripts/palette.py) and `Palettes::Game` in [src/utils/Palettes.h](src/utils/Palettes.h). `make_art.py` stops if they don't. Then run `python3 scripts/make_swatches.py` to remake the swatch files.
- **The letters:** `Font.png` is a row of 39 frames, each 8 × 8: `_`, A to Z, 0 to 9, a full stop and a space. "Moves: 000" is in CHGame's own font.
- **The board:** `Background.png` has the panel and the box for the moves. The lights are the six `Tile_*` PNGs.
- **Positions:** all under `Layout` in [src/utils/Constants.h](src/utils/Constants.h).

`scripts/convert_pokitto_art.py` made the first PNGs. It never overwrites one already in `art/` unless you name it or pass `--force`, so your edits are safe.

### From 220 × 176 to 128 × 128

Nothing was scaled. The level names, arrows, hand, menu, letters and TOP 5 SCORES are the Pokitto's, pixel for pixel. The title, the backgrounds and the lights (now 20, 13 and 10 pixels) were drawn again to fit, in the same style, with a small hand for the two bigger boards. The high scores no longer have the logo beside them. The spotlight's beam is the olive of the original's PNG, which the Pokitto had to show as grey.

## Sound

The Pokitto streamed two recordings from its SD card and played a sampled light switch. CHGame has one buzzer and plays one note at a time, so this version has a short tune at the start, another when a puzzle is solved, and a click for the switch. The tunes were written for this version. They are in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Put right from the Pokitto version

- **Making a puzzle** passed the board's size where its level was wanted, and so read past the end of a table. Puzzles are now always made on the right size of board, and can always be solved.
- **Reset** did not forget the last move, so pressing the same light again took a move from none and the count jumped to 65535.
- **A new best score** (first place) ran off the start of the high score table as it moved the others down.
- **Choosing a letter:** down from `_` skipped the space. It now goes round the same way in both directions.

## Building

Open `LightsOut_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
python3 scripts/make_chgame.py # packs both into build/LightsOut_CH.chgame, for the SD card menu
```

The game uses about 25 KB of the 50.9 KB of flash and 12.2 KB of the 18.4 KB of RAM. The menu picture, `docs/cart.png`, is the title screen, made by `python3 scripts/make_cart.py` after a host test run.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac with stand-ins for the CHGame library, pressing the game's own buttons. It goes through every screen, checks what each light changes, solves puzzles on all three boards, enters high scores, and reads the save back as if the game had been turned off and on. It also makes 300 puzzles a level and checks that each can be solved. It saves a frame of each step to `scripts/host_test/shots/`.
