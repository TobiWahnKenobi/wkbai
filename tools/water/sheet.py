"""python sheet.py <scan dir> <preset> [out]: the preset's shots in one 3-column sheet (960 px per shot)"""
import sys, os, glob
from PIL import Image, ImageDraw
d, pr = sys.argv[1], sys.argv[2]
files = sorted(glob.glob(os.path.join(d, pr + "_[0-9][0-9].jpg")))
W, H = 960, 540
cols = 3
rows = (len(files) + cols - 1) // cols
sheet = Image.new("RGB", (W * cols, H * rows), (0, 0, 0))
for i, f in enumerate(files):
    im = Image.open(f).resize((W, H))
    ImageDraw.Draw(im).text((10, 10), os.path.basename(f), fill=(255, 255, 0))
    sheet.paste(im, ((i % cols) * W, (i // cols) * H))
out = sys.argv[3] if len(sys.argv) > 3 else os.path.join(d, pr + "_sheet.jpg")
sheet.save(out, quality=88)
print(out)
