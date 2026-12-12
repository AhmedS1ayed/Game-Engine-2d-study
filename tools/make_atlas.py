#!/usr/bin/env python3
"""Generates the runtime textures:

- assets/textures/atlas.png: sixteen 16x16 frames in one row
- assets/textures/font.png: 8x8 glyph cells, 16 per row

Frame order and charset must match src/game/include/mario/game/sprite_frames.hpp.
Standard library only, so it runs anywhere Python 3 does.
"""

import pathlib
import struct
import zlib

FRAME = 16

PALETTE = {
    ".": (0, 0, 0, 0),
    "K": (0, 0, 0, 255),
    "R": (216, 40, 0, 255),
    "N": (136, 76, 0, 255),
    "S": (252, 188, 116, 255),
    "Y": (252, 216, 0, 255),
    "G": (200, 76, 12, 255),
    "L": (252, 188, 176, 255),
    "D": (80, 24, 0, 255),
    "O": (228, 92, 16, 255),
    "Q": (252, 160, 68, 255),
    "W": (252, 252, 252, 255),
    "E": (128, 208, 16, 255),
    "M": (172, 80, 36, 255),
    "T": (240, 208, 176, 255),
}

GROUND = [
    "LGGGGGGGGDLGGGGL",
    "GLGGGGGGGDGLGGGD",
    "GGLGGGGGGDGGLLGD",
    "GGGLGGGGGDGGGGLD",
    "GGGGLLLLLDGGGGGD",
    "GGGGLDDDDDGGGGGD",
    "GGGGLDGGGGLLLLLD",
    "GGGGLDGGGGGGGGGD",
    "GGGGLDGGGGGGGGGD",
    "GGGGLDGGGGGGGGGD",
    "LLLLDLGGGGGGGGGD",
    "GGGGDLGGGGGGGGGD",
    "GGGGDLGGGGGGGGGD",
    "GGGGDLGGGGGGGGDD",
    "GGGGDLGGGGGGGDDD",
    "DDDDDDDDDDDDDDDD",
]

BRICK = [
    "OOOOOOODOOOOOOOD",
    "OOOOOOODOOOOOOOD",
    "OOOOOOODOOOOOOOD",
    "DDDDDDDDDDDDDDDD",
    "OOODOOOOOOODOOOO",
    "OOODOOOOOOODOOOO",
    "OOODOOOOOOODOOOO",
    "DDDDDDDDDDDDDDDD",
    "OOOOOOODOOOOOOOD",
    "OOOOOOODOOOOOOOD",
    "OOOOOOODOOOOOOOD",
    "DDDDDDDDDDDDDDDD",
    "OOODOOOOOOODOOOO",
    "OOODOOOOOOODOOOO",
    "OOODOOOOOOODOOOO",
    "DDDDDDDDDDDDDDDD",
]

QUESTION = [
    ".DDDDDDDDDDDDDD.",
    "DQQQQQQQQQQQQQQD",
    "DQKQQQQQQQQQQKQD",
    "DQQQQOOOOOQQQQQD",
    "DQQQOODDDOOQQQQD",
    "DQQQOODQQOODQQQD",
    "DQQQQDDQQOODQQQD",
    "DQQQQQQQOOODQQQD",
    "DQQQQQQOODDDQQQD",
    "DQQQQQQOODQQQQQD",
    "DQQQQQQQDDQQQQQD",
    "DQQQQQQOOQQQQQQD",
    "DQQQQQQOODQQQQQD",
    "DQKQQQQQDDQQQQKD",
    "DQQQQQQQQQQQQQQD",
    "DDDDDDDDDDDDDDDD",
]

MARIO_TOP = [
    "....RRRRR.......",
    "...RRRRRRRRR....",
    "...NNNSSKS......",
    "..NSNSSSKSSS....",
    "..NSNNSSSKSSS...",
    "..NNSSSSKKKK....",
    "....SSSSSSS.....",
    "...NNRNNN.......",
    "..NNNRNNRNNN....",
    ".NNNNRRRRNNNN...",
    ".SSNRYRRYRNSS...",
    ".SSSRRRRRRSSS...",
]

IDLE_LEGS = [
    ".SSRRRRRRRRSS...",
    "...RRR..RRR.....",
    "..NNN....NNN....",
    ".NNNN....NNNN...",
]

RUN0_LEGS = [
    "..SRRRRRRRRS....",
    "..RRRR..RRRR....",
    ".NNN......NNN...",
    "NNNN.......NNN..",
]

RUN1_LEGS = [
    "...RRRRRRRR.....",
    "....RRRRRR......",
    "....NNNNNN......",
    "...NNNN.........",
]

JUMP_LEGS = [
    ".SSRRRRRRRRSS...",
    "..RRRRRRRRRR....",
    ".NNNR....RNNN...",
    "NNNN......NNNN..",
]

USED = (
    ["DDDDDDDDDDDDDDDD", "DNNNNNNNNNNNNNND", "DNKNNNNNNNNNNKND"]
    + ["DNNNNNNNNNNNNNND"] * 10
    + ["DNKNNNNNNNNNNKND", "DNNNNNNNNNNNNNND", "DDDDDDDDDDDDDDDD"]
)

GOOMBA = [
    "......MMMM......",
    ".....MMMMMM.....",
    "....MMMMMMMM....",
    "...MMMMMMMMMM...",
    "..MKWMMMMMMWKM..",
    ".MMKWWMMMMWWKMM.",
    ".MMKKWMMMMWKKMM.",
    "MMMMKKMMMMKKMMMM",
    "MMMMMMMMMMMMMMMM",
    "MMMMMMMMMMMMMMMM",
    ".MMMMTTTTTTMMMM.",
    "....TTTTTTTT....",
    "...TTTTTTTTTT...",
    "..KKKTTTTTTKK...",
    ".KKKKK...KKKK...",
    ".KKKK.....KKKK..",
]

GOOMBA_FLAT = ["." * FRAME] * 8 + [
    "....MMMMMMMM....",
    "..MMKWMMMMWKMM..",
    ".MMMKKMMMMKKMMM.",
    "MMMMMMMMMMMMMMMM",
    ".MMMTTTTTTTTMMM.",
    "..KKKKK..KKKKK..",
    ".KKKKKK..KKKKKK.",
    "................",
]

COIN = [
    "................",
    "......KKKK......",
    ".....KYYYYK.....",
    "....KYYWWYYK....",
    "....KYWYYYYK....",
    "....KYWYYYYK....",
    "....KYWYYYYK....",
    "....KYWYYYYK....",
    "....KYWYYYYK....",
    "....KYWYYYYK....",
    "....KYYYYYYK....",
    "....KYYYYYYK....",
    ".....KYYYYK.....",
    "......KKKK......",
    "................",
    "................",
]

FLAG_TOP = [
    "......KKK.......",
    "......KEK.......",
    "......KKK.......",
    "WWWWWWWE........",
    ".WWWWWWE........",
    "..WWWWWE........",
    "...WWWWE........",
    "....WWWE........",
    ".....WWE........",
    "......WE........",
] + [".......E........"] * 6

FLAG_POLE = [".......E........"] * FRAME

EMPTY = ["." * FRAME] * FRAME

FRAMES = [
    GROUND,
    BRICK,
    QUESTION,
    MARIO_TOP + IDLE_LEGS,
    MARIO_TOP + RUN0_LEGS,
    MARIO_TOP + RUN1_LEGS,
    MARIO_TOP + JUMP_LEGS,
    USED,
    GOOMBA,
    [row[::-1] for row in GOOMBA],
    GOOMBA_FLAT,
    COIN,
    FLAG_TOP,
    FLAG_POLE,
    EMPTY,
    EMPTY,
]

# 5x7 glyphs, one hex value per row (bit 4 = leftmost pixel).
FONT_CHARSET = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-!:x."
FONT_COLUMNS = 16
FONT_CELL = 8
GLYPHS = {
    " ": [0x00] * 7,
    "A": [0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11],
    "B": [0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E],
    "C": [0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E],
    "D": [0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E],
    "E": [0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F],
    "F": [0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10],
    "G": [0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F],
    "H": [0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11],
    "I": [0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E],
    "J": [0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C],
    "K": [0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11],
    "L": [0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F],
    "M": [0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11],
    "N": [0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11],
    "O": [0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E],
    "P": [0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10],
    "Q": [0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D],
    "R": [0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11],
    "S": [0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E],
    "T": [0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04],
    "U": [0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E],
    "V": [0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04],
    "W": [0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A],
    "X": [0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11],
    "Y": [0x11, 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04],
    "Z": [0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F],
    "0": [0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E],
    "1": [0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E],
    "2": [0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F],
    "3": [0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E],
    "4": [0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02],
    "5": [0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E],
    "6": [0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E],
    "7": [0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08],
    "8": [0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E],
    "9": [0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C],
    "-": [0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00],
    "!": [0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04],
    ":": [0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00],
    "x": [0x00, 0x00, 0x11, 0x0A, 0x04, 0x0A, 0x11],
    ".": [0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C],
}


def check(frame, index):
    assert len(frame) == FRAME, f"frame {index}: {len(frame)} rows"
    for row in frame:
        assert len(row) == FRAME, f"frame {index}: row '{row}' is {len(row)} wide"


def write_png(path, width, height, rows):
    raw = b"".join(b"\x00" + bytes(row) for row in rows)

    def chunk(tag, data):
        body = tag + data
        return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body))

    header = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header)
    png += chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
    path.write_bytes(png)


def build_atlas(out):
    for index, frame in enumerate(FRAMES):
        check(frame, index)

    width = FRAME * len(FRAMES)
    rows = []
    for y in range(FRAME):
        row = []
        for frame in FRAMES:
            for glyph in frame[y]:
                row.extend(PALETTE[glyph])
        rows.append(row)
    write_png(out, width, FRAME, rows)
    print(f"wrote {out} ({width}x{FRAME})")


def build_font(out):
    """White glyphs on transparency so the vertex colour can tint them."""
    assert set(FONT_CHARSET) == set(GLYPHS), "charset and glyph table differ"
    font_rows = (len(FONT_CHARSET) + FONT_COLUMNS - 1) // FONT_COLUMNS
    width = FONT_COLUMNS * FONT_CELL
    height = font_rows * FONT_CELL
    pixels = [[0, 0, 0, 0] * width for _ in range(height)]
    for index, char in enumerate(FONT_CHARSET):
        cell_x = (index % FONT_COLUMNS) * FONT_CELL
        cell_y = (index // FONT_COLUMNS) * FONT_CELL
        for gy, bits in enumerate(GLYPHS[char]):
            for gx in range(5):
                if bits & (0x10 >> gx):
                    x = cell_x + 1 + gx
                    y = cell_y + gy
                    pixels[y][x * 4:x * 4 + 4] = [255, 255, 255, 255]
    write_png(out, width, height, pixels)
    print(f"wrote {out} ({width}x{height})")


def main():
    textures = pathlib.Path(__file__).resolve().parent.parent / "assets" / "textures"
    build_atlas(textures / "atlas.png")
    build_font(textures / "font.png")


if __name__ == "__main__":
    main()
