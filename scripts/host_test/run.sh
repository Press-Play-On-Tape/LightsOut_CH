#!/bin/sh
# Plays LightsOut on this computer (not the board): an autopilot through every
# screen, the menu and puzzles of all three levels, pressing the game's own buttons, and
# saves a frame of each step to scripts/host_test/shots/*.ppm (and .png, 2x,
# if python3 has Pillow).
#
#     sh scripts/host_test/run.sh          (from anywhere)
#
# inc/ stands in for the CHGame library, enough to see the layout.
set -e
cd "$(dirname "$0")"

clang++ -std=c++17 -O1 -g -fsanitize=undefined -fno-sanitize-recover=undefined -Wno-everything \
    -Iinc -I../.. main.cpp $(find ../../src -name '*.cpp') -o lightsout_host

rm -rf shots; mkdir -p shots
./lightsout_host shots

python3 -c "
import glob
from PIL import Image
for p in glob.glob('shots/*.ppm'): Image.open(p).resize((256, 256), Image.NEAREST).save(p[:-4] + '.png')
" 2>/dev/null || true
