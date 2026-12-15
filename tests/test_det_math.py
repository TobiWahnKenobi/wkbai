"""Lockstep's simulation uses util/DetMath.h's functions (dm::sin, dm::atan2, dm::hypot, ...), the
same to the last bit on every platform; the C library's (std::sin, sinf, std::hypot, ...) can
differ in the last bit between MSVC, glibc and Apple's libm, and a lockstep game would then stop
on a hash mismatch between a Windows and a Linux or Mac player. This test reads the simulation's
source files and fails on a C library call in them (sqrt, floor, ceil, fabs, fmin/fmax, fmod and
ldexp are exact by IEEE 754 and the C standard, and allowed).

A call that is not the simulation's (a log line, a debug view in a simulation file) is allowed
with a comment on its line: // det: not the simulation (why)

Run: python tests/test_det_math.py [-v]      (python tests/test_det_math.py --list: the calls)
"""
import re
import sys
import unittest
from pathlib import Path

SRC = Path(__file__).resolve().parent.parent / 'wkbai'

# the server's game state and what changes it: orders, movement, formations, the AI and its
# ministries, the scripts' values and finders, the environment, the ships
SIM_FILES = [
    'server.cpp', 'ServerLockstep.cpp', 'ServerEnvironment.cpp', 'ServerDiplomacy.cpp', 'ServerChronicle.cpp',
    'ServerSave.cpp', 'Order.cpp', 'MovementController.cpp', 'FormationController.cpp', 'Trajectory.cpp',
    'Pathfinding.h', 'NNSearch.cpp', 'StampdownPlan.cpp', 'TimeManager.cpp', 'PeasantLodging.cpp', 'Naval.cpp', 'Wind.cpp',
    'AIController.cpp', 'AIAdvanced.cpp', 'AIWeather.cpp', 'Ministries.cpp', 'MinistryDiplomacy.cpp',
    'MinistryEconomy.cpp', 'MinistryIntelligence.cpp', 'MinistryTactics.cpp', 'MinistryWar.cpp',
    'gameset/actions.cpp', 'gameset/finder.cpp', 'gameset/position.cpp', 'gameset/values.cpp',
    'gameset/Footprint.cpp', 'gameset/Plan.cpp', 'gameset/ScriptContext.cpp',
    # the sun, the moon and the temperatures (ComputeSun: daylight, the AI's weather); the water a map
    # loads with (Terrain::floodfillWater: the tiles movement reads) and the designed current
    'Environment.cpp', 'terrain.cpp', 'WaterDesign.cpp',
    # the objects' world matrices (CommonGameObject::getWorldMatrix: orders, formations, positions)
    'util/vecmat.cpp', 'common.h',
    # map compiling: every player compiles a map folder from its map.json, and lockstep's map
    # fingerprint compares the results (the checks' and previews' reports may carry "// det:")
    'MapTerrain.cpp', 'MapWater.cpp', 'MapObjects.cpp', 'MapMaterials.cpp', 'MapFolder.cpp',
    # the tide (Tide.h: its level, the per-region map; boats aground, units cut off)
    'Tide.cpp',
    # the climate (Climate.h: derived on the server when a game starts; its seasons, weather, floods)
    'Climate.cpp',
]

FUNCS = ('sin|cos|tan|asin|acos|atan|atan2|sinh|cosh|tanh|exp|exp2|expm1|log|log2|log10|log1p|pow|'
         'hypot|cbrt|erf|erfc|tgamma|lgamma')
# std::sin( / sinf( / a bare sin( (not dm::sin(, not obj.sin(, not mysin()
CALL = re.compile(r'(?<![\w.>:])(?:std::)?(' + FUNCS + r')f?\s*\(|(?<![\w.>])std::(' + FUNCS + r')f?\s*\(')
ALLOW = re.compile(r'//\s*det:')


def strip_strings(line):
    return re.sub(r'"(?:\\.|[^"\\])*"', '""', line)


def calls():
    found = []
    for name in SIM_FILES:
        path = SRC / name
        if not path.exists():
            continue
        in_comment = False
        for no, raw in enumerate(path.read_text(encoding='utf-8', errors='replace').splitlines(), 1):
            line = raw
            if in_comment:
                if '*/' not in line:
                    continue
                line = line.split('*/', 1)[1]
                in_comment = False
            if '/*' in line and '*/' not in line.split('/*', 1)[1]:
                line = line.split('/*', 1)[0]
                in_comment = True
            if ALLOW.search(raw):
                continue
            code = strip_strings(line.split('//', 1)[0])
            for m in CALL.finditer(code):
                found.append('%s:%d: %s' % (name, no, raw.strip()))
                break
    return found


class DetMath(unittest.TestCase):
    def test_files_listed_exist(self):
        missing = [n for n in SIM_FILES if not (SRC / n).exists()]
        self.assertFalse(missing, 'not found (renamed or removed: the list follows): %s' % missing)

    def test_no_c_library_math(self):
        found = calls()
        self.assertFalse(found, '\nC library math in the simulation (use dm:: from util/DetMath.h):\n' + '\n'.join(found))


if __name__ == '__main__':
    if '--list' in sys.argv:
        print('\n'.join(calls()))
        sys.exit(0)
    unittest.main()
