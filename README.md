# Lights Out for CHGame

Press a light and it changes, with the ones beside, above and below it. Turn them all off in as few moves as you can. There are three boards: easy (5 × 5), normal (7 × 7) and hard (9 × 9), each with its own top five.

This is Press Play On Tape's Lights Out for the Pokitto, ported to CHGame. The Pokitto project is not part of this folder. `scripts/convert_pokitto_art.py` looks for it in `original/` here, or in `LightsOut_Pokitto` beside this folder. The licence is the original's, BSD 3-Clause ([LICENSE](LICENSE)). The splash screen is Regicide's.

## Controls

| Button | Title | Puzzle | Menu | Entering initials | High scores |
|---|---|---|---|---|---|
| D-pad | Up / down: easy, normal, hard or scores | Move the hand | Up / down: choose | Up / down: the letter. Left / right: which one | Left / right: easy, normal or hard |
| A | Play, or show the scores | Press the light | Choose | Done, once all three are in | Back to the title |
| B | The high scores for that level | | Back to the puzzle | | Back to the title |
| START or SELECT | | Open the menu | Back to the puzzle | | |
| START, held 3 s | Back to the CHGame menu | Same | Same | Same | Same |

Pressing the light you have just pressed takes the move back. The lights a press would change have one flashing outline round them all, blue: `Outline` in [src/utils/Palettes.h](src/utils/Palettes.h).

The menu has New Game, Reset, Hint and Main Menu. **Hint** flashes a red outline round a light to press, on the way to turning them all off in the fewest presses. It costs a move (`HintCost` in [src/utils/Constants.h](src/utils/Constants.h)), so that it doesn't make the high scores too easy.

## Art

Every picture is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data and the game:

```
python3 scripts/make_art.py
sh scripts/build.sh
```

`make_art.py` writes `src/images/Sprites.h` and `Sprites.cpp`, plus `art/sheet.png` (every sprite, 4×) so you can check the result. Don't edit `sheet.png`: it is not read.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** 16, in [art/palette/LightsOut.clr](art/palette/) for the Mac colour picker (Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`). `LightsOut.ase` and `.gpl` are the same for other paint programs. `LightsOut_Splash.*` hold the splash's colours. Any other colour becomes the nearest of the 16.
- **Changing the colours themselves:** they are in two places that must agree, `GAME` in [scripts/palette.py](scripts/palette.py) and `Palettes::Game` in [src/utils/Palettes.h](src/utils/Palettes.h). `make_art.py` stops if they don't. Then run `python3 scripts/make_swatches.py` to remake the swatch files.
- **The letters:** `Font.png` is a row of 39 frames, each 8 × 8: `_`, A to Z, 0 to 9, a full stop and a space, centred in its frame. The words are pictures of their own: the menu is `Menu.png`, with each line as it looks when chosen in `Menu_*.png`; MOVES and NAME are in `HighScore.png`, and MOVES is in `Background.png`.
- **The board:** `Background.png` has the tray and the box for the moves. The lights are the six `Tile_*` PNGs, each a key standing on its edge, white with an orange star when it is lit. They look the same in every game, just as they are in the PNGs, but for a yellow flash (in place of white) as a light comes on.
- **Positions:** all under `Layout` in [src/utils/Constants.h](src/utils/Constants.h).

`scripts/convert_pokitto_art.py` made the first PNGs. It never overwrites one already in `art/` unless you name it or pass `--force`, so your edits are safe.

### From 220 × 176 to 128 × 128

Nothing was scaled. The level names, the arrows, the bigger hand and the letters of CONGRATULATIONS! are the Pokitto's, pixel for pixel, but for one more row at the top of the level names' tiles. The smaller letters of the menu and the scores are new. The title and the high scores' background were drawn again to fit, in the same style, with taller letters for LIGHTS, to match OUT, the game's own tiles (drawn at 23 pixels) and a small hand for the two bigger boards. The board is new: rounded keys (19, 13 and 10 pixels) in a tray, in the game's own colours, after the look of [Muning: A Little Less Light](https://zhoustringzq.itch.io/muning-a-little-less-light) by zhoustringzq, as are the outline, the notes and the hint. None of its art or code is used. The high scores no longer have the logo beside them. The spotlight's beam is the olive of the original's PNG, which the Pokitto had to show as grey.

## Effects

These are new in the CHGame version. None of them changes the puzzle or holds up the buttons.

- **A light pressed:** lights coming on flash yellow and throw sparks; those going out drop embers and fade (`Flash` and `Fade` in [src/utils/Palettes.h](src/utils/Palettes.h)). The key sinks while A is held, and plays a note, higher to the right.
- **A puzzle solved:** explosions and a screen shake, then CONGRATULATIONS! drops in, the board turns into a dance floor, and there are fireworks until you press A.
- **The title:** the spotlight comes on, flickers now and then, and has dust in its beam.
- **The high scores:** first place is gold. A new score runs through the colours under falling confetti (more of it for first place), and goes off with a bang when the initials are in.

The particles are in [src/effects/Effects.cpp](src/effects/Effects.cpp): 120 at most (`MaxParticles`). How far they fly is the speeds and frames in `sparks()`, `embers()`, `explosion()` and `firework()`. When each effect goes off is in the states (`burst()` and `celebrate()` in [PlayGameState.cpp](src/states/PlayGameState.cpp)).

## Sound

The Pokitto streamed two recordings from its SD card and played a sampled light switch. CHGame has one buzzer and plays one note at a time, so this version has a short tune at the start, another when a puzzle is solved, a click and a note for the switch, and noises for the explosions, the fireworks and the spotlight. The tunes were written for this version. They are in [src/sounds/Sounds.h](src/sounds/Sounds.h).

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

The game uses about 31 KB of the 50.9 KB of flash and 15 KB of the 18.4 KB of RAM. The menu picture, `docs/cart.png`, is the title screen, made by `python3 scripts/make_cart.py` after a host test run.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac with stand-ins for the CHGame library, pressing the game's own buttons. It goes through every screen, checks what each light changes, solves puzzles on all three boards, follows the hints until one press is left, enters high scores, and reads the save back as if the game had been turned off and on. It also makes 300 puzzles a level and checks that each can be solved. It saves a frame of each step to `scripts/host_test/shots/`.
