#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/src/images/).

    python3 scripts/convert_pokitto_art.py               (from anywhere)
    python3 scripts/convert_pokitto_art.py --force       (redo every PNG)
    python3 scripts/convert_pokitto_art.py Title Font    (redo just these)

This is a one-off: it is the starting point for hand editing. A PNG already
in art/ is left alone unless it is named or --force is given, so edits are
never lost by running it again. scripts/make_art.py turns art/ into the
game's sprites.

The Pokitto drew on 220 x 176; CHGame has 128 x 128. Nothing is scaled:

- Copied pixel for pixel: EASY / NORMAL / HARD, the arrows, the hand, the
  menu and its highlights, the letters and figures, TOP 5 SCORES and the
  high score marker.
- Set in the original's letters: ENTER YOUR INITIALS, MOVES, NAME and
  CONGRATULATIONS!, which the game put together a letter at a time.
- Drawn again, to fit, in the original's style and colours: the title, the
  board's background, the high scores' background, the lights (20, 13 and 10
  pixels, from 24, 16 and 12) and a small hand for the two bigger boards.

The splash (Splash_*.png) is Regicide's and is not touched here.

The PNGs are indexed in the game's palette (scripts/palette.py), index 15 clear.
"""

import argparse
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from palette import CLEAR, PAL  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "src" / "images"
ART = ROOT / "art"

# Palette indices by name (scripts/palette.py).
BLACK, NAVY, BURGUNDY, BEAM, AMBER, DKGREY, LTGREY, PAPER, RED, ORANGE, YELLOW, TAN, BLUE, WHITE, PINK = range(15)

SCREEN = 128


# --- pictures as lists of rows of palette indices ----------------------------

def blank(w, h, c=CLEAR):
    return [[c] * w for _ in range(h)]


def paste(dst, src, x, y):
    """src over dst at x, y; clear pixels let dst show."""
    for yy, row in enumerate(src):
        for xx, c in enumerate(row):
            if c != CLEAR and 0 <= y + yy < len(dst) and 0 <= x + xx < len(dst[0]):
                dst[y + yy][x + xx] = c


def fill(dst, x, y, w, h, c):
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            dst[yy][xx] = c


def load(rel, clear=()):
    """A Pokitto PNG as game palette indices. Colours in `clear` become see-through."""
    im = Image.open(SRC / rel).convert("RGBA")
    out = blank(*im.size)
    for y in range(im.height):
        for x in range(im.width):
            p = im.getpixel((x, y))
            if p[3] >= 128:
                c = min(range(15), key=lambda i: sum((a - b) ** 2 for a, b in zip(p[:3], PAL[i])))
                out[y][x] = CLEAR if c in clear else c
    return out


# --- the original's letters --------------------------------------------------

FONT = (["Underscore"] + [chr(65 + i) for i in range(26)] + [str(i) for i in range(10)] + ["Dot", "Space"])
CHAR_WIDTH = 8


def char(ch):
    return load(f"highscore/Char_{'Ex' if ch == '!' else ch}.png", clear=(BLACK,))


def text(dst, x, y, s, spacing=10):
    for ch in s:
        if ch == " ":
            x += 5
            continue
        paste(dst, char(ch), x, y)
        x += spacing


def font():
    """A sheet of 39 frames, 8 x 8: _ A ... Z 0 ... 9 . and a space (Images::HS_Font's order)."""
    out = blank(len(FONT) * CHAR_WIDTH, 8)
    for i, name in enumerate(FONT):
        if name != "Space":                 # its PNG is black, with specks that are nearly so
            paste(out, char(name), i * CHAR_WIDTH, 0)
    return out


def enter_initials():
    out = blank(94, 22)
    text(out, 0, 0, "ENTER YOUR")
    text(out, 7, 14, "INITIALS")
    return out


# --- panels ------------------------------------------------------------------

def panel(dst, x, y, w, h, shade=3):
    """The original's panel, black in a paper and tan edge, on a dark grey base."""
    fill(dst, x, y, w, h, BLACK)
    fill(dst, x + 1, y + 1, w - 1, 1, TAN)
    fill(dst, x + w - 1, y + 1, 1, h - shade - 1, TAN)
    fill(dst, x + 1, y + h - shade - 1, w - 1, 1, TAN)
    fill(dst, x, y, w, 1, PAPER)
    fill(dst, x, y, 1, h - shade, PAPER)
    fill(dst, x, y + h - shade, w, shade, DKGREY)


def background():
    """The board's panel (lights go in the 110 x 109 at (9, 3)) and the box for the moves."""
    out = blank(SCREEN, SCREEN, NAVY)
    panel(out, 8, 1, 112, 114, 2)
    # The moves: rounded, paper outside, dark grey under it.
    x, y, w, h = 28, 116, 72, 11
    fill(out, x, y + 2, w, h - 2, DKGREY)
    fill(out, x + 2, y + h, w - 4, 1, DKGREY)
    fill(out, x + 1, y, w - 2, h, PAPER)
    fill(out, x, y + 1, w, h - 2, PAPER)
    fill(out, x + 1, y + 1, w - 2, h - 2, BLACK)
    for cx, cy in ((x + 1, y + 1), (x + w - 2, y + 1), (x + 1, y + h - 2), (x + w - 2, y + h - 2)):
        out[cy][cx] = TAN
    return out


def band(dst, y, h):
    """The high scores' bands: the same edges, right across the screen."""
    fill(dst, 0, y, SCREEN, h, BLACK)
    fill(dst, 0, y, SCREEN, 1, PAPER)
    fill(dst, 0, y + 1, SCREEN, 1, LTGREY)
    fill(dst, 0, y + h - 3, SCREEN, 1, LTGREY)
    fill(dst, 0, y + h - 2, SCREEN, 2, DKGREY)


def high_score():
    out = blank(SCREEN, SCREEN, NAVY)
    band(out, 4, 36)
    band(out, 46, 78)
    text(out, 11, 51, "MOVES")
    text(out, 77, 51, "NAME")
    return out


def congratulations():
    out = blank(SCREEN, 30, NAVY)
    band(out, 1, 28)
    x = 2
    for ch in "CONGRATULATIONS!":
        paste(out, char(ch), x, 10)
        x += 8
    return out


# --- the lights and the hands ------------------------------------------------

def tile(size, edge, up):
    """A light: on, it stands on a dark grey edge; off, it is pushed down by as much."""
    out = blank(size, size, PAPER if up else DKGREY)
    if up:
        fill(out, 0, size - edge, size, edge, DKGREY)
    else:
        fill(out, 0, 0, size, edge, BLACK)
    return out


HAND_SMALL = [
    "..WWWW.......",
    ".WWKKWW......",
    ".WKWWKW......",
    ".WKWWKW......",
    ".WKWWKWWW....",
    ".WKWWKKKWWW..",
    "WWKWWKWKKKWW.",
    "WKKWWKWKWKKWW",
    "WKTWWWWKWKWKW",
    "WKWTWWWWWWWKW",
    "WWKWWWWWWWWKW",
    ".WKWWTWTWTTKW",
    ".WWKWTWTWTKWW",
    "..WKWWWWWTKW.",
    "..WKKKKKKKKW.",
    "..WWWWWWWWWW.",
]


def hand_small():
    key = {".": CLEAR, "W": PAPER, "K": BLACK, "T": TAN}
    return [[key[ch] for ch in row] for row in HAND_SMALL]


# --- the title ---------------------------------------------------------------
#
# The original's (Title_Background_Full.png, 159 wide), drawn again 110 wide:
# LIGHTS over five lights, OUT on its side, a spotlight's beam and its pool.
# The beam is laid over the logo: what it covers is drawn in the lit colours.

LETTERS = {     # 25 tall, on a 6-pixel stem
    "L": ["XXXXXX......"] * 19 + ["XXXXXXXXXXXX"] * 6,
    "I": ["XXXXXX"] * 25,
    "H": ["XXXXXX...XXXXXX"] * 9 + ["XXXXXXXXXXXXXXX"] * 6 + ["XXXXXX...XXXXXX"] * 10,
    "T": ["XXXXXXXXXXXXXXXX"] * 6 + [".....XXXXXX....."] * 19,
    "G": ["...XXXXXXXXX...",
          "..XXXXXXXXXXX..",
          ".XXXXXXXXXXXXX.",
          ".XXXXXXXXXXXXX.",
          "XXXXXXXXXXXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX.........",
          "XXXXXX.........",
          "XXXXXX.........",
          "XXXXXX.XXXXXXXX",
          "XXXXXX.XXXXXXXX",
          "XXXXXX.XXXXXXXX",
          "XXXXXX.XXXXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXX",
          "..XXXXXXXX.XXXX",
          "...XXXXXX..XXXX"],
    "S": ["...XXXXXXXXX...",
          "..XXXXXXXXXXX..",
          ".XXXXXXXXXXXXX.",
          ".XXXXXXXXXXXXX.",
          "XXXXXXXXXXXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXXX........",
          "XXXXXXXXXX.....",
          "XXXXXXXXXXXX...",
          ".XXXXXXXXXXXX..",
          "..XXXXXXXXXXXX.",
          "...XXXXXXXXXXXX",
          ".....XXXXXXXXXX",
          "........XXXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXX...XXXXXX",
          "XXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXX.",
          ".XXXXXXXXXXXXX.",
          "..XXXXXXXXXXX..",
          "...XXXXXXXXX..."],
}

# OUT, turned a quarter clockwise: 28 wide, 15 tall each.
OUT = {
    "O": ["...XXXXXXXXXXXXXXXXXXXXXX...",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXX.",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXX."]
         + ["XXXXXXXXXXXXXXXXXXXXXXXXXXXX"] * 3
         + ["XXXXXX................XXXXXX"] * 3
         + ["XXXXXXXXXXXXXXXXXXXXXXXXXXXX"] * 3
         + [".XXXXXXXXXXXXXXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXXXXXXXXXXXXXX.",
            "...XXXXXXXXXXXXXXXXXXXXXX..."],
    "U": ["...XXXXXXXXXXXXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXXX"]
         + ["XXXXXXXXXXXXXXXXXXXXXXXXXXXX"] * 3
         + ["XXXXXX......................"] * 3
         + ["XXXXXXXXXXXXXXXXXXXXXXXXXXXX"] * 3
         + [".XXXXXXXXXXXXXXXXXXXXXXXXXXX",
            ".XXXXXXXXXXXXXXXXXXXXXXXXXXX",
            "...XXXXXXXXXXXXXXXXXXXXXXXXX"],
    "T": ["......................XXXXXX"] * 4
         + ["XXXXXXXXXXXXXXXXXXXXXXXXXXXX"] * 7
         + ["......................XXXXXX"] * 4,
}

TITLE_LIT = {BLACK: DKGREY, LTGREY: PAPER, DKGREY: LTGREY, RED: ORANGE, BURGUNDY: AMBER}


def title():
    W, H = SCREEN, 112
    logo = blank(W, H)

    def shape(rows, x, y, face, shadow):
        mask = {(x + xx, y + yy) for yy, row in enumerate(rows) for xx, b in enumerate(row) if b == "X"}
        for mx, my in mask:
            for d in (1, 2):
                if (mx, my + d) not in mask:
                    logo[my + d][mx] = shadow
        for mx, my in mask:
            logo[my][mx] = face

    # LIGHTS, 110 wide with even gaps.
    left, right = 9, 119
    widths = [len(LETTERS[c][0]) for c in "LIGHTS"]
    spare = right - left - sum(widths)
    x = left
    for i, c in enumerate("LIGHTS"):
        shape(LETTERS[c], x, 14, LTGREY, DKGREY)
        x += widths[i] + spare // 5 + (1 if i < spare % 5 else 0)

    # The lights: 23 square, 4 apart. The last of the first row is off.
    S, GAP, TOP = 23, 3, 46
    for col, row, on in ((0, 0, True), (1, 0, True), (2, 0, False), (1, 1, True), (2, 1, True)):
        tx, ty = left + col * (S + GAP), TOP + row * (S + GAP)
        fill(logo, tx, ty, S, S, LTGREY if on else DKGREY)
        fill(logo, tx, ty + S - 3 if on else ty, S, 3, DKGREY if on else BLACK)

    for i, c in enumerate("OUT"):
        shape(OUT[c], right - 28, TOP + i * 19, RED, BURGUNDY)

    # The beam, from the top of the screen to the pool at the bottom.
    cx, cy, rx, ry = 64, 97, 57, 13
    out = blank(W, H, BLACK)
    for y in range(H):
        half = 16 + (rx - 16) * y / cy
        for xx in range(W):
            dx = abs(xx + 0.5 - cx)
            pool = (dx / rx) ** 2 + ((y + 0.5 - cy) / ry) ** 2 <= 1
            lit = pool or (y < cy and dx <= half)
            c = logo[y][xx]
            if c == CLEAR:
                out[y][xx] = YELLOW if pool else BEAM if lit else BLACK
            else:
                out[y][xx] = TITLE_LIT[c] if lit else c
    return out


PICTURES = {
    "Title": title,
    "LevelText_Easy": lambda: load("LevelText_00.png", clear=(BLACK,)),
    "LevelText_Normal": lambda: load("LevelText_01.png", clear=(BLACK,)),
    "LevelText_Hard": lambda: load("LevelText_02.png", clear=(BLACK,)),
    "Arrow_Up": lambda: load("Arrow_Up.png", clear=(BLACK,)),
    "Arrow_Up_Dark": lambda: load("Arrow_Up_Dark.png", clear=(BLACK,)),
    "Arrow_Down": lambda: load("Arrow_Down.png", clear=(BLACK,)),
    "Arrow_Down_Dark": lambda: load("Arrow_Down_Dark.png", clear=(BLACK,)),
    "Background": background,
    "Tile_Easy_Off": lambda: tile(20, 3, False),
    "Tile_Easy_On": lambda: tile(20, 3, True),
    "Tile_Normal_Off": lambda: tile(13, 2, False),
    "Tile_Normal_On": lambda: tile(13, 2, True),
    "Tile_Hard_Off": lambda: tile(10, 2, False),
    "Tile_Hard_On": lambda: tile(10, 2, True),
    "Hand": lambda: load("Hand_Vert.png", clear=(PINK,)),
    "Hand_Small": hand_small,
    "Menu": lambda: load("background/Menu.png"),
    "Menu_NewGame": lambda: load("background/Menu_00.png"),
    "Menu_Reset": lambda: load("background/Menu_01.png"),
    "Menu_MainMenu": lambda: load("background/Menu_02.png"),
    "Congratulations": congratulations,
    "HighScore": high_score,
    "HighScore_Marker": lambda: load("highscore/HS_Highlight.png", clear=(BLACK,)),
    "Top5Scores": lambda: load("highscore/Top5Scores.png", clear=(BLACK,)),
    "EnterInitials": enter_initials,
    "Font": font,
}


def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    im.putpalette([v for c in PAL for v in c])
    im.putdata([c for row in px for c in row])
    im.save(ART / f"{name}.png", transparency=CLEAR)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="only these (art/<name>.png)")
    ap.add_argument("--force", action="store_true", help="overwrite PNGs already in art/")
    a = ap.parse_args()
    ART.mkdir(exist_ok=True)
    for n in a.names:
        if n not in PICTURES:
            sys.exit(f"no picture called {n}: " + ", ".join(sorted(PICTURES)))
    made = []
    for name, make in PICTURES.items():
        if a.names and name not in a.names:
            continue
        if (ART / f"{name}.png").exists() and not (a.force or name in a.names):
            continue
        save(name, make())
        made.append(name)
    print("made: " + (", ".join(made) if made else "nothing (art/ has them all: --force or name them)"))


if __name__ == "__main__":
    main()
