"""python foamtrack.py <seq name> [x0 y0 x1 y1]: the whitecaps' motion in seq/<name>/fNNN.jpg.

Foam blobs (bright, grey pixels) per frame in the crop (full-resolution pixels, default the water
between the HUD's panels), each matched to the nearest blob in the next frame. Prints the median
step, and how many steps run with it, against it (back) and sideways: foam riding with the crests
steps one way; the fault of play test 18 shows as many steps back.
"""
import glob, os, sys
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
name = sys.argv[1]
box = tuple(int(v) for v in sys.argv[2:6]) if len(sys.argv) >= 6 else (420, 80, 1500, 740)
files = sorted(glob.glob(os.path.join(HERE, "seq", name, "f*.jpg")))


def blobs(path):
    a = np.asarray(Image.open(path).convert("RGB").crop(box)).astype(np.int16)
    lum = a.mean(2)
    m = (lum > np.percentile(lum, 50) + 45) & ((a.max(2) - a.min(2)) < 70)
    lab = np.zeros(m.shape, np.int32)
    out = []
    h, w = m.shape
    for y0, x0 in zip(*np.nonzero(m)):
        if lab[y0, x0]:
            continue
        k = len(out) + 1
        st = [(y0, x0)]
        lab[y0, x0] = k
        pts = []
        while st:
            y, x = st.pop()
            pts.append((y, x))
            for yy, xx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
                if 0 <= yy < h and 0 <= xx < w and m[yy, xx] and not lab[yy, xx]:
                    lab[yy, xx] = k
                    st.append((yy, xx))
        p = np.array(pts)
        out.append((p[:, 1].mean(), p[:, 0].mean(), len(p)))
    return [b for b in out if b[2] >= 12]


bl = [blobs(f) for f in files]
steps = []
for a, b in zip(bl, bl[1:]):
    for x, y, n in a:
        best = None
        for X, Y, N in b:
            d = (X - x) ** 2 + (Y - y) ** 2
            if d < 40 ** 2 and (best is None or d < best[0]):
                best = (d, X - x, Y - y)
        if best:
            steps.append(best[1:])
s = np.array(steps) if steps else np.zeros((0, 2))
print("%s: %d frames, %.1f blobs a frame, %d matched steps" % (name, len(files), np.mean([len(b) for b in bl]) if bl else 0, len(s)))
if len(s):
    med = np.median(s, 0)
    big = s[np.hypot(s[:, 0], s[:, 1]) > 2]
    if np.hypot(*med) < 0.5 and len(big):
        med = np.median(big, 0)
    u = med / max(np.hypot(*med), 1e-6)
    along = s @ u
    moving = np.hypot(s[:, 0], s[:, 1]) > 2
    fwd = np.sum(moving & (along > 2))
    back = np.sum(moving & (along < -2))
    still = np.sum(~moving)
    print("median step (%.1f, %.1f) px; moving with it %d, back %d, still %d, sideways %d" % (med[0], med[1], fwd, back, still, int(moving.sum() - fwd - back)))
