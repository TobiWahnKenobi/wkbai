"""python rise_bench.py <name> [sync]: a flood rising to +2.4 m over 900 frames, the frame times (the field's cost while the water rises)"""
import json, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
name = sys.argv[1]
opts = {"waterSetting": 7, "wetSurfaces": 2, "edgeFog": False, "farLandTextures": False, "hiddenWindow": True, "tiltShift": 0,
        "benchmarkExtra": {"warmupFrames": 5, "frames": 900}}
env = dict(os.environ, EXE=os.environ.get("EXE", r"C:\Dev\builds\water-17-9-exe5\wkbai.exe"), HOUR="11", WEATHER="3",
           OBLX=json.dumps(opts), ENVX=json.dumps([["season", 0.5], ["tides", 0], ["waterRise", 2.4]]), LIMIT="900")
env.pop("WKB_LEVEL_NOW", None); env.pop("WKB_FIELD_CHECK", None)
if len(sys.argv) > 2:
    env["WKB_FIELD_SYNC"] = "1"
subprocess.run([sys.executable, "-I", os.path.join(HERE, "obl.py"), name, json.dumps([[1400, 170, 760, -0.9, 3.1416]])], env=env,
               stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
log = open(os.path.join(HERE, name + ".log"), errors="replace").read()
print([l for l in log.splitlines() if "Benchmark:" in l and "frames" in l])
