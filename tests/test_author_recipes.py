"""The map-authoring kit's worked examples (tools/agent/examples) built end to end, headless, through
the wkbai-author MCP server as an agent drives it (tools/agent/run_recipe.py), without the in-game
shots. Each must build with no failed call, check with 0 errors and 0 water faults and every
fairness ratio met; the Fallen City must derive its oceanic climate and the Nile Valley the river
oasis with an annual flood (the one exception to "every stream from a spring": a river from beyond
the map).

Run: python tests/test_author_recipes.py
    (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the game folder)
Prints "AUTHORRECIPE <name> 1/0 <what>" per example and "AUTHORRECIPE all 1/0"; exits 1 on a failure.
"""
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXE = Path(os.environ.get('WKBRE2_EXE', REPO / 'build' / 'wkbai' / 'RelWithDebInfo' / 'wkbai.exe'))
GAME = os.environ.get('WKB_GAME_DATA', r'C:\Dev\wkb-orig')
AGENT = REPO / 'tools' / 'agent'

# (recipe, the climate it must derive, the least annual flood in m)
CASES = [('nile_valley.json', 'river oasis', 1.0), ('fallen_city.json', 'oceanic', None)]
FAIR = {'Gold': 1.0, 'Stone': 1.0, 'Wood': 0.9, 'nearestBaseM': 0.8}


def first_json(path):
    text = Path(path).read_text(encoding='utf-8')
    return json.JSONDecoder().raw_decode(text)[0]


def run_case(work, recipe, want_climate, least_flood):
    out = Path(work) / 'out' / Path(recipe).stem
    r = subprocess.run([sys.executable, '-I', str(AGENT / 'run_recipe.py'), str(AGENT / 'examples' / recipe),
                        '--game-path', GAME, '--exe', str(EXE), '--work', str(Path(work) / 'mcp'), '--out', str(out),
                        '--skip', 'preview'], capture_output=True, text=True, timeout=3600)
    if r.returncode != 0:
        return False, 'a call failed: ' + (r.stdout[-600:] + r.stderr[-600:]).replace('\n', ' ')
    check = first_json(next(out.glob('*_check.json')))
    desc = first_json(next(out.glob('*_describe_map.json')))
    water = first_json(next(out.glob('*_water_report.json')))['water']
    errors = check['summary'].get('errors', 0)
    faults = water['summary'].get('faults', 0)
    ratios = check['fairness']['ratios']
    unfair = [k for k, least in FAIR.items() if k in ratios and ratios[k]['ratio'] < least]
    climate = desc.get('climate', {})
    flood = climate.get('annualFloodM', 0.0)
    ok = errors == 0 and faults == 0 and not unfair and climate.get('derived') == want_climate \
        and (least_flood is None or flood >= least_flood)
    what = 'errors %d, water faults %d, unfair %s, derived %s (wanted %s), flood %.1f m, %s' % (
        errors, faults, unfair or 'none', climate.get('derived'), want_climate, flood, climate.get('description', ''))
    return ok, what


def main():
    if not EXE.is_file():
        print('AUTHORRECIPE all 0 (no wkbai.exe at %s)' % EXE)
        return 1
    work = tempfile.mkdtemp(prefix='wkbai-recipes-')
    bad = 0
    try:
        for recipe, climate, flood in CASES:
            ok, what = run_case(work, recipe, climate, flood)
            print('AUTHORRECIPE %s %d %s' % (Path(recipe).stem, 1 if ok else 0, what))
            sys.stdout.flush()
            bad += not ok
    finally:
        shutil.rmtree(work, ignore_errors=True)
    print('AUTHORRECIPE all %d' % (1 if bad == 0 else 0))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
