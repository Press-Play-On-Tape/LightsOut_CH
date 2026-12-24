#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (src/images/ of the
Pokitto project, in original/ here or in LightsOut_Pokitto beside this folder).

    python3 scripts/convert_pokitto_art.py               (from anywhere)
    python3 scripts/convert_pokitto_art.py --force       (redo every PNG)
    python3 scripts/convert_pokitto_art.py Title Font    (redo just these)

This is a one-off: it is the starting point for hand editing. A PNG already
in art/ is left alone unless it is named or --force is given, so edits are
never lost by running it again. scripts/make_art.py turns art/ into the
game's sprites.

The Pokitto drew on 220 x 176; CHGame has 128 x 128. Nothing is scaled:

- Copied pixel for pixel: EASY / NORMAL / HARD (on tiles a row taller), the arrows, the hand and
  the high score marker.
- Set in the original's letters: CONGRATULATIONS!, which the game put
  together a letter at a time.
- Drawn again, to fit, in the original's style: the title, the high scores'
  background and a small hand for the two bigger boards.
- New: the letters of the menu and the scores (GLYPHS), the lights, as keys
  with a star and a lamp (19, 13 and 10 pixels, from the original's plain 24,
  16 and 12), and the tray they sit in.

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
SRC = next((p for p in (ROOT / "original", ROOT.parent / "LightsOut_Pokitto") if p.exists()), ROOT) / "src" / "images"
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


# --- the letters --------------------------------------------------------------

# The menu's and the scores': capitals 6 high, on 2-pixel stems, rounded like
# the keys. Each is its six rows.
GLYPHS = {
    'A': '.XXX. XX.XX XX.XX XXXXX XX.XX XX.XX',
    'B': 'XXXX. XX.XX XXXX. XX.XX XX.XX XXXX.',
    'C': '.XXXX XX... XX... XX... XX... .XXXX',
    'D': 'XXXX. XX.XX XX.XX XX.XX XX.XX XXXX.',
    'E': 'XXXXX XX... XXXX. XX... XX... XXXXX',
    'F': 'XXXXX XX... XXXX. XX... XX... XX...',
    'G': '.XXXX XX... XX... XX.XX XX.XX .XXXX',
    'H': 'XX.XX XX.XX XXXXX XX.XX XX.XX XX.XX',
    'I': 'XXXX .XX. .XX. .XX. .XX. XXXX',
    'J': '...XX ...XX ...XX ...XX XX.XX .XXX.',
    'K': 'XX.XX XX.XX XXXX. XXXX. XX.XX XX.XX',
    'L': 'XX... XX... XX... XX... XX... XXXXX',
    'M': 'XX...XX XXX.XXX XXXXXXX XX.X.XX XX...XX XX...XX',
    'N': 'XX..XX XXX.XX XXXXXX XX.XXX XX..XX XX..XX',
    'O': '.XXXX. XX..XX XX..XX XX..XX XX..XX .XXXX.',
    'P': 'XXXX. XX.XX XX.XX XXXX. XX... XX...',
    'Q': '.XXXX. XX..XX XX..XX XX..XX XX.XX. .XX.XX',
    'R': 'XXXX. XX.XX XX.XX XXXX. XX.XX XX.XX',
    'S': '.XXXX XX... .XXX. ...XX ...XX XXXX.',
    'T': 'XXXXXX ..XX.. ..XX.. ..XX.. ..XX.. ..XX..',
    'U': 'XX.XX XX.XX XX.XX XX.XX XX.XX .XXX.',
    'V': 'XX.XX XX.XX XX.XX XX.XX .XXX. ..X..',
    'W': 'XX...XX XX...XX XX.X.XX XXXXXXX XXX.XXX XX...XX',
    'X': 'XX.XX XX.XX .XXX. .XXX. XX.XX XX.XX',
    'Y': 'XX..XX XX..XX .XXXX. ..XX.. ..XX.. ..XX..',
    'Z': 'XXXXX ...XX ..XX. .XX.. XX... XXXXX',
    '0': '.XXX. XX.XX XX.XX XX.XX XX.XX .XXX.',
    '1': '.XX. XXX. .XX. .XX. .XX. XXXX',
    '2': 'XXXX. ...XX ..XX. .XX.. XX... XXXXX',
    '3': 'XXXX. ...XX .XXX. ...XX ...XX XXXX.',
    '4': 'XX.XX XX.XX XX.XX XXXXX ...XX ...XX',
    '5': 'XXXXX XX... XXXX. ...XX ...XX XXXX.',
    '6': '.XXX. XX... XXXX. XX.XX XX.XX .XXX.',
    '7': 'XXXXX ...XX ..XX. ..XX. .XX.. .XX..',
    '8': '.XXX. XX.XX .XXX. XX.XX XX.XX .XXX.',
    '9': '.XXX. XX.XX XX.XX .XXXX ...XX .XXX.',
    '_': '..... ..... ..... ..... ..... XXXXX',
    '.': '.. .. .. .. XX XX',
    ' ': '... ... ... ... ... ...',
}

FONT = "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. "
CHAR_WIDTH = 8


def text(dst, x, y, s, c=WHITE, shadow=NAVY):
    """Letters a pixel apart, with a shadow under them (None: without). Returns where they end."""
    for ch in s:
        rows = GLYPHS[ch].split()
        for colour, down in ((shadow, 1), (c, 0)):
            if colour is None:
                continue
            for yy, row in enumerate(rows):
                for xx, b in enumerate(row):
                    if b == "X":
                        dst[y + yy + down][x + xx] = colour
        x += len(rows[0]) + 1
    return x - 1


def width(s):
    return sum(len(GLYPHS[ch].split()[0]) + 1 for ch in s) - 1


def font():
    """A sheet of 39 frames, 8 x 8: _ A ... Z 0 ... 9 . and a space, each centred in its frame."""
    out = blank(len(FONT) * CHAR_WIDTH, 8)
    for i, ch in enumerate(FONT):
        text(out, i * CHAR_WIDTH + (CHAR_WIDTH - width(ch)) // 2, 0, ch)
    return out


def top5():
    out = blank(width("TOP 5 SCORES"), 7)
    text(out, 0, 0, "TOP 5 SCORES", RED, BURGUNDY)
    return out


def enter_initials():
    out = blank(width("ENTER YOUR"), 18)
    text(out, 0, 0, "ENTER YOUR")
    text(out, (len(out[0]) - width("INITIALS")) // 2, 11, "INITIALS")
    return out


def big_char(ch):
    """The original's letters, for CONGRATULATIONS!"""
    return load(f"highscore/Char_{'Ex' if ch == '!' else ch}.png", clear=(BLACK,))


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


def rounded(dst, x, y, w, h, insets, c):
    """A filled box, its corner rows drawn in by `insets`."""
    for yy in range(h):
        i = min(yy, h - 1 - yy)
        n = insets[i] if i < len(insets) else 0
        fill(dst, x + n, y + yy, w - 2 * n, 1, c)


def background():
    """The tray the keys sit in (they go in the 112 x 110 at (8, 1)) and the box for the moves."""
    out = blank(SCREEN, SCREEN, NAVY)
    corner = (5, 3, 2, 1, 1)
    rounded(out, 8, 5, 112, 110, corner, DKGREY)        # its side
    rounded(out, 8, 1, 112, 110, corner, PAPER)         # its rim, lit from above
    rounded(out, 9, 2, 111, 109, corner, TAN)
    rounded(out, 9, 2, 110, 108, corner, BLACK)
    rounded(out, 30, 117, 68, 11, (3, 2, 1), DKGREY)
    rounded(out, 30, 116, 68, 11, (3, 2, 1), PAPER)
    rounded(out, 31, 117, 66, 9, (2, 1), BLACK)
    text(out, 37, 118, "MOVES", LTGREY)                 # the game adds the figures at x = 73
    return out


MENU = ("NEW GAME", "RESET", "HINT", "MAIN MENU")


def menu_option(name):
    """A line of the menu, chosen: 64 x 12."""
    out = blank(64, 12, BURGUNDY)
    text(out, 4, 3, name, WHITE, None)
    return out


def menu():
    out = blank(72, 61, BLACK)
    panel(out, 1, 1, 70, 59)
    for i, name in enumerate(MENU):
        text(out, 8, 7 + 12 * i, name, LTGREY, None)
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
    text(out, 36 - width("MOVES") // 2, 52, "MOVES", LTGREY)
    text(out, 95 - width("NAME") // 2, 52, "NAME", LTGREY)
    return out


def congratulations():
    out = blank(SCREEN, 30, NAVY)
    band(out, 1, 28)
    x = 2
    for ch in "CONGRATULATIONS!":
        paste(out, big_char(ch), x, 10)
        x += 8
    return out


# --- the lights and the hands ------------------------------------------------

STARS = {23: ["....X....", "....X....", "...XXX...", "..XXXXX..", "XXXXXXXXX", "..XXXXX..", "...XXX...", "....X....", "....X...."],
         19: ["...X...", "...X...", "..XXX..", "XXXXXXX", "..XXX..", "...X...", "...X..."],
         13: ["..X..", "..X..", "XXXXX", "..X..", "..X.."],
         10: [".X.", "XXX", ".X."]}


def tile(size, edge, up):
    """A key with a lamp in it: rounded, standing on its edge. Lit, it has a
    star; the lamp's dot is under it. The game flashes a lit one's white."""
    out = blank(size, size)
    corner = (2, 1) if size > 12 else (1,)
    h = size - edge
    rounded(out, 0, edge, size, h, corner, LTGREY if up else NAVY)
    rounded(out, 0, 0, size, h, corner, WHITE if up else DKGREY)
    star = STARS[size]
    top = (h - len(star)) // 2 - (1 if size > 12 else 0)
    if up:
        for y, row in enumerate(star):
            for x, b in enumerate(row):
                if b == "X":
                    out[top + y][(size - len(row)) // 2 + x] = ORANGE
    if size > 12:
        out[h - 2][size // 2] = ORANGE if up else NAVY
        if size > 16:
            out[h - 3][size // 2] = out[h - 2][size // 2]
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

def block(x, y, w, h, corner=()):
    """The pixels of a block: `corner` is what each row in from the top and bottom loses at its ends."""
    out = set()
    for yy in range(h):
        i = min(yy, h - 1 - yy)
        cut = corner[i] if i < len(corner) else 0
        out |= {(x + xx, y + yy) for xx in range(cut, w - cut)}
    return out


def lights_letters():
    """L I G H T S, after OUT: as tall, with its curves: 28,
    on 7-pixel stems 4 apart. Each is (its width, its pixels)."""
    curve = (3, 1, 1)
    g = block(0, 0, 18, 28, curve) - block(7, 6, 4, 16) - block(11, 8, 7, 4) | block(10, 12, 8, 6)
    s = {(x, y) for x, y in block(0, 0, 18, 17, curve) if y < 11 or x < 9} - block(7, 6, 4, 5) - block(11, 7, 7, 4)
    s |= {(x, y) for x, y in block(0, 11, 18, 17, curve) if y >= 17 or x >= 9} - block(7, 17, 4, 5) - block(0, 17, 7, 4)
    return {
        "L": (15, block(0, 0, 7, 28) | block(0, 22, 15, 6)),
        "I": (7, block(0, 0, 7, 28)),
        "G": (18, g),
        "H": (18, block(0, 0, 7, 28) | block(11, 0, 7, 28) | block(7, 11, 4, 6)),
        "T": (17, block(0, 0, 17, 6) | block(5, 0, 7, 28)),
        "S": (18, s),
    }


# OUT, turned a quarter clockwise: 28 wide, 15 tall each. The tops of the U
# (on the right) and the foot of the T (on the left) are rounded.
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
    "U": ["...XXXXXXXXXXXXXXXXXXXXXXX..",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXX.",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXXX",
          "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
          "XXXXXXXXXXXXXXXXXXXXXXXXXXX.",
          "XXXXXXXXXXXXXXXXXXXXXXXXXX..",
          "XXXXXX......................",
          "XXXXXX......................",
          "XXXXXX......................",
          "XXXXXXXXXXXXXXXXXXXXXXXXXX..",
          "XXXXXXXXXXXXXXXXXXXXXXXXXXX.",
          "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXX.",
          "...XXXXXXXXXXXXXXXXXXXXXXX.."],
    "T": ["......................XXXXXX",
          "......................XXXXXX",
          "......................XXXXXX",
          "......................XXXXXX",
          "..XXXXXXXXXXXXXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXXX",
          "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
          "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
          "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
          ".XXXXXXXXXXXXXXXXXXXXXXXXXXX",
          "..XXXXXXXXXXXXXXXXXXXXXXXXXX",
          "......................XXXXXX",
          "......................XXXXXX",
          "......................XXXXXX",
          "......................XXXXXX"],
}

TITLE_LIT = {BLACK: DKGREY, LTGREY: PAPER, DKGREY: LTGREY, RED: ORANGE, BURGUNDY: AMBER}
TILE_UNLIT = {WHITE: LTGREY, LTGREY: DKGREY, ORANGE: AMBER}      # the tiles, out of the beam


def title():
    W, H = SCREEN, 112
    logo = blank(W, H)

    def shape(pixels, x, y, face, shadow):
        mask = {(x + xx, y + yy) for xx, yy in pixels}
        for mx, my in mask:
            for d in (1, 2):
                if (mx, my + d) not in mask:
                    logo[my + d][mx] = shadow
        for mx, my in mask:
            logo[my][mx] = face

    # LIGHTS, 110 wide with even gaps.
    left, right = 9, 119
    letters = lights_letters()
    widths = [letters[c][0] for c in "LIGHTS"]
    spare = right - left - sum(widths)
    x = left
    for i, c in enumerate("LIGHTS"):
        shape(letters[c][1], x, 11, LTGREY, DKGREY)
        x += widths[i] + spare // 5 + (1 if i < spare % 5 else 0)

    # The lights: the game's, 23 square, 3 apart. The last of the first row is off.
    tiles = blank(W, H)
    S, GAP, TOP = 23, 3, 46
    for col, row, on in ((0, 0, True), (1, 0, True), (2, 0, False), (1, 1, True), (2, 1, True)):
        tx, ty = left + col * (S + GAP), TOP + row * (S + GAP)
        paste(tiles, tile(S, 3, on), tx, ty)

    for i, c in enumerate("OUT"):
        pixels = {(xx, yy) for yy, row in enumerate(OUT[c]) for xx, b in enumerate(row) if b == "X"}
        shape(pixels, right - 28, TOP + i * 19, RED, BURGUNDY)

    # The beam, from the top of the screen to the pool at the bottom.
    cx, cy, rx, ry = 64, 97, 57, 13
    out = blank(W, H, BLACK)
    for y in range(H):
        half = 16 + (rx - 16) * y / cy
        for xx in range(W):
            dx = abs(xx + 0.5 - cx)
            pool = (dx / rx) ** 2 + ((y + 0.5 - cy) / ry) ** 2 <= 1
            lit = pool or (y < cy and dx <= half)
            c, t = logo[y][xx], tiles[y][xx]
            if t != CLEAR:
                out[y][xx] = t if lit else TILE_UNLIT.get(t, t)
            elif c == CLEAR:
                out[y][xx] = YELLOW if pool else BEAM if lit else BLACK
            else:
                out[y][xx] = TITLE_LIT[c] if lit else c
    return out


def level_text(rel):
    """EASY / NORMAL / HARD, a row taller than the original's: as much tile above the letters as below."""
    rows = load(rel, clear=(BLACK,))
    return [list(rows[0])] + rows


def level_scores():
    """SCORES, after HARD on the title: tiles from the level names, and a C to go with them."""
    easy, normal = level_text("LevelText_00.png"), level_text("LevelText_01.png")
    out = blank(82, len(easy))
    for i, (src, x) in enumerate(((easy, 42), (normal, 14), (normal, 14), (normal, 28), (easy, 14), (easy, 42))):
        paste(out, [row[x:x + 12] for row in src], i * 14, 0)
    for y in (4, 5, 6):                                 # the first O, opened: C
        fill(out, 14 + 5, y, 5, 1, PAPER)
    return out


def arrow_side(right, c):
    """The arrows either side of the level on the high scores: the title's, on their sides."""
    out = blank(3, 5)
    for y, n in enumerate((1, 2, 3, 2, 1)):
        fill(out, 0 if right else 3 - n, y, n, 1, c)
    return out


PICTURES = {
    "Title": title,
    "LevelText_Easy": lambda: level_text("LevelText_00.png"),
    "LevelText_Normal": lambda: level_text("LevelText_01.png"),
    "LevelText_Hard": lambda: level_text("LevelText_02.png"),
    "LevelText_Scores": level_scores,
    "Arrow_Left": lambda: arrow_side(False, LTGREY),
    "Arrow_Left_Dark": lambda: arrow_side(False, DKGREY),
    "Arrow_Right": lambda: arrow_side(True, LTGREY),
    "Arrow_Right_Dark": lambda: arrow_side(True, DKGREY),
    "Arrow_Up": lambda: load("Arrow_Up.png", clear=(BLACK,)),
    "Arrow_Up_Dark": lambda: load("Arrow_Up_Dark.png", clear=(BLACK,)),
    "Arrow_Down": lambda: load("Arrow_Down.png", clear=(BLACK,)),
    "Arrow_Down_Dark": lambda: load("Arrow_Down_Dark.png", clear=(BLACK,)),
    "Background": background,
    "Tile_Easy_Off": lambda: tile(19, 3, False),
    "Tile_Easy_On": lambda: tile(19, 3, True),
    "Tile_Normal_Off": lambda: tile(13, 2, False),
    "Tile_Normal_On": lambda: tile(13, 2, True),
    "Tile_Hard_Off": lambda: tile(10, 2, False),
    "Tile_Hard_On": lambda: tile(10, 2, True),
    "Hand": lambda: load("Hand_Vert.png", clear=(PINK,)),
    "Hand_Small": hand_small,
    "Menu": menu,
    "Menu_NewGame": lambda: menu_option("NEW GAME"),
    "Menu_Reset": lambda: menu_option("RESET"),
    "Menu_Hint": lambda: menu_option("HINT"),
    "Menu_MainMenu": lambda: menu_option("MAIN MENU"),
    "Congratulations": congratulations,
    "HighScore": high_score,
    "HighScore_Marker": lambda: load("highscore/HS_Highlight.png", clear=(BLACK,)),
    "Top5Scores": top5,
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
