"""python strip.py <name> <step> <x0,y0,x1,y1 as fractions> [cols] [count]: a crop of seq/<name>/fNNN.jpg every
<step> frames, in a grid -> seq/<name>_strip.jpg (frame index printed in each cell)."""
import os, sys
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
name, step = sys.argv[1], int(sys.argv[2])
box = [float(v) for v in sys.argv[3].split(",")]
cols = int(sys.argv[4]) if len(sys.argv) > 4 else 5
count = int(sys.argv[5]) if len(sys.argv) > 5 else 20
d = os.path.join(HERE, "seq", name)
files = sorted(f for f in os.listdir(d) if f.startswith("f") and f.endswith(".jpg"))[::step][:count]
cells = []
for f in files:
    im = Image.open(os.path.join(d, f)).convert("RGB")
    w, h = im.size
    c = im.crop((int(box[0] * w), int(box[1] * h), int(box[2] * w), int(box[3] * h)))
    c.thumbnail((560, 560))
    ImageDraw.Draw(c).text((4, 4), f, fill=(255, 255, 0))
    cells.append(c)
cw, ch = cells[0].size
rows = (len(cells) + cols - 1) // cols
sheet = Image.new("RGB", (cw * cols, ch * rows))
for k, c in enumerate(cells):
    sheet.paste(c, ((k % cols) * cw, (k // cols) * ch))
sheet.save(os.path.join(HERE, "seq", name + "_strip.jpg"), quality=85)
print(len(cells), "cells")
