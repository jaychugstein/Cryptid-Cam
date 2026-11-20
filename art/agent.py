# Agent Sculder of the FBI, 48x64, for the briefing before each round: slicked hair, dark glasses, a suit and tie.
from PIL import Image, ImageDraw
W, H = 48, 64
im = Image.new('1', (W, H), 0); d = ImageDraw.Draw(im)
# a dark suit: shoulders edged in white, white lapel edges, a white shirt, a black tie and a white pocket square
d.polygon([(0, 63), (0, 54), (6, 47), (16, 43), (31, 43), (41, 47), (47, 54), (47, 63)], fill=1)
d.polygon([(2, 63), (2, 55), (7, 49), (16, 45), (31, 45), (40, 49), (45, 55), (45, 63)], fill=0)
d.rectangle([18, 36, 29, 45], fill=1); d.line([(18, 41), (29, 41)], fill=0)            # neck (the jaw's shadow on it)
d.polygon([(16, 43), (24, 58), (31, 43)], fill=1)                                       # shirt
d.line([(15, 44), (23, 63)], fill=1, width=2); d.line([(32, 44), (24, 63)], fill=1, width=2)   # lapels
d.polygon([(22, 45), (25, 45), (26, 48), (24, 50), (21, 48)], fill=0)                   # tie knot
d.polygon([(23, 50), (25, 50), (27, 61), (24, 63), (21, 61)], fill=0)                   # tie
d.line([(18, 44), (22, 45)], fill=0); d.line([(29, 44), (25, 45)], fill=0)               # collar points
d.polygon([(34, 55), (35, 52), (37, 54), (38, 51), (40, 55)], fill=1); d.line([(33, 56), (41, 55)], fill=1)   # pocket square
# head, ears
d.ellipse([10, 6, 37, 41], fill=1)
d.ellipse([7, 19, 12, 28], fill=1); d.ellipse([35, 19, 40, 28], fill=1)
d.point([(9, 22), (9, 23), (9, 24), (38, 22), (38, 23), (38, 24)], fill=0)
# hair: combed straight back, a neat hairline
d.ellipse([9, 2, 38, 22], fill=1); d.rectangle([10, 13, 37, 17], fill=1)
d.line([(12, 17), (14, 13), (19, 12), (28, 12), (33, 13), (35, 17)], fill=0)
for x0 in (16, 22, 28): d.line([(x0, 5), (x0 + 3, 9)], fill=0)
# sunglasses: two dark lenses and a bar, with glints
d.rectangle([11, 20, 36, 21], fill=0)
d.ellipse([12, 20, 22, 28], fill=0); d.ellipse([25, 20, 35, 28], fill=0)
d.line([(14, 22), (16, 22)], fill=1); d.line([(27, 22), (29, 22)], fill=1)
d.line([(22, 21), (25, 21)], fill=0)
# nose and mouth
d.line([(24, 27), (24, 31)], fill=0); d.line([(22, 32), (25, 32)], fill=0)
d.line([(20, 35), (28, 35)], fill=0); d.point([(19, 34), (29, 34)], fill=0)

def agent_rle():
    # the picture, a byte (8 rows of a column) at a time, row of bytes by row of bytes: a run of all-black or all-white bytes
    # is stored as the byte and how many (most of him is solid)
    raw = []
    for pg in range(8):
        for x in range(W):
            raw.append(sum(1 << k for k in range(8) if im.getpixel((x, pg * 8 + k))))
    out = []; i = 0
    while i < len(raw):
        b = raw[i]
        if b in (0, 255):
            n = 1
            while i + n < len(raw) and raw[i + n] == b and n < 255: n += 1
            out += [b, n]; i += n
        else: out.append(b); i += 1
    return out
