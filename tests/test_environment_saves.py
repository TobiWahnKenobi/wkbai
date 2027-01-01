"""Saves, recordings and lockstep joins of games with the environment on (wkbai/Environment.h, Climate.h,
Lodging): days, seasons, weather, wind and tides at their fastest, so that a short game goes through all
of them. Each test is wkbai's LockstepSnapshot unit test with those lobby settings (the null renderer,
its own user folder): a game is played, saved half way and loaded; the loaded game must play the same
game as the one that went on (the lockstep state hash at every step), a save of the loaded game must
hold the same, and the recording from the save must replay without a step that differs. The human
games are also saved 20 times on their way ("often"), each save loaded and played on for 75 steps while
men are sent across the map: what the game works out once a second (the ice, the currents, the tide and
the ways round them) must be there from a loaded game's first step.

    test_subarctic    two humans, 62 N, from autumn on: snow, ice that breaks, farmers without work
    test_monsoon      two humans, 15 N: a dry and a wet season, rivers that rise
    test_tides        three humans on 3 Isles: ebb and flood
    test_from_map     two Lua Generals, the climate worked out from the map
    test_fog          three humans on 3 Isles with the kinds of fog; test_fog_lua: two Lua Generals, some held
    test_ministries   two Lua Generals with the AI's ministries, tactics by the weather, ships, tribes
    test_ships        three Lua Generals on 3 Isles with ships and ministries, 20 saves on the way
    test_classic      two Lua Generals, seasons without a climate, king piece, shared sight
    test_gap          a save between the environment's update and the AI's look at the weather (WKB_TEST=SaveGap)
    test_noticed      the subarctic game with those states spoiled in the 20 saves: it must fail
    test_old_nextweather  the monsoon game, the 20 saves' "nextweather" line without its season (as saves
                      from before 2026-12-31 have it): they load and play the same game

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
    def play(self, who, climate_name, more=None, fails=False, **settings):
        settings = dict(FAST, **settings)
        root = Path(tempfile.mkdtemp(prefix='wkbai_envsave_'))
        cfg = {who: True, 'at': 5000 if who == 'humans' else 4000, 'steps': 4000 if who == 'humans' else 3000,
               'settings': settings, 'often': 20 if who == 'humans' else 0, **(more or {})}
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
        if fails:
            self.assertRegex(said, r'often: \d+ saves loaded, [1-9]', f'{root}\n{said}')
        else:
            self.assertIn('SNAPSHOT all ok', said, f'{root}\n{said}')
        # the settings were the game's (a setting's name that is gone would test nothing)
        save = next(root.rglob('wkbai snapshot mid.sav')).read_bytes().decode('latin-1').splitlines()
        for name in ('seasons', 'wind', 'tides', 'peasantsSleep', 'farmersWinter', 'riverCurrents', 'breakingIce'):
            self.assertIn(f'{name}=1', save, root)
        self.assertEqual('fogKinds=1' in save, 'fogKinds' in settings, root)
        if climate_name:
            self.assertRegex(text, 'ENVIRONMENT climate: ' + climate_name, root)
        shutil.rmtree(root, ignore_errors=True)
        return save, said

    def test_subarctic(self):
        self.play('humans', 'Subarctic', climate=SUBARCTIC, latitude=62, startSeason=2)

    def test_monsoon(self):
        self.play('humans', 'Monsoon', climate=MONSOON, latitude=15)

    def test_tides(self):
        self.play('humans', r'\w', more={'level': '3 Player 3 Isles.lvl', 'players': 3}, climate=FROM_MAP, latitude=45)

    def test_fog(self):
        # the kinds of fog: the sight by place from a loaded game's first step
        self.play('humans', 'Temperate oceanic|Oceanic', more={'level': '3 Player 3 Isles.lvl', 'players': 3}, climate=1, latitude=52,
                  startSeason=2, fogKinds=1)

    def test_fog_lua(self):
        self.play('lua', None, climate=0, fogKinds=1, fogMorning=80, fogHills=60)

    def test_noticed(self):
        self.play('humans', 'Subarctic', more={'oftenWithout': ['onterrain ', 'F '], 'replay': False, 'chain': False},
                  fails=True, climate=SUBARCTIC, latitude=62, startSeason=2)

    def test_old_nextweather(self):
        save, said = self.play('humans', 'Monsoon', more={'oftenCut': ['nextweather ']}, climate=MONSOON, latitude=15)
        # (the line has its season now, and the 20 saves lost it: else this tests nothing)
        self.assertTrue(any(len(line.split()) == 3 for line in save if line.startswith('nextweather ')), save[:5])
        self.assertRegex(said, r'often: [1-9]\d* lines cut after "nextweather "', said)

    def test_gap(self):
        root = Path(tempfile.mkdtemp(prefix='wkbai_envsave_'))
        os.environ['WKB_TEST'] = 'SaveGap'
        try:
            one = tm.Instance(root, 'Gap', {'test': True})
        finally:
            del os.environ['WKB_TEST']
        try:
            one.proc.wait(timeout=600)
        finally:
            text = one.text()
            one.stop()
        said = '\n'.join(line[:300] for line in text.splitlines() if line.startswith('SAVEGAP'))
        self.assertIn('SAVEGAP all ok', said, f'{root}\n{said}')
        shutil.rmtree(root, ignore_errors=True)

    def test_from_map(self):
        self.play('lua', r'\w', climate=FROM_MAP, latitude=55, startSeason=3)

    def test_ministries(self):
        self.play('lua', r'\w', climate=2, aiMinistries=1, aiWeather=1, aiNaval=1, aiVision=1, barbarianTribes=1)

    def test_ships(self):
        self.play('lua', r'\w', more={'level': '3 Player 3 Isles.lvl', 'players': 3, 'often': 20},
                  climate=FROM_MAP, latitude=45, aiMinistries=1, aiNaval=1)

    def test_classic(self):
        self.play('lua', None, climate=0, kingPiece=1, teamReconnaissance=1)


if __name__ == '__main__':
    unittest.main()
