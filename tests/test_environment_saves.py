"""Saves, recordings and lockstep joins of games with the environment on (wkbai/Environment.h, Climate.h,
Lodging): days, seasons, weather, wind and tides at their fastest, so that a short game goes through all
of them. Each test is wkbai's LockstepSnapshot unit test with those lobby settings (the null renderer,
its own user folder): a game is played, saved half way and loaded; the loaded game must play the same
game as the one that went on (the lockstep state hash at every step), a save of the loaded game must
hold the same, and the recording from the save must replay without a step that differs.

    test_subarctic    two humans, 62 N, from autumn on: snow, ice that breaks, farmers without work
    test_monsoon      two humans, 15 N: a dry and a wet season, rivers that rise
    test_from_map     two Lua Generals, the climate worked out from the map
    test_ministries   two Lua Generals with the AI's ministries, tactics by the weather, ships, tribes
    test_classic      two Lua Generals, seasons without a climate, king piece, shared sight

The tests don't depend on each other: they can run at the same time.
Run: python tests/test_environment_saves.py [-v]   (WKBRE2_EXE overrides wkbai.exe, WKB_GAME_DATA the game folder)
"""
import os
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_matchmaking as tm  # noqa: E402

FAST = dict(dayNight=1, dayLength=1, seasons=1, seasonLength=1, weatherSpring=3, weatherSummer=3, weatherAutumn=3,
            weatherWinter=3, weatherStability=4, weatherMinChange=1, weatherMaxChange=1, wind=1, windVeers=1,
            windEffects=1, tides=1, farmersWinter=1, peasantsSleep=1, riverCurrents=1, breakingIce=1)
# as wkbai/Climate.h's
MONSOON, SUBARCTIC, FROM_MAP = 7, 9, 10


class EnvironmentSavesTest(unittest.TestCase):
    def play(self, who, climate_name, **settings):
        settings = dict(FAST, **settings)
        root = Path(tempfile.mkdtemp(prefix='wkbai_envsave_'))
        cfg = {who: True, 'at': 5000 if who == 'humans' else 4000, 'steps': 4000 if who == 'humans' else 3000,
               'settings': settings}
        os.environ['WKB_TEST'] = 'LockstepSnapshot'
        try:
            one = tm.Instance(root, 'Env', {'test': True, 'lockstepSnapshot': cfg})
        finally:
            del os.environ['WKB_TEST']
        try:
            one.proc.wait(timeout=1500)
        finally:
            text = one.text()
            one.stop()
        said = '\n'.join(line[:300] for line in text.splitlines() if line.startswith('SNAPSHOT'))
        self.assertIn('SNAPSHOT all ok', said, f'{root}\n{said}')
        # the settings were the game's (a setting's name that is gone would test nothing)
        save = next(root.rglob('wkbai snapshot mid.sav')).read_bytes().decode('latin-1').splitlines()
        for name in ('seasons', 'wind', 'tides', 'peasantsSleep', 'farmersWinter', 'riverCurrents', 'breakingIce'):
            self.assertIn(f'{name}=1', save, root)
        if climate_name:
            self.assertRegex(text, 'ENVIRONMENT climate: ' + climate_name, root)
        shutil.rmtree(root, ignore_errors=True)

    def test_subarctic(self):
        self.play('humans', 'Subarctic', climate=SUBARCTIC, latitude=62, startSeason=2)

    def test_monsoon(self):
        self.play('humans', 'Monsoon', climate=MONSOON, latitude=15)

    def test_from_map(self):
        self.play('lua', r'\w', climate=FROM_MAP, latitude=55, startSeason=3)

    def test_ministries(self):
        self.play('lua', r'\w', climate=2, aiMinistries=1, aiWeather=1, aiNaval=1, aiVision=1, barbarianTribes=1)

    def test_classic(self):
        self.play('lua', None, climate=0, kingPiece=1, teamReconnaissance=1)


if __name__ == '__main__':
    unittest.main()
