"""python pick_views.py <scan dir> <out json> [n]: cameras over the windows with the most shoreline in the field dump (normal.bin), spread over the map"""
import json, struct, sys, numpy as np
d, out = sys.argv[1], sys.argv[2]
n = int(sys.argv[3]) if len(sys.argv) > 3 else 8
EDGE = 142
f = open(d + "/normal.bin", "rb"); vw, vh = struct.unpack("<II", f.read(8))
o = np.frombuffer(f.read(vw * vh * 16), np.float32).reshape(vh, vw, 4)
wet = (o[:, :, 0] - o[:, :, 2]) > 0.02
shore = wet & ~(np.roll(wet, 1, 0) & np.roll(wet, -1, 0) & np.roll(wet, 1, 1) & np.roll(wet, -1, 1))
W = 30
score = np.zeros(((vh + W - 1) // W, (vw + W - 1) // W))
for z in range(score.shape[0]):
    for x in range(score.shape[1]):
        score[z, x] = shore[z * W:(z + 1) * W, x * W:(x + 1) * W].sum()
cams = []
used = np.zeros_like(score, bool)
for k in range(n):
    s = np.where(used, -1, score)
    z, x = np.unravel_index(np.argmax(s), s.shape)
    if s[z, x] <= 0:
        break
    used[max(0, z - 2):z + 3, max(0, x - 2):x + 3] = True
    cx, cz = (x + 0.5) * W, (z + 0.5) * W
    wx, wz = (cx - EDGE) * 5, (cz - EDGE) * 5
    gy = float(o[int(cz), int(cx), 2])
    # (alternately top-down and oblique, looking north then south)
    if k % 2 == 0:
        cams.append([round(wx), round(gy + 160), round(wz), -1.5, 0])
    else:
        # (above the higher ground of the camera's spot and the target: guessed cameras went inside hills)
        cz2 = min(vh - 1, int(cz + 18))
        gy2 = float(o[max(0, cz2 - 3):cz2 + 4, max(0, int(cx) - 3):int(cx) + 4, 2].max())
        cams.append([round(wx), round(max(gy, gy2) + 70), round(wz + 90), -0.7, 3.1416])
json.dump(cams, open(out, "w"))
print(cams)
