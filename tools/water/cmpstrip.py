import os, sys
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
a, b, step, box, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), [float(v) for v in sys.argv[4].split(",")], sys.argv[5]
cnt = int(sys.argv[6]) if len(sys.argv) > 6 else 12
rows = []
for n in (a, b):
    d = os.path.join(HERE, "seq", n)
    fs = sorted(f for f in os.listdir(d) if f.startswith("f"))[::step][:cnt]
    cells = []
    for f in fs:
        im = Image.open(os.path.join(d, f)).convert("RGB"); w, h = im.size
        c = im.crop((int(box[0]*w), int(box[1]*h), int(box[2]*w), int(box[3]*h)))
        c = c.resize((c.width*2, c.height*2)) if c.width < 200 else c
        ImageDraw.Draw(c).text((3, 3), n + " " + f, fill=(255, 255, 0)); cells.append(c)
    rows.append(cells)
cw, ch = rows[0][0].size
s = Image.new("RGB", (cw * cnt, ch * 2 + 6), (255, 0, 0))
for r, cells in enumerate(rows):
    for k, c in enumerate(cells): s.paste(c, (k * cw, r * (ch + 6)))
s.save(os.path.join(HERE, "seq", out), quality=88)
