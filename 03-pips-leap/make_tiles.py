#!/usr/bin/env python3
"""Generate tiles.chr: 512 original 8x8 placeholder tiles, 16 bytes each.
Only tiles 1-7 are used. Patterns are drawn from 8 strings of 8 chars:
' ' = colour 0 (transparent/backdrop), '1'/'2'/'3' = palette colours 1-3.
Tile 1 Pip (pebble with eyes), 2 spike, 3 beetle, 4 flag, 5 heart,
6 ground, 7 platform. Everything else is blank."""
PATTERNS = {
    1: ["  1111  ",
        " 111111 ",
        " 131131 ",
        " 111111 ",
        " 111111 ",
        "  1111  ",
        "  1111  ",
        "        "],
    2: ["   11   ",
        "   11   ",
        "  1111  ",
        "  1111  ",
        " 111111 ",
        " 111111 ",
        "11111111",
        "11111111"],
    3: ["  1111  ",
        " 111111 ",
        "13111131",
        " 111111 ",
        "  1111  ",
        " 11  11 ",
        " 11  11 ",
        "        "],
    4: [" 133333 ",
        " 133333 ",
        " 133333 ",
        " 1      ",
        " 1      ",
        " 1      ",
        " 1      ",
        " 111    "],
    5: [" 11  11 ",
        "11111111",
        "11111111",
        " 111111 ",
        "  1111  ",
        "   11   ",
        "        ",
        "        "],
    6: ["11111111",
        "22222222",
        "22222222",
        "22222222",
        "22222222",
        "22222222",
        "22222222",
        "22222222"],
    7: ["11111111",
        "33333333",
        "33333333",
        "33333333",
        "33333333",
        "33333333",
        "33333333",
        "33333333"],
}
out = bytearray(8192)
for tile, rows in PATTERNS.items():
    lo = bytearray(8)
    hi = bytearray(8)
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            v = int(ch) if ch != ' ' else 0
            bit = 1 << (7 - x)
            if v & 1:
                lo[y] |= bit
            if v & 2:
                hi[y] |= bit
    out[tile * 16:tile * 16 + 8] = lo
    out[tile * 16 + 8:tile * 16 + 16] = hi
open('tiles.chr', 'wb').write(out)
print("wrote tiles.chr, 8192 bytes, tiles 1-7 original placeholders")
