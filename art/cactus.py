# A desert cactus for the crash site, 25x40: a saguaro with its arms up. Returns (white, solid).
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage as nd
W, H = 25, 40
def cactus():
    S = 4; cx = 12.5 * S
    def layer(fn):
        im = Image.new('L', (W * S, H * S), 0); fn(ImageDraw.Draw(im)); return np.asarray(im.resize((W, H), Image.BOX)) > 110
    def sag(d):
        d.rounded_rectangle([cx - 4 * S, 1 * S, cx + 4 * S, 44 * S], radius=4 * S, fill=255)                 # trunk, down into the ground
        d.rounded_rectangle([cx - 12 * S, 5 * S, cx - 7 * S, 19 * S], radius=2.5 * S, fill=255)              # left arm, up
        d.rounded_rectangle([cx - 12 * S, 14 * S, cx - 2 * S, 19 * S], radius=2.5 * S, fill=255)
        d.rounded_rectangle([cx + 7 * S, 8 * S, cx + 12 * S, 21 * S], radius=2.5 * S, fill=255)              # right arm, up
        d.rounded_rectangle([cx + 2 * S, 16 * S, cx + 12 * S, 21 * S], radius=2.5 * S, fill=255)
    body = layer(sag)
    solid = body.copy(); img = body.copy()
    yy, xx = np.mgrid[:H, :W]
    img[body & ((xx == 11) | (xx == 14)) & (yy > 3) & (yy < 38)] = False                                  # ribs down the trunk
    img[body & ((xx == 3) | (xx == 22)) & (yy > 8) & (yy < 18)] = False                                   # (and down the arms)
    return img, solid
if __name__ == '__main__':
    img, sol = cactus()
    print('\n'.join(''.join('X' if img[y, x] else ('o' if sol[y, x] else '.') for x in range(W)) for y in range(H)))
