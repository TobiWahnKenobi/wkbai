"""python foamseq.py <name> '<camera [x,y,z,pitch,yaw]>' [preset] [seconds] [fps]: the water in motion.

One run with the water's clock fixed per frame (WKB_CLOCK_FPS), a screenshot every frame for
<seconds> (default 6) at <fps> (default 10) -> seq/<name>/fNNN.jpg, seq/<name>.webp (animated, real
time) and seq/<name>_sheet.jpg (every 5th frame). The whitecaps' motion check: per pair of frames
the shift of the bright foam that matches best (phase correlation of the foam masks), printed and
in seq/<name>_shift.txt: steady shifts one way are foam riding with the crests; shifts flipping
back and forth are the fault the user saw in play test 18 (2026-12-12).
"""
import json, os, subprocess, sys
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.argv = [a for a in sys.argv]
import waterscan as ws

name, cam = sys.argv[1], json.loads(sys.argv[2])
preset = sys.argv[3] if len(sys.argv) > 3 else "normal"
secs = float(sys.argv[4]) if len(sys.argv) > 4 else 6
fps = int(sys.argv[5]) if len(sys.argv) > 5 else 10
n = int(secs * fps)
p = ws.PRESETS[preset]
WARM = 160
extra = {"benchmarkExtra": {"paused": False, "camera": cam, "warmupFrames": WARM, "screenshotEvery": 1, "screenshotCount": n,
                            "frames": n + 40, "environmentSet": [["dayNight", 1], ["dayLength", 1440], ["seasons", 1], ["season", 1.5],
                                                                 ["hour", float(p["hour"])], ["weather", float(p["weather"])]] + p["env"]}}
extra.update(ws.OPTS)
env = dict(os.environ, CFG=r"C:\Dev\wkbre2\build\wkbai\RelWithDebInfo\wkconfig.json", LIMIT=os.environ.get("LIMIT","1500"), WKB_CLOCK_FPS=str(fps),
           WKB_LEVEL_NOW="1", WKB_MUD_NOW="1", **p.get("osenv", {}))
subprocess.run([sys.executable, "-I", os.path.join(HERE, "shot.py"), ws.EXE, "seq_" + name, json.dumps(extra),
                os.environ.get("MAP", "3 Player Fallen City.wkbai"), "null"], env=env)
out = os.path.join(HERE, "seq", name)
os.makedirs(out, exist_ok=True)
frames = []
for i in range(n):
    src = os.path.join(HERE, "shots", "seq_%s_%d.bmp" % (name, i))
    if not os.path.exists(src):
        break
    im = Image.open(src).convert("RGB")
    os.remove(src)
    im.save(os.path.join(out, "f%03d.jpg" % i), quality=88)
    frames.append(im)
print(len(frames), "frames")
if not frames:
    sys.exit(1)
small = [f.resize((f.width // 2, f.height // 2), Image.LANCZOS) for f in frames]
small[0].save(os.path.join(HERE, "seq", name + ".webp"), save_all=True, append_images=small[1:], duration=int(1000 / fps), loop=0, quality=80)
pick = small[::5][:12]
w, h = pick[0].size
sheet = Image.new("RGB", (w * 3, h * ((len(pick) + 2) // 3)))
for k, f in enumerate(pick):
    sheet.paste(f, ((k % 3) * w, (k // 3) * h))
sheet.save(os.path.join(HERE, "seq", name + "_sheet.jpg"), quality=85)


def foam_mask(im):
    a = np.asarray(im).astype(np.float32)
    lum = a.mean(2)
    sat = a.max(2) - a.min(2)
    return ((lum > 150) & (sat < 60)).astype(np.float32)


def shift(a, b):
    fa, fb = np.fft.fft2(a - a.mean()), np.fft.fft2(b - b.mean())
    r = fa * np.conj(fb)
    r /= np.abs(r) + 1e-6
    c = np.fft.ifft2(r).real
    y, x = np.unravel_index(np.argmax(c), c.shape)
    if y > c.shape[0] // 2: y -= c.shape[0]
    if x > c.shape[1] // 2: x -= c.shape[1]
    return -x, -y, float(c.max())


lines = []
masks = [foam_mask(f) for f in small]
for i in range(len(masks) - 1):
    dx, dy, peak = shift(masks[i], masks[i + 1])
    lines.append("%3d->%3d  foam px %6d  shift %4d %4d  peak %.3f" % (i, i + 1, int(masks[i].sum()), dx, dy, peak))
open(os.path.join(HERE, "seq", name + "_shift.txt"), "w").write("\n".join(lines) + "\n")
print("\n".join(lines))
