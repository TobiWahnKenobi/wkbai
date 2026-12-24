// wkbai - the tests of ebb and tide and of the waves by the wind (Tide.h, WindWaves.h)
// Licensed under the GNU General Public License 3

#include "Tide.h"
#include "WindWaves.h"
#include "Environment.h"
#include "ServerEnvironment.h"
#include "MapWater.h"
#include "MovementController.h"
#include "server.h"
#include "terrain.h"
#include "tags.h"
#include "file.h"
#include "settings.h"
#include "gameset/gameset.h"
#include "gameset/GameObjBlueprint.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>
#include <sstream>
#include <string>

void LoadBCP(const char* fn);

// Ebb and tide (Tide.h):
//  - the shape: two highs a game day; springs at new moon from high water (0) to low water (-1),
//    neaps at the first quarter (-0.315 .. -0.685); the natural moon's high waters later by
//    about 50 minutes a day;
//  - the settings' text: written only with the tides on, read back the same;
//  - on 3 Isles with the tides on at springs: the tide's map (its regions' ranges), the report;
//    a flat (too deep to wade at high water) blocked at high water and walkable at low; a
//    spearman left on it cut off by the flood (harmed, swimming towards the land); a cog on water
//    the ebb leaves too shallow aground; the save's lines saved, loaded and saved again the same;
//    switched off: the sea at the map's level again, the flat blocked.
void Test_Tides()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("TIDES %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	char what[256];
	// ---- the shape ----
	{
		EnvironmentSettings s;
		s.dayLengthMin = 20;
		s.startHour = 0;
		s.moonPhase = 1; // new moon: springs
		const float day = s.dayLengthS();
		auto extremes = [&](float lo, float hi, int& maxima, float& top, float& bottom, float* firstMax = nullptr) {
			maxima = 0;
			top = -10.0f;
			bottom = 10.0f;
			const int n = 2000;
			float a = TideShape(s, lo, 0.0f), b = TideShape(s, lo + (hi - lo) / n, 0.0f);
			for (int i = 2; i <= n; i++) {
				const float t = lo + (hi - lo) * i / n;
				const float c = TideShape(s, t, 0.0f);
				if (b > a && b >= c) {
					maxima++;
					if (firstMax && maxima == 1)
						*firstMax = lo + (hi - lo) * (i - 1) / n;
				}
				top = std::max(top, c);
				bottom = std::min(bottom, c);
				a = b;
				b = c;
			}
		};
		int maxima;
		float top, bottom;
		extremes(day * 0.1f, day * 1.1f, maxima, top, bottom);
		snprintf(what, sizeof(what), "springs (new moon): %d highs a day, from %.3f to %.3f", maxima, top, bottom);
		check(maxima == 2 && top > -0.002f && bottom < -0.998f, what);
		s.moonPhase = 3; // the first quarter: neaps
		extremes(day * 0.1f, day * 1.1f, maxima, top, bottom);
		snprintf(what, sizeof(what), "neaps (first quarter): %d highs a day, from %.3f to %.3f (-0.315 .. -0.685)", maxima, top, bottom);
		check(maxima == 2 && std::fabs(top + 0.315f) < 0.01f && std::fabs(bottom + 0.685f) < 0.01f, what);
		snprintf(what, sizeof(what), "the spring factor: %.2f at new moon, %.2f at the first quarter", (s.moonPhase = 1, TideSpringFactor(s, 0)), (s.moonPhase = 3, TideSpringFactor(s, 0)));
		check(std::fabs((s.moonPhase = 1, TideSpringFactor(s, 0)) - 1.0f) < 0.01f && std::fabs((s.moonPhase = 3, TideSpringFactor(s, 0)) - 0.37f) < 0.01f, what);
		// the natural moon: the high waters 12 h 25 min apart on the mean over a month (each day
		// about 50 minutes later)
		s.moonPhase = 0;
		s.moonStart = 0.0f;
		int highs = 0;
		float first = -1, last = 0;
		{
			const int n = 30 * 400;
			float a = TideShape(s, 0, 0), b = TideShape(s, day / 400, 0);
			for (int i = 2; i <= n; i++) {
				const float tt = day * i / 400.0f, c = TideShape(s, tt, 0);
				if (b > a && b >= c) {
					highs++;
					last = day * (i - 1) / 400.0f;
					if (first < 0)
						first = last;
				}
				a = b;
				b = c;
			}
		}
		const float apart = highs > 1 ? (last - first) / (highs - 1) / day * 24.0f : 0.0f;
		snprintf(what, sizeof(what), "the natural moon: %d high waters in 30 days, %.3f h apart on the mean (12.42)", highs, apart);
		check(std::fabs(apart - 12.42f) < 0.05f, what);
	}
	// ---- the settings' text ----
	{
		EnvironmentSettings s;
		const bool none = s.text().find("tide") == std::string::npos;
		s.apply("tides", 1);
		s.apply("tideRange", 2.0f);
		s.apply("tideLag", 0.25f);
		s.apply("tideRange3", 0.5f);
		s.apply("tideLag1", 0.75f);
		EnvironmentSettings r;
		const std::string text = s.text();
		for (size_t at = 0; at < text.size();) {
			const size_t end = text.find('\n', at), eq = text.find('=', at);
			if (eq < end)
				r.apply(text.substr(at, eq - at), (float)atof(text.c_str() + eq + 1));
			at = end == std::string::npos ? text.size() : end + 1;
		}
		snprintf(what, sizeof(what), "the settings' text: none without the tides; with them read back the same (range %.2f, lag %.2f, region 3 %.2f, region 1's lag %.2f)",
			r.tideRange, r.tideLag, r.tideRegionRange[3], r.tideRegionLag[1]);
		check(none && r.tides == 1 && r.tideRange == 2.0f && r.tideLag == 0.25f && r.tideRegionRange[3] == 0.5f && r.tideRegionLag[1] == 0.75f && r.text() == text, what);
	}

	// ---- on 3 Isles ----
	LoadBCP("data.bcp");
	g_settings["simSeed"] = 97;
	Server server;
	server.loadSaveGame("Save_Games\\3 Player 3 Isles.lvl");
	server.startLevel();
	const GameSet& gs = *server.gameSet;
	const GameObjBlueprint* spear = gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Spearman");
	const GameObjBlueprint* cog = gs.findBlueprint(Tags::GAMEOBJCLASS_CHARACTER, "Cog");
	const int hp = gs.items.names.getIndex("Hit Points");
	ServerGameObject* owner = nullptr;
	for (const auto& [type, players] : server.getLevel()->children)
		for (CommonGameObject* p : players)
			if (!owner && p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && p->blueprint->name != "Neutral Player")
				owner = (ServerGameObject*)p;
	Terrain* t = server.terrain;
	if (!spear || !cog || hp < 0 || !owner || !t) {
		printf("TIDES not set up\nTIDES FAILED (%d)\n", failures + 1);
		return;
	}
	ServerEnvironment& env = server.environment;
	env.settings.tides = 1;
	env.settings.moonPhase = 1; // springs
	env.settings.dayLengthMin = 20;
	env.trace = true;
	server.timeManager.unpause();
	server.timeManager.stepMs = 20;
	auto run = [&](float seconds) {
		for (int step = 0; step < (int)(seconds * 50.0f); step++) {
			server.timeManager.pendingMs = server.timeManager.stepMs;
			if (server.timeManager.step())
				server.simulate();
		}
	};
	// (high water at 0:00 and 12:00, low at 6:00 and 18:00: new moon, no lag)
	auto hour = [&](float h) { env.debugSet(server, "hour", h); run(1.2f); };
	hour(0.0f);
	const TideMap& m = env.tideMap();
	{
		float lo = 10, hi = 0;
		for (int r = 0; r < m.regions; r++)
			lo = std::min(lo, m.range[r]), hi = std::max(hi, m.range[r]);
		snprintf(what, sizeof(what), "the tide's map: %d region(s), spring ranges %.2f-%.2f m, on the terrain", m.regions, lo, hi);
		check(m.any() && lo >= 0.25f && hi <= TIDE_MOST_RANGE && t->tide != nullptr, what);
		const nlohmann::json report = MapWater::TideReport(*t, env.settings);
		printf("TIDES report: %s\n", report.dump().c_str());
		check(report.value("tidal", false) && report["springLow"].value("flatsTiles", 0) > 0, "the report: tidal, flats at spring low");
	}
	const auto [pw, ph] = t->getNumPlayableTiles();
	auto centre = [&](int x, int z) { Vector3 p(x * 5.0f + 2.5f, 0, z * 5.0f + 2.5f); p.y = t->getHeightEx(p.x, p.z, false); return p; };
	auto bedDepth = [&](int x, int z) {
		const int fx = t->edge + x, fz = t->edge + z;
		const float bed = std::min({ t->getVertex(fx, fz), t->getVertex(fx + 1, fz), t->getVertex(fx, fz + 1), t->getVertex(fx + 1, fz + 1) });
		return t->getTile(fx, fz)->waterLevel - bed;
	};
	// a flat: too deep to wade at high water, wadeable at spring low (and walkable then), with
	// walkable land within 20 m; and a boat's water: deep enough at high water, too shallow at low
	std::set<int> lowOpen;
	hour(6.0f);
	for (int z = 2; z < ph - 2; z++)
		for (int x = 2; x < pw - 2; x++)
			if (t->getPlayableTile(x, z)->fullOfWater && !MovementController::isTerrainBlocked(spear, x, z))
				lowOpen.insert(z * pw + x);
	hour(0.0f);
	int fx = -1, fz = -1, bx = -1, bz = -1;
	for (int z = 2; z < ph - 2; z++)
		for (int x = 2; x < pw - 2; x++) {
			const int gx = t->edge + x, gz = t->edge + z;
			const TerrainTile* tile = t->getTile(gx, gz);
			if (!tile->fullOfWater || tile->slopedWater || !m.tidal(gx, gz))
				continue;
			const float high = bedDepth(x, z), range = m.springRange(gx, gz);
			if (fx < 0 && high > TIDE_WADE_DEPTH + 0.1f && high - range < TIDE_WADE_DEPTH - 0.3f && MovementController::isTerrainBlocked(spear, x, z) && lowOpen.count(z * pw + x)) {
				bool land = false;
				for (int d = 1; d <= 4 && !land; d++)
					for (int k = 0; k < 4 && !land; k++) {
						const int ax = x + (k == 0 ? d : k == 1 ? -d : 0), az = z + (k == 2 ? d : k == 3 ? -d : 0);
						land = ax >= 0 && az >= 0 && ax < pw && az < ph && !t->getPlayableTile(ax, az)->fullOfWater && !MovementController::isTerrainBlocked(spear, ax, az);
					}
				if (land)
					fx = x, fz = z;
			}
			if (bx < 0 && high > TIDE_BOAT_DRAFT + 0.3f && high - range < TIDE_BOAT_DRAFT - 0.2f && !MovementController::isTerrainBlocked(cog, x, z))
				bx = x, bz = z;
		}
	snprintf(what, sizeof(what), "a flat at (%d, %d) and a boat's water drying at (%d, %d)", fx, fz, bx, bz);
	check(fx >= 0 && bx >= 0, what);
	// "tideShots": "<folder>": a picture run: saves at spring and neap, high and low water, and
	// in a calm, a breeze and a gale, with cameras over the flat (above the highest ground within
	// 150 m, as MapChecks' previews); the checks are left out
	if (const std::string folder = g_settings.value("tideShots", std::string()); !folder.empty() && fx >= 0) {
		const Vector3 at = centre(fx, fz);
		nlohmann::json cams = nlohmann::json::array();
		auto highest = [&](float x, float z, float r) {
			float best = -1e30f;
			for (float dz = -r; dz <= r; dz += 10)
				for (float dx = -r; dx <= r; dx += 10)
					if (dx * dx + dz * dz <= r * r) {
						const int vx = std::clamp((int)std::lround((x + dx) / 5.0f) + (int)t->edge, 0, (int)t->width), vz = std::clamp((int)std::lround((z + dz) / 5.0f) + (int)t->edge, 0, (int)t->height);
						best = std::max(best, t->getVertex(vx, vz));
					}
			return std::max(best, t->getHeightEx(x, z, true));
		};
		// from the land's side (the nearest dry tile's way), and along the shore
		Vector3 toLand(0, 0, 0);
		for (int d = 1; d <= 12 && toLand.len2xz() == 0; d++)
			for (int k = 0; k < 8 && toLand.len2xz() == 0; k++) {
				const float a = k * 0.785398f;
				const Vector3 q = at + Vector3(std::cos(a), 0, std::sin(a)) * (d * 5.0f);
				const int qx = (int)(q.x / 5), qz = (int)(q.z / 5);
				if (qx >= 0 && qz >= 0 && qx < pw && qz < ph && !t->getPlayableTile(qx, qz)->fullOfWater)
					toLand = Vector3(std::cos(a), 0, std::sin(a));
			}
		if (toLand.len2xz() == 0)
			toLand = Vector3(1, 0, 0);
		for (int c = 0; c < 2; c++) {
			const Vector3 side(-toLand.z, 0, toLand.x);
			const Vector3 e = c == 0 ? at + toLand * 70.0f : at + toLand * 30.0f + side * 90.0f;
			const float y = highest(e.x, e.z, 150) + (c == 0 ? 30.0f : 22.0f);
			const float dx = at.x - e.x, dz = at.z - e.z, dy = at.y - y;
			cams.push_back({ e.x, y, e.z, std::atan2(dy, std::hypot(dx, dz)), std::atan2(-dx, dz) });
		}
		printf("TIDES shot cameras %s over the flat at (%.1f, %.1f)\n", cams.dump().c_str(), at.x, at.z);
		// the moon's hours of high and low water: scanned (lag 0)
		auto turn = [&](int phase, bool high) {
			EnvironmentSettings q = env.settings;
			q.moonPhase = phase;
			q.startHour = 0;
			q.dayShift = 0;
			float best = high ? -10.0f : 10.0f, hourAt = 0;
			for (int i = 0; i < 480; i++) {
				const float v = TideShape(q, q.dayLengthS() * i / 960.0f, 0.0f);
				if (high ? v > best : v < best)
					best = v, hourAt = i * 24.0f / 960.0f;
			}
			return hourAt;
		};
		struct Shot { const char* name; int phase; float hour; int wind; };
		const Shot shots[] = { { "spring_high", 1, turn(1, true), 0 }, { "spring_low", 1, turn(1, false), 0 }, { "neap_high", 3, turn(3, true), 0 },
			{ "neap_low", 3, turn(3, false), 0 }, { "wind_calm", 1, turn(1, true), 1 }, { "wind_breeze", 1, turn(1, true), 3 }, { "wind_gale", 1, turn(1, true), 5 } };
		for (const Shot& sh : shots) {
			env.debugSet(server, "moonPhase", (float)sh.phase);
			env.debugSet(server, "wind", sh.wind ? 1.0f : 0.0f);
			if (sh.wind) {
				env.debugSet(server, "windStrength", (float)sh.wind);
				env.debugSet(server, "windFrom", 7.0f); // (from the west)
			}
			hour(sh.hour);
			run(sh.wind ? 90.0f : 1.0f); // (the wind eases to its strength)
			const std::string file = folder + "\\tide_" + sh.name + ".sav";
			printf("TIDES shot %s: moon %d, %.2f h, wind %d: tide %.2f m, saved %d to %s\n", sh.name, sh.phase, sh.hour, sh.wind, m.range[0] * t->tideShape[0],
				(int)server.saveGame(file.c_str()), file.c_str());
		}
		// the sun low over the sea, with day and night on, in a breeze from the west: its path on
		// the water from the near water out to the far sea (the user's play test of 2026-11-28)
		env.debugSet(server, "dayNight", 1.0f);
		env.debugSet(server, "weather", 0.0f); // (clear: the sun's light on the water)
		env.debugSet(server, "wind", 1.0f);
		env.debugSet(server, "windStrength", 3.0f);
		env.debugSet(server, "windFrom", 7.0f);
		run(60.0f); // (the wind eases to its strength)
		for (const auto& [name, before] : { std::pair<const char*, float>{ "sun_low", -0.6f }, { "sun_setting", -0.15f } }) {
			env.debugSet(server, "sunset", before);
			run(1.0f); // (a 20-minute day: a game second is a minute)
			const std::string file = folder + "\\tide_" + name + ".sav";
			printf("TIDES shot %s: %.2f h before sunset, saved %d to %s\n", name, -before, (int)server.saveGame(file.c_str()), file.c_str());
		}
		printf("TIDES a picture run (tideShots): the checks after this are left out\n");
		return;
	}
	if (fx >= 0) {
		const bool blockedHigh = MovementController::isTerrainBlocked(spear, fx, fz);
		hour(6.0f);
		const bool openLow = !MovementController::isTerrainBlocked(spear, fx, fz);
		snprintf(what, sizeof(what), "the flat: blocked at high water %d, walkable at low water %d (%.2f m deep now)", (int)blockedHigh, (int)openLow, env.tidalDepthAt(centre(fx, fz)));
		check(blockedHigh && openLow, what);
		// a spearman on it, then the flood back over it (high water at once)
		SrvGORef u = server.spawnObject(spear, owner, centre(fx, fz), Vector3(0, 0, 0));
		const float full = u.get() ? u.get()->getItem(hp) : 0.0f;
		const Vector3 start = centre(fx, fz);
		hour(12.0f);
		run(3.0f);
		ServerGameObject* o = u.get();
		const float left = o ? o->getItem(hp) : 0.0f;
		const float moved = o ? (o->position - start).len2xz() : 0.0f;
		snprintf(what, sizeof(what), "cut off by the flood: %.0f of %.0f hit points left, swam %.1f m, %d swim-seconds, %zu swimming", left, full, moved,
			env.tideStats.swimSeconds, env.tideSwimmerCount());
		check(o && left < full && env.tideStats.swimSeconds > 0 && moved > 1.0f, what);
	}
	if (bx >= 0) {
		hour(0.0f);
		ServerGameObject* boat = server.spawnObject(cog, owner, centre(bx, bz), Vector3(0, 0, 0));
		const float floatHigh = boat ? boat->position.y : 0.0f;
		hour(6.0f);
		run(1.2f);
		snprintf(what, sizeof(what), "a cog aground at low water: %zu aground, its tile blocked to boats %d, %.2f m of water", env.agroundCount(),
			(int)MovementController::isTerrainBlocked(cog, bx, bz), env.tidalDepthAt(centre(bx, bz)));
		check(env.agroundCount() >= 1 && MovementController::isTerrainBlocked(cog, bx, bz), what);
		const float waterLow = t->getHeightEx(centre(bx, bz).x, centre(bx, bz).z, true);
		snprintf(what, sizeof(what), "the water's surface lower at low water: %.2f at high, %.2f at low", floatHigh, waterLow);
		check(waterLow < floatHigh - 0.3f, what);
	}
	// the save
	{
		const std::string text = env.saveText();
		ServerEnvironment copy;
		copy.loadText(text);
		snprintf(what, sizeof(what), "the save: the setting and the boats aground in it, saved, loaded and saved again the same (%zu aground)", copy.agroundCount());
		check(text.find("tides=1") != std::string::npos && (bx < 0 || text.find("\naground ") != std::string::npos) && copy.saveText() == text, what);
		if (const std::string again = copy.saveText(); again != text) {
			std::istringstream a(text), b(again);
			std::string la, lb;
			while (std::getline(a, la) && std::getline(b, lb) && la == lb) {}
			printf("TIDES the save's first line that differs: \"%s\", again \"%s\"\n", la.c_str(), lb.c_str());
		}
	}
	// the debug panel (F9): its switch and range, clicked again and again (also to a range of 0:
	// no tide's map), each change sent to the clients at once with what the server has
	{
		const struct { const char* name; float value; int on; float range; } clicks[] = {
			{ "tides", 0, 0, -1 }, { "tides", 1, 1, -1 }, { "tideRange", 2.0f, 1, 2.0f }, { "tideRange", 0.0f, 1, 0.0f },
			{ "tides", 0, 0, 0.0f }, { "tides", 1, 1, 0.0f }, { "tides", 0, 0, 0.0f }, { "tides", 1, 1, 0.0f }, { "tideRange", 1.5f, 1, 1.5f },
		};
		bool all = true;
		std::string seen;
		for (const auto& c : clicks) {
			const int before = env.tideStats.sent;
			env.debugSet(server, c.name, c.value);
			const bool ok = env.tideStats.sent > before && env.tideStats.sentOn == c.on && env.tideStats.sentRange == c.range
				&& (c.on && c.range != 0.0f ? t->tide != nullptr : !t->tide);
			all = all && ok;
			char one[64];
			snprintf(one, sizeof(one), " %s=%g:%s", c.name, c.value, ok ? "ok" : "WRONG");
			seen += one;
		}
		check(all, "the debug panel's switch and range, clicked 9 times: each sent at once, the terrain's tide as set:" + seen);
		env.debugSet(server, "tideRange", -1.0f);
		run(1.2f);
	}
	// off: the sea at the map's level, the flat blocked whatever the hour
	env.debugSet(server, "tides", 0.0f);
	run(1.2f);
	hour(6.0f);
	snprintf(what, sizeof(what), "off: no tide on the terrain, the flat blocked at low water's hour %d", fx >= 0 ? (int)MovementController::isTerrainBlocked(spear, fx, fz) : -1);
	check(!t->tide && (fx < 0 || MovementController::isTerrainBlocked(spear, fx, fz)), what);
	printf("TIDES stats: %d tile changes, lowest %.2f m, %d swim-seconds, %d swam out, %d drowned, %d boat-seconds aground (most %d), %d wading unit-seconds\n",
		env.tideStats.tilesChanged, env.tideStats.lowest, env.tideStats.swimSeconds, env.tideStats.swamOut, env.tideStats.drowned, env.tideStats.agroundSeconds,
		env.tideStats.agroundMost, env.tideStats.wadeSeconds);
	if (failures)
		printf("TIDES FAILED (%d)\n", failures);
	else
		printf("TIDES passed\n");
}

// The waves by the wind (WindWaves.h): the sea state by the wind and the fetch (fully developed
// at 5 m/s over the ocean, fetch-limited in a gale); the original's waves at the reference sea,
// higher and longer in a stronger wind, none in a calm; on a model sea the waves grow with a
// wind, die down slowly when it drops; a veer past 20 degrees or a wind asking for other lengths
// starts a new sea; the fetch shorter off a lee shore
void Test_WindWaves()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok) failures++;
		printf("WINDWAVES %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
		fflush(stdout);
	};
	char what[256];
	float hs, tp;
	WindSeaState(0.0f, 60000.0f, hs, tp);
	check(hs == 0.0f && tp == 0.0f, "no wind: no sea");
	WindSeaState(5.0f, OFFSHORE_FETCH, hs, tp);
	snprintf(what, sizeof(what), "5 m/s over the ocean: fully developed, Hs %.2f m (0.53), Tp %.2f s (3.64)", hs, tp);
	check(std::fabs(hs - 0.535f) < 0.01f && std::fabs(tp - 3.64f) < 0.02f, what);
	WindSeaState(20.0f, OFFSHORE_FETCH, hs, tp);
	snprintf(what, sizeof(what), "a gale over 60 km: fetch-limited, Hs %.2f m (2.50, under the developed 8.6), Tp %.2f s (6.63)", hs, tp);
	check(std::fabs(hs - 2.50f) < 0.03f && std::fabs(tp - 6.63f) < 0.05f, what);
	snprintf(what, sizeof(what), "the original's waves at the reference sea (gain %.2f, length %.2f); none in a calm (%.2f)", WaveGain(0.535f, 0.535f), WaveLength(3.64f, 3.64f), WaveGain(0.0f, 0.535f));
	check(std::fabs(WaveGain(0.535f, 0.535f) - 1.0f) < 1e-4f && std::fabs(WaveLength(3.64f, 3.64f) - 1.0f) < 1e-4f && WaveGain(0.0f, 0.535f) == 0.0f, what);
	{
		float hs10, tp10, hs20, tp20, hs2, tp2;
		WindSeaState(10.0f, OFFSHORE_FETCH, hs10, tp10);
		WindSeaState(2.0f, OFFSHORE_FETCH, hs2, tp2);
		const float g2 = WaveGain(hs2, 0.535f), g10 = WaveGain(hs10, 0.535f), g20 = WaveGain(hs, 0.535f);
		const float l2 = WaveLength(tp2, 3.64f), l10 = WaveLength(tp10, 3.64f), l20 = WaveLength(tp, 3.64f);
		snprintf(what, sizeof(what), "higher and longer with the wind: 2 m/s %.2f x %.2f, 10 m/s %.2f x %.2f, a gale %.2f x %.2f (at most %.1f x %.1f)", g2, l2, g10, l10, g20, l20, GAIN_MOST, LENGTH_MOST);
		check(g2 < 0.3f && g10 > 1.5f && g20 > g10 && g20 <= GAIN_MOST && l2 < l10 && l10 <= l20 && l20 <= LENGTH_MOST && l2 >= LENGTH_LEAST, what);
		(void)hs20; (void)tp20;
	}
	// a model sea: 120 x 120 tiles of open sea, a strip of land along its west edge
	WaveWaters w;
	w.width = w.height = 120;
	w.kind.assign(120 * 120, 2);
	for (int z = 0; z < 120; z++)
		for (int x = 0; x < 6; x++)
			w.kind[z * 120 + x] = 0;
	{
		float fromWest[9], fromEast[9];
		WaveFetch(w, 1.0f, 0.0f, fromWest); // blowing east: from the land
		WaveFetch(w, -1.0f, 0.0f, fromEast); // blowing west: from the open edge
		snprintf(what, sizeof(what), "the fetch: %.0f m off the land, %.0f m from the open sea", fromWest[0], fromEast[0]);
		check(fromWest[0] < 700.0f && fromEast[0] > OFFSHORE_FETCH, what);
	}
	WaveField f;
	auto runFor = [&](float seconds, float dx, float dz, float speed) {
		for (int i = 0; i < (int)(seconds * 10); i++)
			f.update(w, true, dx, dz, speed, 0.1f);
	};
	auto shown = [&](int slot) { float g, l; f.look(slot, 0, g, l); return g; };
	auto length = [&](int slot) { float g, l; f.look(slot, 0, g, l); return l; };
	runFor(1.0f, -1.0f, 0.0f, 0.0f);
	snprintf(what, sizeof(what), "a calm: no waves (%.3f, %.3f)", shown(0), shown(1));
	check(shown(0) < 1e-3f && shown(1) < 1e-3f, what);
	runFor(1.0f, -1.0f, 0.0f, 12.0f);
	const float early = f.sea[f.current].hs[0];
	runFor(60.0f, -1.0f, 0.0f, 12.0f);
	const float built = f.sea[f.current].hs[0];
	snprintf(what, sizeof(what), "12 m/s: the sea builds within seconds (%.2f m after 1 s, %.2f after 61, the target %.2f): the waves %.2f high, %.2f long", early, built, f.sea[f.current].target[0], shown(f.current), length(f.current));
	check(early < 0.5f * built && std::fabs(built - f.sea[f.current].target[0]) < 0.05f * built && shown(f.current) > 1.5f && length(f.current) > 1.4f, what);
	runFor(10.0f, -1.0f, 0.0f, 0.5f);
	const float after = std::max(f.sea[0].hs[0], f.sea[1].hs[0]);
	snprintf(what, sizeof(what), "the wind drops: 10 s on the storm's sea still %.2f m of %.2f (dying down slower than a small sea)", after, built);
	check(after > 0.4f * built && after < 0.9f * built, what);
	runFor(120.0f, -1.0f, 0.0f, 0.5f);
	const float later = std::max(f.sea[0].hs[0], f.sea[1].hs[0]);
	snprintf(what, sizeof(what), "and dies away: %.3f m 2 minutes on", later);
	check(later < 0.05f * built, what);
	// a stronger wind along the same way: a new sea of longer waves
	runFor(60.0f, -1.0f, 0.0f, 4.0f);
	const int light = f.current;
	const float lightLength = length(light);
	runFor(2.0f, -1.0f, 0.0f, 12.0f);
	snprintf(what, sizeof(what), "4 to 12 m/s: a new sea (slot %d to %d), its waves %.2f long (the light wind's %.2f)", light, f.current, length(f.current), lightLength);
	check(f.current != light && length(f.current) > LENGTH_STEP * lightLength, what);
	// the server's own easing (a storm's front, 15 s) from a breeze to a gale: the waves follow
	// within a minute, however many new seas it takes
	{
		float u = 5.0f;
		runFor(60.0f, -1.0f, 0.0f, u);
		for (int i = 0; i < 600; i++) {
			u += (17.0f - u) * (1.0f - std::exp(-0.1f / 15.0f));
			f.update(w, true, -1.0f, 0.0f, u, 0.1f);
		}
		float target, tp;
		WindSeaState(u, f.sea[f.current].fetch[0], target, tp);
		snprintf(what, sizeof(what), "a breeze to a gale, eased by the server: a minute on the waves %.2f high (the wind's %.2f), %.2f long (its %.2f)", shown(f.current), WaveGain(target, 0.535f), length(f.current), WaveLength(tp, 3.64f));
		check(shown(f.current) > 0.85f * WaveGain(target, 0.535f) && std::fabs(length(f.current) / WaveLength(tp, 3.64f) - 1.0f) < LENGTH_STEP - 1.0f, what);
	}
	// veers one after the other: each new way followed within seconds
	{
		const float ways[3][2] = { { 0.0f, 1.0f }, { 1.0f, 0.0f }, { -0.7071f, -0.7071f } };
		for (const auto& d : ways) {
			runFor(20.0f, d[0], d[1], 10.0f);
			const WaveField::Sea& now = f.sea[f.current];
			snprintf(what, sizeof(what), "a veer to (%.2f, %.2f): 20 s on the waves run (%.2f, %.2f), %.0f%% of the wind's height, the old sea %.3f m", d[0], d[1], now.dirX, now.dirZ, 100.0f * now.hs[0] / std::max(now.target[0], 1e-4f), f.sea[1 - f.current].hs[0]);
			check(now.dirX * d[0] + now.dirZ * d[1] > 0.99f && now.hs[0] > 0.75f * now.target[0] && f.sea[1 - f.current].hs[0] < 0.1f, what);
		}
	}
	if (failures)
		printf("WINDWAVES FAILED (%d)\n", failures);
	else
		printf("WINDWAVES passed\n");
}
