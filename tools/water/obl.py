"""python obl.py <prefix> '<cams json>': shots from the given cameras [x, y, z, pitch, yaw] (env EXE, MAP, WEATHER, ENVX, HOUR)."""
import json, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
EXE = os.environ.get("EXE", r"C:\Dev\builds\water-17-9\wkbai\RelWithDebInfo\wkbai.exe")
p, cams = sys.argv[1], json.loads(sys.argv[2])
json.dump([str(i) for i in range(len(cams))], open(os.path.join(HERE, p + "_names.json"), "w"))
env = dict(os.environ, CFG=r"C:\Dev\wkbre2\build\wkbai\RelWithDebInfo\wkconfig.json", LIMIT=os.environ.get("LIMIT", "900"))
extra = {"benchmarkExtra": {"paused": False, "environmentSet": [
    ["dayNight", 1], ["dayLength", 1440], ["seasons", 1], ["season", 1.5], ["hour", float(os.environ.get("HOUR", "11"))], ["weather", float(os.environ.get("WEATHER", "3"))]] + json.loads(os.environ.get("ENVX", '[["waterRise", 3.0]]'))}}
extra.update(json.loads(os.environ.get("OBLX", "{}")))
subprocess.run([sys.executable, "-I", os.path.join(HERE, "shot.py"), EXE, p, json.dumps(extra), os.environ.get("MAP", "3 Player Fallen City.wkbai"), json.dumps(cams)], env=env)
