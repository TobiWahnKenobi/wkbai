"""python td.py <preset> <name> '<cams json>': shots at a waterscan preset (field on) -> shots/<name>_N.bmp -> scan/<name>_N.jpg"""
import sys, json, os
sys.argv = [sys.argv[0]] + sys.argv[1:]
import waterscan as ws
from PIL import Image
pr, name, cams = sys.argv[1], sys.argv[2], json.loads(sys.argv[3])
ws.run(name, pr, cams, {"WKB_WATER_FIELD": "1"})
for i in range(len(cams)):
    src = os.path.join(ws.HERE, "shots", ("%s_%d.bmp" % (name, i)) if len(cams) > 1 else name + ".bmp")
    if os.path.exists(src):
        Image.open(src).convert("RGB").save(os.path.join(ws.HERE, "scan", "%s_%d.jpg" % (name, i)), quality=85); os.remove(src)
        print("scan/%s_%d.jpg" % (name, i))
