// wkbai - the test of the kinds of fog (FogKinds.h)
// Licensed under the GNU General Public License 3

#include "FogKinds.h"
#include "Climate.h"
#include "Environment.h"
#include "ServerEnvironment.h"
#include "gameset/gameset.h"
#include "network.h"
#include "server.h"
#include "terrain.h"
#include "util/BinaryReader.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

void LoadBCP(const char* fn);

//  - the sight's rule: the viewer's and the target's block, the thicker fog; lit targets at the
//    full range; without local fog as before;
//  - off: no word of it in the settings' text and the save, no local fog in the sight, the fog
//    weather's strength 0.8 as before;
//  - the map's blocks the same worked out twice and after ground levelled under a building;
//  - held at a strength each: the fog where it belongs (valleys, the coast, hilltops), sight cut there;
//  - the save's lines, loaded and saved again the same, the sight right before the first update;
//    the message to the clients read back the same;
//  - a year of each climate on the first map, of the oceanic one on the others: how often each fog
//    comes, the spells' strengths. For a study: WKB_FOG_YEARS=<n>, all climates on every map
//    (WKB_FOG_MAP=<part of a name>: that one; WKB_FOG_CLIMATE=<class>: that one).
void Test_FogKinds()
{
	int failures = 0;
	auto check = [&](bool ok, const std::string& what) {
		if (!ok)
			failures++;
		printf("UNITTEST %s: %s\n", ok ? "ok" : "FAILED", what.c_str());
	};
	char what[400];
	// ---- the sight's rule
	{
		NightSight n;
		n.factor = 0.8f;
		check(n.radiusFor(100.0f, 0, Vector3(30, 0, 30)) == 80.0f, "without local fog: the factor, as before");
		n.fogWidth = n.fogHeight = 3;
		n.fog = { 0, 10, 0, 0, 20, 0, 0, 0, 0 };
		for (int k = 0; k <= NightSight::FOG_STEPS; k++)
			n.fogFactor[k] = 0.8f - 0.02f * k;
		n.width = n.height = 3;
		n.lit = { 0, 0, 0, 0, 0, 1, 0, 0, 0 };
		const Vector3 clear(10, 0, 10), thin(30, 0, 10), thick(30, 0, 30), lit(50, 0, 30);
		const float cc = n.radiusFor(100, n.fogAt(clear), clear), ct = n.radiusFor(100, n.fogAt(clear), thick), tc = n.radiusFor(100, n.fogAt(thick), clear),
			mix = n.radiusFor(100, n.fogAt(thin), thick), toLit = n.radiusFor(100, n.fogAt(thick), lit);
		snprintf(what, sizeof(what), "clear to clear %.0f, into the fog %.0f, out of it %.0f, the thicker of two %.0f, a lit target %.0f, outside the map %d", cc, ct, tc, mix, toLit,
			(int)n.fogAt(Vector3(-5, 0, 900)));
		check(std::fabs(cc - 80) < 0.01f && std::fabs(ct - 40) < 0.01f && ct == tc && mix == ct && toLit == 100.0f && n.fogAt(Vector3(-5, 0, 900)) == 0, what);
	}
	// ---- the settings' text
	{
		EnvironmentSettings a, b;
		a.seasons = true;
		const bool offClean = a.text().find("fog") == std::string::npos;
		a.fogKinds = true;
		a.fogSea = 40;
		b.apply("fogKinds", 1.0f);
		b.apply("fogSea", 40.0f);
		b.seasons = true;
		EnvironmentSettings noSeasons = a;
		noSeasons.seasons = false;
		check(offClean && a.text() == b.text() && a.text().find("fogKinds=1") != std::string::npos && a.text().find("fogSea=40") != std::string::npos
			&& a.text().find("fogMorning") == std::string::npos && !noSeasons.kindsOfFog() && noSeasons.text().find("fog") == std::string::npos && !EnvironmentSettings().fogKinds,
			"the settings' text: nothing with it off (the default) or without the seasons, its values with it on");
	}
	LoadBCP("data.bcp");
	static const char* const maps[] = { "2 Player 4 Peaks", "3 Player 3 Isles", "8 Player Flynn's Fjords" };
	const char* const envYears = getenv("WKB_FOG_YEARS");
	const char* const envMap = getenv("WKB_FOG_MAP");
	const char* const envClimate = getenv("WKB_FOG_CLIMATE");
	const int years = envYears ? std::max(1, atoi(envYears)) : 1;
	for (const char* map : maps) {
		if (envMap && !strstr(map, envMap))
			continue;
		Server server;
		server.loadSaveGame((std::string("Save_Games\\") + map + ".lvl").c_str());
		if (!server.terrain) {
			check(false, std::string(map) + ": not loaded");
			continue;
		}
		const std::string M = std::string(map) + ": ";
		ServerEnvironment& env = server.environment;
		auto start = [&](bool kinds, int cls, float hour, int season) {
			env.reset();
			env.settings = EnvironmentSettings();
			server.timeManager.currentTime = 1000.0f;
			env.settings.seasons = env.settings.dayNight = true;
			env.settings.seasonLengthMin = 30;
			env.settings.dayLengthMin = 20;
			env.settings.climate = cls;
			env.settings.latitude = 50.0f;
			env.settings.startHour = (int)hour;
			env.settings.startSeason = season;
			env.settings.wind = 1;
			env.settings.windSeed = 4242;
			env.settings.fogKinds = kinds;
		};
		auto run = [&](int seconds) {
			for (int i = 0; i < seconds; i++) {
				server.timeManager.currentTime += 1.0f;
				env.update(server);
			}
		};
		// off: as before
		start(false, CLIMATE_CLASSIC, 6, 2);
		env.forceWeather = WEATHER_FOG;
		env.update(server);
		run(120);
		snprintf(what, sizeof(what), "off: the fog weather %.2f strong, sight %.2f, no local fog, nothing in the save", env.state.fog, env.state.sightFactor);
		const std::string offText = env.saveText();
		check(server.nightSight.fog.empty() && !env.state.fogKinds && std::fabs(env.state.fog - 0.8f) < 0.21f
			&& offText.find("fogkinds") == std::string::npos && offText.find("fogKinds") == std::string::npos, M + what);
		// the map's blocks
		const FogMap* fm = PrepareFogMap(server.terrain);
		if (!fm || fm->ground.empty()) {
			check(false, M + "no fog map");
			continue;
		}
		{
			const auto t0 = std::chrono::steady_clock::now();
			const FogMap again = BuildFogMap(server.terrain);
			const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
			int valley = 0, coast = 0;
			for (size_t i = 0; i < fm->valley.size(); i++) {
				valley += fm->valley[i] > 0.4f;
				coast += fm->seaAway[i] > 0.0f && fm->seaAway[i] < 200.0f;
			}
			const int top = (int)(std::max_element(fm->ground.begin(), fm->ground.end()) - fm->ground.begin());
			printf("FOGKINDS %s: the highest block %.0f m at (%.0f, %.0f)\n", map, fm->ground[top], (top % fm->width + 0.5f) * FogMap::BLOCK, (top / fm->width + 0.5f) * FogMap::BLOCK);
			snprintf(what, sizeof(what), "%d x %d blocks in %.1f ms, heights %.0f to %.0f m, %.0f%% of it valley, %s, %.0f%% of it within 200 m of the sea, the sea one way %.2f", fm->width, fm->height, ms,
				fm->low, fm->high, 100.0f * valley / fm->valley.size(), fm->sea ? "a sea" : "no sea", 100.0f * coast / fm->valley.size(), fm->seaOneWay);
			check(again.valley == fm->valley && again.seaAway == fm->seaAway && again.ground == fm->ground && valley > 0, M + what);
		}
		// each held: where it belongs, the sight cut there
		struct Hold { const char* name; int EnvironmentSettings::* setting; bool there; };
		const Hold holds[] = { { "morning fog", &EnvironmentSettings::fogMorning, true }, { "sea fog", &EnvironmentSettings::fogSea, fm->sea },
			{ "cloud on the hills", &EnvironmentSettings::fogHills, fm->relief() > 30.0f } };
		for (const Hold& h : holds) {
			start(true, CLIMATE_OCEANIC, 12, 2);
			env.settings.fogMorning = env.settings.fogSea = env.settings.fogHills = 0;
			env.settings.*h.setting = 100;
			env.forceWeather = WEATHER_CLEAR;
			env.update(server);
			run(3);
			const auto t0 = std::chrono::steady_clock::now();
			for (int i = 0; i < 20; i++)
				FogToSight(server.nightSight, env.state, server.terrain);
			const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 20;
			double inX = 0, outX = 0;
			int in = 0, out = 0, most = 0;
			const NightSight& n = server.nightSight;
			for (size_t i = 0; i < n.fog.size(); i++) {
				most = std::max(most, (int)n.fog[i]);
				if (n.fog[i] >= 10) in++, inX += fm->ground[i] - fm->floor[i];
				else if (n.fog[i] == 0) out++, outX += fm->ground[i] - fm->floor[i];
			}
			snprintf(what, sizeof(what), "%s held at 100%%: %.0f%% of the map in it (at least half strong), %.1f m over the valley floors there and %.1f m elsewhere, at most %d of 20, sight there %.2f, %.3f ms a second",
				h.name, n.fog.empty() ? 0.0 : 100.0 * in / n.fog.size(), in ? inX / in : 0.0, out ? outX / out : 0.0, most, n.fog.empty() ? 1.0f : n.fogFactor[most], ms);
			check(h.there ? in > 0 && in < (int)n.fog.size() && n.fogFactor[most] < 0.7f && n.fogFactor[0] >= 0.95f : n.fog.empty(), M + what);
		}
		// the save and the message
		{
			start(true, CLIMATE_OCEANIC, 5, 2);
			env.forceWeather = WEATHER_CLEAR;
			env.update(server);
			run(90);
			env.settings.fogMorning = 70;
			run(40);
			const std::string text = env.saveText();
			const NightSight before = server.nightSight;
			ServerEnvironment copy;
			copy.loadText(text);
			NightSight loaded;
			loaded.factor = before.factor;
			FogToSight(loaded, copy.state, server.terrain);
			check(copy.saveText() == text && text.find("\nfogkinds ") != std::string::npos && loaded.fog == before.fog && !before.fog.empty()
				&& std::equal(std::begin(loaded.fogFactor), std::end(loaded.fogFactor), std::begin(before.fogFactor)), M + "saved and loaded: the same text and the same sight before the first update");
			NetPacketWriter w(NETCLIMSG_ENVIRONMENT);
			env.state.writeFogKinds(w, env.settings);
			BinaryReader r((const char*)w.data);
			r.readUint8();
			EnvironmentState st = env.state;
			st.clearFogKinds();
			EnvironmentSettings es;
			st.readFogKinds(r, es);
			NightSight client;
			client.factor = before.factor;
			FogToSight(client, st, server.terrain);
			check(client.fog == before.fog && es.fogMorning == 70 && es.fogSea == -1, M + "a client's sight from the message: the same");
		}
		// years of weather: how often each fog comes
		for (const int cls : { (int)CLIMATE_CLASSIC, (int)CLIMATE_OCEANIC, (int)CLIMATE_CONTINENTAL, (int)CLIMATE_MEDITERRANEAN, (int)CLIMATE_DESERT, (int)CLIMATE_RAINFOREST, (int)CLIMATE_MARITIME_SUBARCTIC }) {
			if (envClimate ? cls != atoi(envClimate) : !envYears && map != maps[0] && cls != CLIMATE_OCEANIC)
				continue;
			float share[2][4][4] = {}; // off/on, season, fog weather / morning / sea / hills (of the time it is named)
			float strengthLow = 2, strengthHigh = -1, strengthSum = 0;
			int spells = 0, mornings[4] = {}, foggy[4] = {};
			for (int kinds = 0; kinds < 2; kinds++) {
				start(kinds != 0, cls, 8, 0);
				env.forceWeather = -1;
				env.update(server);
				int n[4] = {};
				float lastEnds = -1.0f;
				const int seconds = years * 4 * 1800;
				float thickest = 0.0f, hourBefore = 0.0f;
				for (int i = 0; i < seconds; i++) {
					run(1);
					const int s = std::clamp(env.state.season, 0, 3);
					n[s]++;
					share[kinds][s][0] += env.state.weather == WEATHER_FOG;
					share[kinds][s][1] += env.state.morningFog >= FOG_NAMED;
					share[kinds][s][2] += env.state.seaFog >= FOG_NAMED;
					share[kinds][s][3] += env.state.hillFog >= FOG_NAMED;
					// (a morning: from midnight to noon)
					const float hour = env.state.dayFraction * 24.0f;
					if (hour < hourBefore)
						thickest = 0.0f;
					if (hour < 12.0f)
						thickest = std::max(thickest, env.state.morningFog);
					else if (kinds && hourBefore < 12.0f) {
						mornings[s]++;
						foggy[s] += thickest >= FOG_NAMED;
					}
					hourBefore = hour;
					if (kinds && env.state.weather == WEATHER_FOG && env.weatherEndsAt() != lastEnds) {
						lastEnds = env.weatherEndsAt();
						const float f = env.fogWeather();
						strengthLow = std::min(strengthLow, f);
						strengthHigh = std::max(strengthHigh, f);
						strengthSum += f;
						spells++;
					}
				}
				for (int s = 0; s < 4; s++)
					for (float& f : share[kinds][s])
						f = n[s] ? 100.0f * f / n[s] : 0.0f;
			}
			bool none = true;
			for (int s = 0; s < 4; s++) {
				printf("FOGKINDS %s, %s, season %d: fog weather %.1f%% of the time (off: %.1f%%), morning fog %.1f%% (%d of %d mornings), sea fog %.1f%%, cloud on the hills %.1f%%\n", map, ClimateName(cls), s,
					share[1][s][0], share[0][s][0], share[1][s][1], foggy[s], mornings[s], share[1][s][2], share[1][s][3]);
				none = none && share[0][s][1] + share[0][s][2] + share[0][s][3] == 0.0f;
			}
			snprintf(what, sizeof(what), "%s, %d years: %d spells of the fog weather from %.2f to %.2f strong, %.2f on average; no local fog with it off", ClimateName(cls), years, spells,
				spells ? strengthLow : 0.0f, spells ? strengthHigh : 0.0f, spells ? strengthSum / spells : 0.0f);
			check(none && (spells < 6 || strengthHigh - strengthLow > 0.15f), M + what);
		}
	}
	printf("UNITTEST kinds of fog: %s\n", failures ? "FAILED" : "all ok");
	if (failures)
		exit(1);
}
