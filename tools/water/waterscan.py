"""python waterscan.py [presets...] [--shots] [--old] [--map=<map file>]: the water at set levels, checked by machine.

--map: another map (e.g. "6 Player Tribes Unite.lvl"); its results go to scan_<map>/, its views from
scan_views_<map>.json if there is one (else top-down over the whole map).

Presets (the water level by the weather, for tests): normal, tide_a, tide_b (3 m tides half a cycle apart), drought1 (-1.2 m),
drought2 (-2.4 m), flood1 (+1.5 m), flood2 (+2.4 m); default all.

For each preset the game runs once with the water field (WKB_WATER_FIELD; --old: the tile quads)
and its checker on (WKB_FIELD_CHECK, WKB_FIELD_DUMP):
  - BOUNDARY: an outer corner of the water over the ground (the water would end in the air),
  - WALL: two neighbouring corners both over the ground with a step of 1.5 m or more,
and writes scan/<preset>_field.png, a top-down map of the whole field (blue water by depth, sand
dry, red boundary faults, magenta walls), and scan/report.txt.
--shots: also top-down and oblique renders over every water area, scan/<preset>_NN.jpg, with the
straight-edge detector (runs of the water's outline along the image axes, which top-down
yaw-0 views line up with the tiles) marked in red.
"""
import json, os, re, struct, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = os.environ.get("EXE", r"C:\Dev\builds\water-17-9-exe5\wkbai.exe")
MAPARG = next((a[6:] for a in sys.argv if a.startswith("--map=")), None)
TAG = re.sub(r"[^A-Za-z0-9]+", "_", MAPARG.rsplit(".", 1)[0]) if MAPARG else ""
OUT = os.path.join(HERE, "scan_" + TAG if TAG else "scan")
if MAPARG:
    os.environ["MAP"] = MAPARG
PRESETS = {
    "normal":    dict(hour=10, weather=0, env=[["season", 0.5], ["tides", 0]]),
    "tide_a":    dict(hour=10, weather=0, env=[["season", 0.5], ["tides", 1], ["tideRange", 3], ["tideLag", 0]]),
    "tide_b":    dict(hour=10, weather=0, env=[["season", 0.5], ["tides", 1], ["tideRange", 3], ["tideLag", 0.5]]),
    "drought1":  dict(hour=14, weather=9, env=[["season", 1.5], ["tides", 0], ["waterRise", -1.2]]),
    "drought2":  dict(hour=14, weather=9, env=[["season", 1.5], ["tides", 0], ["waterRise", -2.4]]),
    "flood1":    dict(hour=11, weather=3, env=[["season", 0.5], ["tides", 0], ["waterRise", 1.5]]),
    "flood2":    dict(hour=11, weather=3, env=[["season", 1.5], ["tides", 0], ["waterRise", 2.4]]),
    # (more weathers, not in the default list: run them by name or with --all)
    "night_flood": dict(hour=23, weather=2, env=[["season", 0.5], ["tides", 0], ["waterRise", 1.5]]),
    "dawn_flood":  dict(hour=6, weather=3, env=[["season", 0.5], ["tides", 0], ["waterRise", 2.4]]),
    "winter":      dict(hour=12, weather=6, env=[["season", 3.5], ["tides", 0], ["waterRise", 0]], osenv={"WKB_TEST_SNOWCOVER": "0.8", "WKB_TEST_ICE": "0.4"}),
    "winter_ice":  dict(hour=12, weather=7, env=[["season", 3.6], ["tides", 0], ["waterRise", -1.2]], osenv={"WKB_TEST_SNOWCOVER": "1", "WKB_TEST_ICE": "1"}),
    # (17.9's play test 18 game, 07:46 spring, flood +0.8 m, the tide falling)
    "pt18":        dict(hour=7.77, weather=0, env=[["season", 0.3], ["tides", 1], ["tideRange", 3], ["tideLag", 0.2], ["waterRise", 0.8], ["wind", 1], ["windFrom", 14], ["windStrength", 2]]),
    # (play test 18 G4: the streams round the 28 m lake at a small flood)
    "g4_0":  dict(hour=12, weather=0, env=[["season", 0.5], ["tides", 0], ["waterRise", 0.0]]),
    "g4_05": dict(hour=12, weather=0, env=[["season", 0.5], ["tides", 0], ["waterRise", 0.5]]),
    # (play test 18: heatwave, low water -0.7 m, the tide near its low)
    "lowtide": dict(hour=12.75, weather=9, env=[["season", 1.5], ["tides", 1], ["tideRange", 3], ["tideLag", 0.5], ["waterRise", -0.7], ["wind", 1], ["windFrom", 13], ["windStrength", 2]]),
    # (play test 18: 10:00, heavy rain, flood +0.8 m, the tide falling, a WSW gale)
    "pt18rain": dict(hour=10.0, weather=3, env=[["season", 0.3], ["tides", 1], ["tideRange", 3], ["tideLag", 0.2], ["waterRise", 0.8], ["wind", 1], ["windFrom", 14], ["windStrength", 5]]),
    # (play test 18: harsh drought, low water -2.2 m, the 28 m lake's outlet channel)
    "drought22": dict(hour=12, weather=9, env=[["season", 1.5], ["tides", 0], ["waterRise", -2.2]]),
    # (17.9's cliff-foot check: 10:00, heatwave, flood +0.8 m)
    "pt18heat": dict(hour=10.0, weather=8, env=[["season", 0.3], ["tides", 1], ["tideRange", 3], ["tideLag", 0.2], ["waterRise", 0.8], ["wind", 1], ["windFrom", 14], ["windStrength", 2]]),
    # (play test 18 fifth batch: a strong wind at noon, clear; and a harsh drought at the sea fall)
    "lakewind": dict(hour=12.0, weather=0, env=[["season", 0.5], ["tides", 0], ["wind", 1], ["windFrom", 10], ["windStrength", 4]]),
    "dry_sw":   dict(hour=12.0, weather=9, env=[["season", 1.5], ["tides", 0], ["waterRise", -2.2], ["wind", 1], ["windFrom", 10], ["windStrength", 4]]),
    "pt18mud": dict(hour=7.77, weather=3, env=[["season", 0.3], ["tides", 1], ["tideRange", 3], ["tideLag", 0.2], ["waterRise", 0.8]]),
    "night_tide":  dict(hour=1, weather=0, env=[["season", 1.5], ["tides", 1], ["tideRange", 3], ["tideLag", 0.25]]),
    # (not in the default list: the flood under a clear sky, to tell the water's look from the rain's)
    "flood2_clear": dict(hour=11, weather=0, env=[["season", 1.5], ["tides", 0], ["waterRise", 2.4]]),
}
DEFAULT = ["normal", "tide_a", "tide_b", "drought1", "drought2", "flood1", "flood2"]
OPTS = {"waterSetting": 7, "wetSurfaces": 2, "edgeFog": False, "farLandTextures": False, "leafScattering": True, "hiddenWindow": True, "tiltShift": 0}


def want_rise(preset):
    return dict(PRESETS[preset]["env"]).get("waterRise", 0.0)


def run(prefix, preset, cams, extra_env):
    """one run; again (up to 3 times) if the water was not at the preset's level when it ended"""
    for attempt in range(3):
        log = run_once(prefix, preset, cams, dict(extra_env, WKB_FIELD_CHECK="1"))
        rises = re.findall(r"FIELD CHECK rise ([-\d.]+)", log)
        if not rises or abs(float(rises[-1]) - want_rise(preset)) < 0.02:  # (no field, no check)
            return log
        print("  %s: water at %s, not %.2f; again" % (prefix, rises[-1] if rises else "?", want_rise(preset)))
    return log


def run_once(prefix, preset, cams, extra_env):
    p = PRESETS[preset]
    env = dict(os.environ, EXE=EXE, HOUR=str(p["hour"]), WEATHER=str(p["weather"]), OBLX=json.dumps(OPTS),
               ENVX=json.dumps(p["env"]), LIMIT=os.environ.get("LIMIT", "2400"), WKB_MUD_NOW="1", WKB_LEVEL_NOW="1", **p.get("osenv", {}), **extra_env)
    subprocess.run([sys.executable, "-I", os.path.join(HERE, "obl.py"), prefix, json.dumps(cams)], env=env,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return open(os.path.join(HERE, prefix + ".log"), errors="replace").read()


def field_map(binpath, faults, png):
    with open(binpath, "rb") as f:
        vw, vh = struct.unpack("<II", f.read(8))
        out = np.frombuffer(f.read(vw * vh * 16), dtype=np.float32).reshape(vh, vw, 4)
        mesh = np.frombuffer(f.read(vw * vh), dtype=np.uint8).reshape(vh, vw)
    d = out[:, :, 0] - out[:, :, 2]
    img = np.zeros((vh, vw, 3), np.uint8)
    img[:] = (150, 130, 90)
    wet = (d > 0.02) & (mesh > 0)
    shade = np.clip(d / 3.0, 0, 1)
    img[wet] = np.stack([20 + 40 * (1 - shade[wet]), 60 + 80 * (1 - shade[wet]), 140 + 100 * (1 - shade[wet])], -1).astype(np.uint8)
    flood = (out[:, :, 1] > 0.5) & wet
    img[flood] = (90, 110, 60)
    im = Image.fromarray(img[::-1]).resize((vw * 2, vh * 2), Image.NEAREST)  # north up
    dr = ImageDraw.Draw(im)
    for kind, cx, cz in faults:
        y = (vh - 1 - cz) * 2
        dr.ellipse([cx * 2 - 4, y - 4, cx * 2 + 4, y + 4], outline={"BOUNDARY": (255, 0, 0), "WALL": (255, 0, 255), "SKIRT": (255, 255, 0)}[kind], width=2)
    im.save(png)
    return int(wet.sum())


def straight_runs(img, mask_rgb_pred, min_run=40):
    """runs of the water's outline along the image axes, as (x0, y0, x1, y1)"""
    a = np.asarray(img).astype(int)
    m = mask_rgb_pred(a)
    edge_h = m[:, 1:] != m[:, :-1]
    edge_v = m[1:, :] != m[:-1, :]
    runs = []
    for y in range(edge_v.shape[0]):  # horizontal outline: a row where the mask changes to the next row
        row = edge_v[y]
        x = 0
        while x < row.size:
            if row[x]:
                s = x
                while x < row.size and row[x]:
                    x += 1
                if x - s >= min_run:
                    runs.append((s, y, x, y))
            x += 1
    for x in range(edge_h.shape[1]):
        col = edge_h[:, x]
        y = 0
        while y < col.size:
            if col[y]:
                s = y
                while y < col.size and col[y]:
                    y += 1
                if y - s >= min_run:
                    runs.append((x, s, x, y))
            y += 1
    return runs


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    presets = args or (list(PRESETS) if "--all" in sys.argv else DEFAULT)
    shots = "--shots" in sys.argv
    old = "--old" in sys.argv
    os.makedirs(OUT, exist_ok=True)
    report = []
    vf = os.path.join(HERE, "scan_views_%s.json" % TAG if TAG else "scan_views.json")
    views = json.load(open(vf)) if shots and os.path.exists(vf) else []
    for pr in presets:
        dump = os.path.join(OUT, pr)
        env = {"WKB_FIELD_CHECK": "1", "WKB_FIELD_DUMP": dump}
        if not old:
            env["WKB_WATER_FIELD"] = "1"
        # (top-down tinted views for the straight-edge detector, natural oblique views to look at)
        cams = [v for v in views] if views else [[1262, 600, 1150, -1.55, 0]]
        log = run("ws_" + (TAG + "_" if TAG else "") + pr, pr, cams, env)
        checks = re.findall(r"FIELD CHECK rise ([-\d.]+): (\d+) boundary corners over the ground, (\d+) walls, (\d+) skirts", log)
        last = checks[-1] if checks else ("?", "?", "?", "?")
        # (the faults at the last rise checked: the level eases to the preset's over the run)
        faults = [(k, int(x), int(z)) for k, r, x, z in re.findall(r"FIELD (BOUNDARY|WALL|SKIRT) rise ([-\d.]+) at (\d+) (\d+)", log) if r == last[0]]
        lines = [l for l in re.findall(r"FIELD (?:BOUNDARY|WALL|SKIRT) rise ([-\d.]+ .*)", log) if l.startswith(last[0] + " ")]
        binp = os.path.join(OUT, pr + ".bin")
        wet = field_map(binp, faults, os.path.join(OUT, pr + "_field.png")) if os.path.exists(binp) else 0
        report.append("%-10s rise %s: %s boundary faults, %s walls, %s skirts, %d wet corners" % (pr, last[0], last[1], last[2], last[3], wet))
        report += ["    " + l for l in lines[:20]]
        if shots:
            for i, v in enumerate(views):
                src = os.path.join(HERE, "shots", "ws_%s%s_%d.bmp" % (TAG + "_" if TAG else "", pr, i))
                if not os.path.exists(src):
                    continue
                im = Image.open(src).convert("RGB")
                im.save(os.path.join(OUT, "%s_%02d.jpg" % (pr, i)), quality=85)
                os.remove(src)
        print(report[-1 - min(20, len(lines))])
    open(os.path.join(OUT, "report.txt"), "w").write("\n".join(report) + "\n")
    print("\n".join(report))


if __name__ == "__main__":
    main()
