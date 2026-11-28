# Cryptid Cam art: the cryptids, drawn as ASCII here and turned into Arduboy bitmaps (CryptidCam/art.h).
# X = white, o = black but solid (part of the creature: eyes, gaps between fur), . = see-through.
# Each sprite gets an image (the white pixels) and a mask (every solid pixel), in drawBitmap's format.
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from scipy import ndimage as nd

BIGFOOT = ["""
.....XXXXX......
....XXXXXXX.....
....XoXXXoX.....
....XXXXXXX.....
.....XXoXX......
...XXXXXXXXX....
..XXXXXXXXXXX...
.XXXXoXXXXoXXX..
.XXX.XXXXXX.XXX.
.XXX.XXXXXX.XXX.
.XX..XXoXXX..XX.
.XX..XXXXXX..XX.
.XX..XXXXXX..XX.
XXX..XXXXXX...XX
XX...XXXXXX.....
.....XXXXXX.....
.....XXooXX.....
....XXX..XXX....
....XXX..XXX....
...XXX....XXX...
...XXX....XXX...
..XXXX....XXXX..""", """
.....XXXXX......
....XXXXXXX.....
....XoXXXoX.....
....XXXXXXX.....
.....XXoXX......
...XXXXXXXXX....
..XXXXXXXXXXX...
.XXXXoXXXXoXXX..
.XXX.XXXXXX.XXX.
.XXX.XXXXXX.XXX.
.XX..XXoXXX..XX.
.XX..XXXXXX..XX.
XXX..XXXXXX..XX.
XX...XXXXXX..XXX
.....XXXXXX...XX
.....XXXXXX.....
.....XXooXX.....
.....XX..XX.....
.....XX..XX.....
.....XX..XX.....
.....XX..XX.....
....XXX..XXX...."""]

BIGFOOT.append("""
XX...XXXXX....XX
XX..XXXXXXX...XX
XX..XoXXXoX...XX
XXX.XXXXXXX..XXX
.XX..XooXX...XX.
.XXXXXXXXXXXXXX.
..XXXXXXXXXXXX..
...XXXXXXXXXX...
....XXXXXXXX....
....XXXoXXXX....
....XXXXXXXX....
....XXXXXXXX....
....XXXXXXXX....
....XXXXXXXX....
.....XXXXXX.....
.....XXXXXX.....
.....XXooXX.....
....XXX..XXX....
....XXX..XXX....
...XXX....XXX...
...XXX....XXX...
..XXXX....XXXX..""")                                     # (roaring, arms up)

# Bigfoot walking, side on, as in the 1967 film: hunched, no neck, long arms swinging, a long stride, and his face turned
# to look at you. Three steps (stride, passing, the other stride), drawn facing right, flipped by the game to face left.
BIGFOOT[1] = """
.........X......
........XXX.....
.......XXXXX....
......XoXXXoX...
......XXXXXXX...
....XXXXoXXXXX..
..XXXXXXXXXXXXX.
.XXXXXXXXXXXXXX.
.XXXXXXXXXXXXXXX
.XXXXXXXXXXo.XXX
.XXXXXXXXXXo.XXX
.XXXXXXXXXXo..XX
XXX.XXXXXXX...XX
XX..XXXXXXX...XX
XX..XXXXXXX...X.
X...XXXXXXXX....
...XXXXXoXXXX...
..XXXXX..XXXXX..
.XXXX.....XXXX..
.XXX.......XXX..
XXX.........XXX.
XXXX........XXXX"""
BIGFOOT += ["""
.........X......
........XXX.....
.......XXXXX....
......XoXXXoX...
......XXXXXXX...
....XXXXoXXXXX..
..XXXXXXXXXXXXX.
.XXXXXXXXXXXXXX.
.XXXXXXXXXXXXXX.
.XXXXXXXXXXXXXX.
.XXXXoXXXXXXXXX.
.XXXXoXXXXXXXX..
.XXXXoXXXXXXXX..
.XXXXoXXXXXXXX..
.XXX.XXXXXXXX...
.XX..XXXXXXXX...
.....XXXXXXXX...
.....XXXoXXXX...
.....XXX.oXXX...
....XXXX..XXX...
....XXX...XXX...
....XXXX..XXXX..""", """
.........X......
........XXX.....
.......XXXXX....
......XoXXXoX...
......XXXXXXX...
....XXXXoXXXXX..
..XXXXXXXXXXXXX.
.XXXXXXXXXXXXXX.
XXXXXXXXXXXXXXX.
XXXoXXXXXXXXXXX.
XX.oXXXXXXXXXXX.
XX..XXXXXXXXXX..
XX..XXXXXXXXXX..
XX..XXXXXXXXXX..
X...XXXXXXXXX...
....XXXXXXXXX...
...XXXXXoXXXX...
..XXXXX..XXXXX..
.XXXX.....XXXX..
.XXX.......XXX..
XXX.........XXX.
XXXX........XXXX"""]

MOTHMAN = ["""
X.......................X
XX.........XXX.........XX
XoX.......XoooX.......XoX
XooX.....XoooooX.....XooX
.XooX....XoXoXoX....XooX.
.XoooX...XoooooX...XoooX.
..XoooXXXXXoooXXXXXoooX..
..XoooooooooooooooooooX..
...XoooooooooooooooooX...
....XXoooooooooooooXX....
......XXXXoooooXXXX......
.........XoooooX.........
.........XoooooX.........
..........XoooX..........
..........XoXoX..........
..........X...X..........""", """
..........XXXXX..........
.........XoooooX.........
.........XoXoXoX.........
....XXXXXXoooooXXXXXX....
..XXooooooooooooooooooXX.
.XoooooooooooooooooooooX.
XoooooooooooooooooooooooX
XooooooooXoooooXooooooooX
XoooooXXXXoooooXXXXoooooX
XooXXX...XoooooX...XXXooX
XXX......XoooooX......XXX
X........XoooooX........X
..........XoooX..........
..........XoXoX..........
..........X...X..........
........................."""]
MOTHMAN.append("""
..........XXXXX..........
.........XoooooX.........
.........XoXoXoX.........
........XXoooooXX........
.......XoooooooooX.......
.......XoooooooooX.......
......XoooooooooooX......
......XooooXoXooooX......
......XoooooXoooooX......
......XoooooXoooooX......
.......XooooXooooX.......
.......XooooXooooX.......
........XoooXoooX........
.........XooXooX.........
..........XoXoX..........
..........X...X..........""")                            # (perched, wrapped in his wings)
# (Mothman as the sightings tell it: a dark man-shaped thing with huge wings and two glowing eyes, no neck to speak of)

NESSIE = """
..XXXX........
.XXXXXX.......
XXoXXXXX......
XXXXXXXXX.....
.....XXXX.....
......XXX.....
......XXXX....
.......XXX....
.......XXXX...
........XXX...
........XXXX..
........XXXXX.
.......XXXXXX.
......XXXXXXX.
.....XXXXXXXX.
....XXXXXXXXX."""

HUMP = """
...XXXX...
.XXXXXXXX.
XXXXXXXXXX
XXXXXXXXXX"""

ALIEN = ["""
...XXXXXX...
.XXXXXXXXXX.
XXXXXXXXXXXX
XXXXXXXXXXXX
XoooXXXXoooX
XooooXXooooX
.XoooXXoooX.
..XXXXXXXX..
....XXXX....
.....XX.....
..XXXXXXXX..
.XXXXXXXXXX.
XX.XXXXXX.XX
XX.XXXXXX.XX
...XX..XX...
...XX..XX...
..XXX..XXX..""", """
...XXXXXX...
.XXXXXXXXXX.
XXXXXXXXXXXX
XXXXXXXXXXXX
XoooXXXXoooX
XooooXXooooX
.XoooXXoooX.
..XXXXXXXX..
....XXXX....
.....XX.....
..XXXXXXXX..
.XXXXXXXXXX.
.XX.XXXX.XX.
XX..XXXX..XX
...XX..XX...
..XX....XX..
.XX......XX."""]

ALIEN = ['\n' + '\n'.join('.' + r + '.' for r in a.strip('\n').split('\n')) for a in ALIEN]   # (14 wide, to leave room to wave)
ALIEN.append("""
....XXXXXX....
..XXXXXXXXXX..
.XXXXXXXXXXXX.
.XXXXXXXXXXXX.
.XoooXXXXoooX.
.XooooXXooooX.
..XoooXXoooX..
...XXXXXXXX.XX
.....XXXX...XX
......XX....XX
...XXXXXXXXXXX
..XXXXXXXXXX..
.XX.XXXXXX....
.XX.XXXXXX....
....XX..XX....
....XX..XX....
...XXX..XXX...""")                                        # (waving)

BIRD = ["""
X...X
.X.X.
..X..""", """
.....
XXXXX
..X.."""]

def ship_rows():
    # the crashed saucer, drawn big and smooth, tipped nose down to the right, then shrunk to pixels and shaded: the top of
    # the hull lit (white) with portholes, a dark seam round the rim, the underside in shadow (half dots), and the glass dome
    # with a glint at its top left
    from PIL import Image, ImageDraw
    S, W, H, ang = 4, 56, 26, 13
    def layer(fn):
        im = Image.new('L', (W * S, H * S), 0); fn(ImageDraw.Draw(im))
        return np.asarray(im.rotate(-ang, center=(28 * S, 15 * S), resample=Image.BICUBIC).resize((W, H), Image.BOX)) > 100
    cx, cy = 28 * S, 15 * S
    hull = layer(lambda d: d.ellipse([cx - 26 * S, cy - 6 * S, cx + 26 * S, cy + 6 * S], fill=255))
    dome = layer(lambda d: d.ellipse([cx - 11 * S, cy - 13 * S, cx + 9 * S, cy + 1 * S], fill=255))
    m = hull | dome
    yy, xx = np.mgrid[:H, :W]; t = np.tan(np.radians(ang)); rimy = np.round(15 + (xx - 28) * t)
    edge = m & ~nd.binary_erosion(m, np.ones((3, 3), bool))
    upper = hull & ~dome & (yy < rimy); lower = hull & (yy > rimy); glass = dome & ~(hull & (yy >= rimy - 1))
    img = upper | lower | glass
    img &= ~(dome & ~nd.binary_erosion(dome) & hull & (yy < rimy))      # (the dome's edge, where it sits on the hull)
    img |= edge
    img[(yy == rimy) & hull & ~edge] = False
    for x in range(9, 48, 6):
        y = int(round(15 + (x - 28) * t)) - 2
        if upper[y, x] and upper[y, x + 1]: img[y, x:x + 2] = False
    for x, y in ((24, 3), (25, 4), (25, 5), (24, 6), (25, 7), (26, 8), (27, 9), (26, 6)):
        img[y, x] = False                                 # (a crack across the dome)
    return [''.join('X' if img[y, x] else ('o' if m[y, x] else '.') for x in range(W)) for y in range(H)]


def ufo_rows(fr):
    # the same saucer, flying level (before it came down): a dark glass dome with a glint, the lit top of the hull with
    # portholes, the dark seam round the rim with lights that chase round it (fr picks which are lit), and the underside
    # in shadow (half dots) with a glowing ring at the bottom
    half = [".........XXXXX", ".......XXooooo", "......Xooooooo", ".....Xoooooooo", "...XXXXXXXXXXX",
            ".XXXXoXXXXoXXX", "XXXXXXXXXXXXXX", "oooooooooooooo", ".XoXoXoXoXoXoX", "...oXoXoXoXoXo", "......XXXXXXXX"]
    rows = [list(h + h[::-1]) for h in half]
    rows[2][8] = rows[3][7] = 'X'                         # (the glint, top left of the dome)
    for x in range(1, 27):
        if (x + fr * 2) % 4 == 1: rows[7][x] = 'X'        # (rim lights)
    return [''.join(r) for r in rows]

# ---------------------------------------------------------------- the title: chunky 3D block letters, and a film camera
LET = {
'C': """
..XXXXXXX..
.XXXXXXXXX.
XXXX...XXXX
XXX.....XXX
XXX........
XXX........
XXX........
XXX........
XXX........
XXX.....XXX
XXXX...XXXX
.XXXXXXXXX.
..XXXXXXX..""",
'R': """
XXXXXXXXX..
XXXXXXXXXX.
XXX....XXXX
XXX.....XXX
XXX.....XXX
XXX....XXXX
XXXXXXXXXX.
XXXXXXXXX..
XXX..XXXX..
XXX...XXXX.
XXX....XXXX
XXX.....XXX
XXX.....XXX""",
'Y': """
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXXX...XXXX
.XXXX.XXXX.
..XXXXXXX..
...XXXXX...
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....""",
'P': """
XXXXXXXXX..
XXXXXXXXXX.
XXX....XXXX
XXX.....XXX
XXX.....XXX
XXX....XXXX
XXXXXXXXXX.
XXXXXXXXX..
XXX........
XXX........
XXX........
XXX........
XXX........""",
'T': """
XXXXXXXXXXX
XXXXXXXXXXX
XXXXXXXXXXX
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....
....XXX....""",
'I': "\n" + "\n".join(["XXX"] * 13),
'D': """
XXXXXXXX...
XXXXXXXXXX.
XXX....XXXX
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXX....XXXX
XXXXXXXXXX.
XXXXXXXX...""",
'A': """
...XXXXX...
..XXXXXXX..
.XXXX.XXXX.
XXXX...XXXX
XXX.....XXX
XXX.....XXX
XXXXXXXXXXX
XXXXXXXXXXX
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXX.....XXX
XXX.....XXX""",
'M': """
XXXX.....XXXX
XXXXX...XXXXX
XXXXXX.XXXXXX
XXX.XXXXX.XXX
XXX..XXX..XXX
XXX...X...XXX
XXX.......XXX
XXX.......XXX
XXX.......XXX
XXX.......XXX
XXX.......XXX
XXX.......XXX
XXX.......XXX"""}

def word3d(w, gap=3, D=3):
    # the letters' faces in white, pushed back 3 pixels down and to the right to make solid sides, with a dark line where
    # face meets side
    gl = [np.array([[c == 'X' for c in r] for r in LET[ch].strip('\n').split('\n')]) for ch in w]
    H = gl[0].shape[0]; Wd = sum(g.shape[1] for g in gl) + gap * (len(gl) - 1)
    F = np.zeros((H + D, Wd + D), bool); x = 0
    for g in gl: F[:H, x:x + g.shape[1]] = g; x += g.shape[1] + gap
    E = np.zeros_like(F)
    for k in range(1, D + 1): E[k:, k:] |= F[:-k, :-k]
    E &= ~F
    img = F | (E & ~nd.binary_dilation(F))
    return [''.join('X' if v else '.' for v in r) for r in img]

def disk(a, cx, cy, r, v):
    yy, xx = np.mgrid[:a.shape[0], :a.shape[1]]; a[(xx - cx) ** 2 + (yy - cy) ** 2 <= r * r + r * 0.8] = v

def camera_rows():
    # a 35mm film camera from the front: the prism hump on top, knobs, a chrome top plate, black leather and the lens
    W, H = 38, 27; a = np.zeros((H, W), bool); yy, xx = np.mgrid[:H, :W]
    body = (yy >= 8) & (yy < H - 1)
    for (cx, cy) in ((0, 8), (W - 1, 8), (0, H - 2), (W - 1, H - 2)): body[cy, cx] = False
    a |= body
    leather = (xx >= 1) & (xx < W - 1) & (yy >= 12) & (yy < H - 4); a[leather] = False
    a[11, 1:W - 1] = False
    for y in range(1, 8): h = 5 + (y - 1) * 4 // 6; a[y, 19 - h:19 + h] = True
    a[6, 14:24] = False; a[3:5, 16:22] = False; a[4, 17:21] = True
    a[5:7, 3:8] = True; a[6:7, 29:34] = True; a[5, 30:33] = True
    cx, cy = 19, 17
    for r, v in ((9, True), (8, False), (7, True), (5, False), (4, True), (3, False)): disk(a, cx, cy, r, v)
    a[cy - 2, cx - 2:cx] = True; a[cy - 1, cx - 2] = True
    a[14:18, 3:7] = False; a[15:17, 4:6] = True
    solid = nd.binary_fill_holes(a | body)
    return [''.join('X' if v else ('o' if o else '.') for v, o in zip(r, q)) for r, q in zip(a, solid)]

# ---------------------------------------------------------------- scenery, pre-shaded so it draws fast
TIER = [(0, 11, 1, 7), (9, 23, 2, 11), (21, 36, 6, 15)]
def treeHalf(r):                                          # (exactly as in the game: the tree is drawn and hides with this)
    if r < 0 or r > 40: return -1
    h = -1
    for a, b, c, d in TIER:
        if a <= r <= b: h = max(h, c + (d - c) * (r - a) // (b - a) + (1 if r >= b - 1 else 0))
    trunk = 2 if r >= 37 else -1                           # (one trunk under the branches)
    return max(trunk, h)
def tree_rows():                                          # 31x41, its middle at x 15: solid white
    rows = []
    for r in range(41):
        h = treeHalf(r); row = []
        for dx in range(-15, 16):
            on = abs(dx) <= h
            row.append('X' if on else '.')
        rows.append(row)
    for k in range(2):                                    # the shadow under the top two tiers
        r = TIER[k][1] + 1; a, b, c, d = TIER[k + 1]; h = c + (d - c) * (r - a) // (b - a)
        for dx in range(-h + 1, h): rows[r][dx + 15] = 'o'
    return [''.join(r) for r in rows]

def puffs(dx, dy):                                        # (as puffs() in the game)
    if abs(dx) > 20 or abs(dy) > 12: return False
    return (dx + 10) ** 2 + (dy - 2) ** 2 <= 64 or dx * dx + (dy + 1) ** 2 <= 100 or (dx - 10) ** 2 + (dy - 2) ** 2 <= 64
def cloud_rows():                                         # 41x22, middle at (20, 11): lit on top, dots underneath
    return [''.join('X' if puffs(dx, dy) else '.'
                    for dx in range(-20, 21)) for dy in range(-11, 11)]

def rock_rows():                                          # 33x20, middle of its base at (16, 16): a round boulder lit from the top left
    out = []
    for dy in range(-16, 4):
        row = ''
        for dx in range(-16, 17):
            if dx * dx + dy * dy > 256: row += '.'; continue
            crack = (dx, dy) in ((3, -10), (4, -9), (4, -8), (5, -7), (5, -6), (6, -5), (-6, -4), (-5, -3), (-5, -2))
            row += 'o' if crack else 'X'
        out.append(row)
    return out

def puff_rows(r):                                         # smoke: thick when it's small and new, thin as it spreads
    return [''.join('X' if dx * dx + dy * dy <= r * r + r else '.' for dx in range(-r, r + 1)) for dy in range(-r, r + 1)]

def moon_rows():                                         # a crescent moon, 11x11 (the dark part of it solid, hiding the stars)
    def disk(dx, dy, r): return dx * dx + dy * dy <= r * r + r * 0.8
    return [''.join('X' if disk(dx, dy, 5) and not disk(dx - 3, dy + 2, 4) else ('o' if disk(dx, dy, 5) else '.')
                    for dx in range(-5, 6)) for dy in range(-5, 6)]

ABUTTON = """
...XXX...
.XX...XX.
.X..X..X.
X..X.X..X
X..XXX..X
X..X.X..X
.X.X.X.X.
.XX...XX.
...XXX..."""                                               # (the A button: an A in a circle)

BBUTTON = """
...XXX...
.XX...XX.
.X.XX..X.
X..X.X..X
X..XX...X
X..X.X..X
.X.XX..X.
.XX...XX.
...XXX..."""                                               # (the B button: a B in a circle)

SPEAKER = ["""
...X.....
..XX..X..
XXXX...X.
XXXX.X.X.
XXXX...X.
..XX..X..
...X.....""", """
...X.....
..XX.....
XXXX.X.X.
XXXX..X..
XXXX.X.X.
..XX.....
...X....."""]                                               # (sound on: waves; off: a cross)

ICON = """
...XXX...
XXXXXXXXX
XXX...XXX
XX..X..XX
XXX...XXX
XXXXXXXXX"""

# Agent Sculder, popping up out of a hole in the ground like a groundhog (hidden in every case: catch him for a spare photo)
SCULDER = """
...XXXXX...
..XXXXXXX..
.XXXXXXXXX.
XooooXooooX
.XoooXoooX.
.XXXXXXXXX.
..XXXXXXX..
....XXX....
.XXXXoXXXX.
XoXXXoXXXoX
XooXXoXXooX"""
DIRT = """
.XXX.............XXX.
XXXXX...........XXXXX"""   # (the dirt heaped either side of his hole)

def grid(s):
    rows = s.strip('\n').split('\n'); w = max(map(len, rows))
    return [r.ljust(w, '.') for r in rows]

here = os.path.dirname(os.path.abspath(__file__)); OUT = os.path.join(here, '..', 'CryptidCam')
# Everything that's drawn goes onto the FX chip (Arduboy FX: there's room there for as much art as we like). Only the masks
# of the things that hide, or get photographed, also stay in the game itself, for checking pixel by pixel what's in a photo.
def padded(rows):                                         # a picture with a pixel of black edge all round it: (white, solid)
    w = len(rows[0]) + 2; rows = ['.' * w] + ['.' + r + '.' for r in rows] + ['.' * w]
    solid = np.array([[c in 'Xo' for c in r] for r in rows]); grown = nd.binary_dilation(solid, np.ones((3, 3), bool))
    return np.array([[c == 'X' for c in r] for r in rows]), grown
def plain(rows): return np.array([[c == 'X' for c in r] for r in rows]), None
def fxbitmap(frames):                                     # frames of (white, solid or None) -> an FX bitmap (masked if solid)
    H, W = frames[0][0].shape; out = bytearray([W >> 8, W & 255, H >> 8, H & 255])
    for white, sol in frames:
        for p in range((H + 7) // 8):
            for x in range(W):
                rows = [p * 8 + k for k in range(8)]
                out.append(sum(int(r < H and white[r, x]) << k for k, r in enumerate(rows)))
                if sol is not None: out.append(sum(int(r < H and sol[r, x]) << k for k, r in enumerate(rows)))
    return bytes(out)
def maskC(name, sol, f):                                  # a mask for the game itself, in drawBitmap's byte order
    H, W = sol.shape; b = [sum(int(p * 8 + k < H and sol[p * 8 + k, x]) << k for k in range(8)) for p in range((H + 7) // 8) for x in range(W)]
    f.write('const uint8_t %s_MASK[] PROGMEM = {   // %dx%d\n  ' % (name, W, H) + ', '.join('0x%02x' % v for v in b) + ' };\n')
def flipped(fr): return fr[0][:, ::-1], fr[1][:, ::-1]

BF = [padded(grid(s)) for s in BIGFOOT]
MO = [padded([r.replace('X', '#').replace('o', 'X').replace('#', 'o') for r in grid(s)]) for s in MOTHMAN]   # (white, black edge, black eyes and seams)
NE = padded(grid(NESSIE)); AL = [padded(grid(a)) for a in ALIEN]; UF = [padded(ufo_rows(i)) for i in range(2)]
import cactus as _cactus
CA = tuple(np.pad(a, 1) for a in _cactus.cactus()); CA = (CA[0], nd.binary_dilation(CA[1], np.ones((3, 3), bool)))   # (with its black edge)
TR = padded(tree_rows()); CL = padded(cloud_rows()); SH = padded(ship_rows()); RO = padded(rock_rows())
with open(os.path.join(OUT, 'art.h'), 'w') as f:
    f.write('// made by art/make_art.py: do not edit by hand. The masks of everything that hides or gets photographed (the pictures\n// themselves are on the FX chip, see fxdata.h)\n#pragma once\n')
    for i, fr in enumerate(BF): maskC('BIGFOOT%d' % i, fr[1], f)
    for i, fr in enumerate(MO): maskC('MOTH%d' % i, fr[1], f)
    maskC('NESSIE_P', NE[1], f)
    for i, fr in enumerate(AL): maskC('ALIEN%d' % i, fr[1], f)
    for i, fr in enumerate(UF): maskC('UFO%d' % i, fr[1], f)
    maskC('TREE', TR[1], f); maskC('CACTUS', CA[1], f); maskC('CLOUD', CL[1], f); maskC('SHIP', SH[1], f); maskC('ROCK', RO[1], f)

def title():                                              # the title: CRYPTID CAM in 3D letters and the film camera, each with a black edge, as one masked picture
    img = np.zeros((64, 128), bool); sol = np.zeros((64, 128), bool)
    def put(rows, x0, y0):
        a = np.array([[c == 'X' for c in r] for r in rows]); h, w = a.shape
        img[y0:y0 + h, x0:x0 + w] |= a
        sol[y0 - 1:y0 + h + 1, x0 - 1:x0 + w + 1] |= nd.binary_dilation(np.pad(a, 1), np.ones((3, 3), bool))
    sol[29:47, 19:57] = True                              # (the camera's body is solid black)
    put(word3d('CRYPTID'), 19, 4); put(camera_rows(), 19, 21); put(word3d('CAM'), 65, 28)
    return img, sol
import agent, speech
AG = np.array([[agent.im.getpixel((x, y)) for x in range(48)] for y in range(64)], bool)
def text():                                               # Sculder's bubbles, 96 bytes each
    out = bytearray()
    for t in speech.SPEECH: b = t.encode(); assert len(b) < 96, t; out += b.ljust(96, b'\0')
    return bytes(out)
PUFFS = [padded(puff_rows(r)) for r in range(1, 6)]
parts = [('FX_BIGFOOT', fxbitmap(BF + [flipped(fr) for fr in BF]), 'Bigfoot: standing, walking 1, roaring, walking 2, 3; then the same facing left'),
         ('FX_MOTH', fxbitmap(MO), 'Mothman: wings up, wings down, perched'),
         ('FX_NESSIE', fxbitmap([NE, flipped(NE)]), 'Nessie, facing left, then right'),
         ('FX_HUMP', fxbitmap([padded(grid(HUMP))]), "one of Nessie's humps"),
         ('FX_ALIEN', fxbitmap(AL), 'the alien: standing, walking, waving'),
         ('FX_UFO', fxbitmap(UF), 'the UFO, its rim lights in 2 places'),
         ('FX_SHIP', fxbitmap([SH]), 'the crashed saucer'),
         ('FX_BIRD', fxbitmap([padded(grid(b)) for b in BIRD]), 'the bird, wings up and down'),
         ('FX_TREE', fxbitmap([TR]), 'a pine tree'), ('FX_CACTUS', fxbitmap([CA]), 'a cactus (the crash site\'s "trees")'), ('FX_CLOUD', fxbitmap([CL]), 'a cloud'), ('FX_ROCK', fxbitmap([RO]), 'a boulder'),
         ('FX_MOON', fxbitmap([padded(moon_rows())]), 'the moon'), ('FX_ICON', fxbitmap([padded(grid(ICON))]), 'the little camera by the photo count'),
         ('FX_SCULDER', fxbitmap([padded(grid(SCULDER))]), 'Sculder in his hole'), ('FX_DIRT', fxbitmap([padded(grid(DIRT))]), 'the dirt round his hole')]
parts += [('FX_PUFF%d' % (i + 1), fxbitmap([p]), 'smoke, size %d' % (i + 1)) for i, p in enumerate(PUFFS)]
parts += [('FX_ABUTTON', fxbitmap([plain(grid(ABUTTON))]), 'A, in a circle'), ('FX_BBUTTON', fxbitmap([plain(grid(BBUTTON))]), 'B, in a circle'),
          ('FX_SPEAKER', fxbitmap([plain(grid(SPEAKER[0])), plain(grid(SPEAKER[1]))]), 'the speaker: on, off'),
          ('FX_TITLE', fxbitmap([title()]), 'the title (masked, over the hills)'),
          ('FX_AGENT', fxbitmap([(AG, None)]), 'Agent Sculder, 48x64'),
          ('FX_TEXT', text(), "Sculder's bubbles, 96 bytes each (see art/speech.py)")]
data = bytearray(); hdr = []
for name, blob, note in parts:
    hdr.append('constexpr uint24_t %-11s = 0x%06X;   // %s' % (name, len(data), note)); data += blob
while len(data) % 256: data.append(0xFF)
dpage = 0x10000 - (len(data) + 4096) // 256; spage = 0x10000 - 16
os.makedirs(os.path.join(OUT, 'fxdata'), exist_ok=True)
open(os.path.join(OUT, 'fxdata', 'fxdata-data.bin'), 'wb').write(data)
open(os.path.join(OUT, 'fxdata', 'fxdata-save.bin'), 'wb').write(b'\xff' * 4096)
open(os.path.join(OUT, 'fxdata', 'fxdata.bin'), 'wb').write(bytes(data) + b'\xff' * 4096)
open(os.path.join(OUT, 'fxdata.h'), 'w').write('// made by art/make_art.py: do not edit by hand\n#pragma once\n#include <ArduboyFX.h>\n'
    'constexpr uint16_t FX_DATA_PAGE = 0x%04X;   // %d bytes of FX data\nconstexpr uint16_t FX_SAVE_PAGE = 0x%04X;   // a 4K block for the best score\n' % (dpage, len(data), spage) + '\n'.join(hdr) + '\n')
print('art.h, fxdata.h and fxdata/ written: %d bytes of FX data' % len(data))
