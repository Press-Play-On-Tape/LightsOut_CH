"""Lights Out's colours: the one place they are defined for the scripts.

The game's palette, PAL, is the Pokitto original's: the PICO-8 colours it
loaded (palettePico), each made exact in RGB444, the 12-bit colour the CHGame
screen shows (every channel a multiple of 17), so a colour picked from the
swatches (art/palette/LightsOut.clr) is the colour on the screen.

The slots the original never drew hold the colours its PNGs were painted in
but the Pokitto had to round off: the spotlight's beam, the tan edge of the
panels, the shadow of the lit OUT and the white of the letters. 15 is "clear"
here: the sprites never draw it.

If you change PAL, change Palettes::Game in src/utils/Palettes.h to match,
then run:

    python3 scripts/make_art.py         (the sprites)
    python3 scripts/make_swatches.py    (the swatch files)
"""

# (name, (r, g, b)), by palette index.
GAME = [
    ("black",       (0x00, 0x00, 0x00)),    #  0
    ("navy",        (0x22, 0x33, 0x55)),    #  1  the background
    ("burgundy",    (0x77, 0x22, 0x55)),    #  2  the menu's highlight, OUT's shadow
    ("beam",        (0x77, 0x66, 0x11)),    #  3  the spotlight's beam
    ("amber",       (0xBB, 0x77, 0x44)),    #  4  OUT's shadow in the beam
    ("dark grey",   (0x66, 0x55, 0x55)),    #  5  a light that is off, shadows
    ("light grey",  (0xBB, 0xBB, 0xCC)),    #  6
    ("paper",       (0xFF, 0xEE, 0xEE)),    #  7  a light that is on
    ("red",         (0xFF, 0x00, 0x55)),    #  8  OUT
    ("orange",      (0xFF, 0xAA, 0x00)),    #  9  OUT in the beam
    ("yellow",      (0xFF, 0xEE, 0x22)),    # 10  the pool of light
    ("tan",         (0xCC, 0xAA, 0x99)),    # 11  the panels' inner edge
    ("blue",        (0x22, 0xAA, 0xFF)),    # 12  (spare)
    ("white",       (0xFF, 0xFF, 0xFF)),    # 13  the letters and figures
    ("pink",        (0xFF, 0x77, 0xAA)),    # 14  (spare)
    ("clear",       (0xFF, 0x00, 0xFF)),    # 15  see-through: never drawn
]

# The splash screen's own colours (Press Play On Tape's splash, Regicide's),
# loaded while it shows: Palettes::Splash.
SPLASH = [
    ("black",       (0, 0, 0)),
    ("white",       (255, 255, 255)),
    ("blue",        (0, 0, 255)),
    ("light blue",  (37, 155, 255)),
    ("red",         (251, 0, 61)),
    ("orange",      (253, 146, 9)),
    ("yellow",      (255, 255, 10)),
    ("dark green",  (15, 119, 64)),
] + [("", (0, 0, 0))] * 7 + [("clear", (255, 0, 255))]

PAL = [c for _, c in GAME]
SPLASH_PAL = [c for _, c in SPLASH]

CLEAR = 15
