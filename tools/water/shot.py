"""One Extend-map screenshot from a detached benchmark run.

python -I shot.py <exe> <name> <settings json> [map] [camera json]
Writes shots/<name>.bmp (the last camera hold) and <name>.json / <name>.log.
The map defaults to the ocean map "8 Player Continent.lvl", the camera to [50,40,50,-0.35,0.8].
Clouds and cloud shadows are off, so runs compare.
"""
import json
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
exe, name = sys.argv[1], sys.argv[2]
extra = json.loads(sys.argv[3]) if len(sys.argv) > 3 else {}
level = sys.argv[4] if len(sys.argv) > 4 else "8 Player Continent.lvl"
cam = json.loads(sys.argv[5]) if len(sys.argv) > 5 else [50, 40, 50, -0.35, 0.8]  # null: the save's own camera
WARM, HOLD = 120, 30

cfg = dict(json.load(open(os.environ.get("CFG", r"C:\Dev\wkbre2\build\wkbai\RelWithDebInfo\wkconfig.json"), encoding="utf-8")))
src_redata = os.path.join(os.path.dirname(exe), "..", "..", "..", "redata")
if os.path.isdir(src_redata):
    shutil.copytree(src_redata, os.path.join(HERE, "redata"), dirs_exist_ok=True)
os.makedirs(os.path.join(HERE, "shots"), exist_ok=True)
for k in ("waterLevel", "waterQuality", "waterSurface", "waterDetail", "waterSetting"):
    cfg.pop(k, None)
cfg.update({
    "gamePath": r"C:\Games\Steam\steamapps\common\Warrior Kings Battles",
    "userPath": os.path.join(HERE, "user").replace("\\", "/"),
    "musicEnabled": False, "vsync": False, "displayMode": 0,
    "windowWidth": 1920, "windowHeight": 1080, "tiltShift": 0.0,
    **({} if os.environ.get("CLOUDS") else {"dynamicClouds": 0, "cloudShadows": False}),
    "benchmark": {"saveGame": level, "warmupFrames": WARM,
                  "frames": HOLD * (len(cam) if cam and isinstance(cam[0], list) else 1) + 20, "paused": True,
                  **({"cameras": cam if isinstance(cam[0], list) else [cam], "cameraHold": HOLD} if cam is not None else {}),
                  "screenshot": os.path.join(HERE, "shots", name + ".bmp").replace("\\", "/"),
                  "report": os.path.join(HERE, name + ".json").replace("\\", "/")},
})
bx = extra.pop("benchmarkExtra", None)
cfg.update(extra)
if bx:
    cfg["benchmark"].update(bx)
with open(os.path.join(HERE, "wkconfig.json"), "w", encoding="utf-8") as f:
    json.dump(cfg, f, indent=1)
log = open(os.path.join(HERE, name + ".log"), "w")
p = subprocess.Popen([exe], cwd=HERE, stdout=log, stderr=subprocess.STDOUT,
                     creationflags=subprocess.DETACHED_PROCESS | subprocess.CREATE_NO_WINDOW)
deadline = time.time() + int(os.environ.get("LIMIT", "300"))
while p.poll() is None and time.time() < deadline:
    time.sleep(1)
if p.poll() is None:
    p.kill()
    print(name, "killed after timeout")
else:
    print(name, "exit", p.returncode)
