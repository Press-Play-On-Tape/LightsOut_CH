#!/usr/bin/env python3
"""Builds src/images/Sprites.h and Sprites.cpp, LightsOut's art on CHGame.

    python3 scripts/make_art.py            (from anywhere)

Every sprite is a PNG in art/, named as the game names it (art/Title.png is
Images::Title), drawn at the size it appears on the screen. Edit them freely
and run this again.

- Colours: a PNG may be indexed in the game's palette (PAL in
  scripts/palette.py; index 15 = clear) or RGB(A). RGB(A) colours go to the
  nearest palette colour (after undoing the colour profile some Mac editors
  save with, which shifts them), and see-through pixels, or magenta
  (255, 0, 255), to clear.
- Sheets: the PNGs named in SHEETS below are rows of frames, left to right,
  each as wide as SHEETS says. A sheet gives Images::Name[] (its frames, in
  order), Images::Name_Frames (how many) and Name_Width and Name_Height (a
  frame's size). Any other PNG gives Images::Name, Name_Width and
  Name_Height. To add frames, make the PNG wider; to add a sheet, add it to
  SHEETS.
- The splash (art/Splash_*.png) is in the splash's own palette (SPLASH_PAL).

The splash's frames are picked in src/states/SplashScreenState.cpp.

art/sheet.png is a preview of every sprite, 4x.

Each sprite is in CHGame's span4 format (gfx_sprite4: w, h, then each row's
runs, colour 15 = clear).
"""

import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from palette import CLEAR, PAL, SPLASH_PAL  # noqa: E402,F401  (PAL is imported from here by the other scripts)

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OUT = ROOT / "src" / "images"
SHEET = "sheet.png"

SHEETS = {                      # name: the width of one frame
    "Font": 8,                  # the letters and figures: _ A ... Z 0 ... 9 . and a space
}


def palette_of(name):
    return SPLASH_PAL if name.startswith("Splash_") else PAL


def to_srgb(im):
    """RGBA, in sRGB: some editors save a PNG in a colour profile of their own
    (Preview's "Generic RGB"), which shifts every colour a little."""
    icc = im.info.get("icc_profile")
    rgba = im.convert("RGBA")
    if not icc:
        return rgba
    import io
    from PIL import ImageCms
    try:
        src = ImageCms.ImageCmsProfile(io.BytesIO(icc))
        rgb = ImageCms.profileToProfile(rgba.convert("RGB"), src, ImageCms.createProfile("sRGB"), outputMode="RGB")
    except Exception:
        return rgba
    rgb.putalpha(rgba.getchannel("A"))
    return rgb


def load_png(path, pal):
    im = Image.open(path)
    if im.mode == "P":
        p = im.getpalette() or []
        if len(p) >= 45 and [tuple(p[i * 3:i * 3 + 3]) for i in range(15)] == pal[:15]:
            return [[im.getpixel((x, y)) & 15 for x in range(im.width)] for y in range(im.height)]
    im = to_srgb(im)
    cache = {}

    def colour(p):
        if p not in cache:
            # The nearest of all 16, so a near-magenta (an editor's colour management
            # can turn #FF00FF into #FB00FF) is still clear.
            if p[3] < 128:
                cache[p] = CLEAR
            else:
                cache[p] = min(range(16), key=lambda i: sum((a - b) ** 2 for a, b in zip(p[:3], pal[i])))
        return cache[p]
    return [[colour(im.getpixel((x, y))) for x in range(im.width)] for y in range(im.height)]


def span4(pixels):
    """w, h, then per row: the number of runs, then each run as (length - 1) << 4 | colour."""
    h = len(pixels)
    w = len(pixels[0]) if h else 0
    out = [w, h]
    for row in pixels:
        row = list(row)
        while row and row[-1] == CLEAR:
            row.pop()
        runs = []
        i = 0
        while i < len(row):
            c = row[i]
            n = 1
            while i + n < len(row) and row[i + n] == c and n < 16:
                n += 1
            runs.append(((n - 1) << 4) | c)
            i += n
        out.append(len(runs))
        out += runs
    return out


def c_bytes(data, per_line=24):
    return "\n".join("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + per_line]) + ","
                     for i in range(0, len(data), per_line))


def frames_of(name, px):
    """A sheet's frames, left to right."""
    fw = SHEETS[name]
    w = len(px[0])
    if w % fw:
        sys.exit(f"art/{name}.png is {w} wide: not a whole number of {fw}-wide frames (SHEETS in make_art.py)")
    return [[row[i * fw:(i + 1) * fw] for row in px] for i in range(w // fw)]


def check_palettes():
    """PAL and SPLASH_PAL must be the game's own colours, Palettes:: in src/utils/Palettes.h."""
    import re
    src = (ROOT / "src" / "utils" / "Palettes.h").read_text()
    for name, pal in (("Game", PAL), ("Splash", SPLASH_PAL)):
        body = re.search(r"\b" + name + r"\[16\]\s*=\s*\{(.*?)\};", src, re.S).group(1)
        body = re.sub(r"//[^\n]*", "", body)
        game = [int(v, 16) for v in re.findall(r"0x([0-9A-Fa-f]{3})\b", body)]
        want = [((r * 15 + 127) // 255) << 8 | ((g * 15 + 127) // 255) << 4 | ((b * 15 + 127) // 255) for r, g, b in pal]
        if game != want:
            sys.exit(f"Palettes::{name} in src/utils/Palettes.h is not scripts/palette.py's colours: change them together\n"
                     f"  Palettes.h: {' '.join(f'{v:03X}' for v in game)}\n  palette.py: {' '.join(f'{v:03X}' for v in want)}")


def main():
    check_palettes()
    pngs = sorted(p for p in ART.glob("*.png") if p.name != SHEET)
    skipped = [p.name for p in pngs if not p.stem.isidentifier()]
    if skipped:
        print("skipped (not a C name): " + ", ".join(skipped))
    pngs = [p for p in pngs if p.stem.isidentifier()]
    if not pngs:
        sys.exit("no PNGs in art/")
    missing = [s for s in SHEETS if not (ART / f"{s}.png").exists()]
    if missing:
        sys.exit("SHEETS names PNGs that are not in art/: " + ", ".join(missing))

    # (C name, pixels, palette) for every sprite; sheets as their frames.
    sprites = []
    sheets = []
    for p in pngs:
        pal = palette_of(p.stem)
        px = load_png(p, pal)
        if p.stem in SHEETS:
            frames = frames_of(p.stem, px)
            sheets.append((p.stem, len(frames), len(frames[0][0]), len(frames[0])))
            sprites += [(f"{p.stem}_{i:02d}", f, pal, False) for i, f in enumerate(frames)]
        else:
            sprites.append((p.stem, px, pal, True))

    h = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", "#pragma once", "",
         "#include <stdint.h>", "", "namespace Images {", ""]
    cpp = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", '#include "Sprites.h"', "",
           "namespace Images {", ""]
    total = 0
    for name, px, _, single in sprites:
        data = span4(px)
        total += len(data)
        h.append(f"    extern const uint8_t {name}[];{' ' * max(1, 28 - len(name))}// {len(px[0])} x {len(px)}")
        if single:
            h.append(f"    constexpr uint8_t {name}_Width = {len(px[0])}, {name}_Height = {len(px)};")
        cpp.append(f"const uint8_t {name}[] = {{\n{c_bytes(data)}\n}};\n")
    if sheets:
        h += ["", "    // The sheets: their frames, in order (SHEETS in scripts/make_art.py).", ""]
    for name, n, fw, fh in sheets:
        h.append(f"    constexpr uint8_t {name}_Frames = {n}, {name}_Width = {fw}, {name}_Height = {fh};")
        h.append(f"    extern const uint8_t * const {name}[{name}_Frames];")
        cpp.append(f"const uint8_t * const {name}[{name}_Frames] = {{\n    "
                   + ", ".join(f"{name}_{i:02d}" for i in range(n)) + ",\n};\n")
        total += 4 * n
    h += ["", "}", ""]
    cpp += ["}", ""]

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "Sprites.h").write_text("\n".join(h))
    (OUT / "Sprites.cpp").write_text("\n".join(cpp))

    # A sheet of every sprite, 4x, on navy, to look at.
    x = y = rowh = 0
    W = 300
    place = []
    for name, px, pal, _ in sprites:
        w, hh = len(px[0]), len(px)
        if x + w > W:
            x, y, rowh = 0, y + rowh + 3, 0
        place.append((px, pal, x, y))
        x += w + 3
        rowh = max(rowh, hh)
    sheet = Image.new("RGB", (W, y + rowh), (40, 40, 90))
    for px, pal, ox, oy in place:
        for yy, row in enumerate(px):
            for xx, c in enumerate(row):
                if c != CLEAR:
                    sheet.putpixel((ox + xx, oy + yy), pal[c])
    sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save(ART / SHEET)
    print(f"{len(sprites)} sprites ({len(sheets)} sheets), {total} bytes. Preview: {(ART / SHEET).relative_to(ROOT)}")


if __name__ == "__main__":
    main()
