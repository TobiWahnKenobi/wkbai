// wkbai - the map's climate (see Climate.h)
// Licensed under the GNU General Public License 3

#include "Climate.h"
#include "terrain.h"
#include "TrnTextureDb.h"
#include "file.h"
#include "util/DetMath.h"
#include "util/NetJson.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <sstream>
#include <nlohmann/json.hpp>

namespace {
	float Frac(float x) { return x - std::floor(x); }
	std::string Lower(std::string s) { for (char& c : s) c = (char)std::tolower((unsigned char)c); return s; }
	bool Has(const std::string& lower, const char* what) { return lower.find(what) != std::string::npos; }

	// (10 is CLIMATE_AUTO, no class: its names)
	const char* NAMES[CLIMATE_COUNT] = { "Classic", "Temperate oceanic", "Continental", "Mediterranean", "Steppe", "Hot desert",
		"River oasis", "Monsoon", "Tropical rainforest", "Subarctic", "From the map", "Maritime subarctic" };
	const char* KEYS[CLIMATE_COUNT] = { "classic", "oceanic", "continental", "mediterranean", "steppe", "desert",
		"river oasis", "monsoon", "rainforest", "subarctic", "auto", "maritime subarctic" };

	struct Base {
		float share[4];
		float anchor; // below 0: winter centred on midwinter (0.875)
		float meanC[4];
		float maxC;
		float weights[4][WEATHER_COUNT];
		float rainFlood, annualRiseM, snowmeltM;
	};
	// the classes' own numbers (docs/engine/map-climate.md A1). Weights per season (spring, summer,
	// autumn, winter; in two-season climates summer is the dry season, autumn the wet, spring and
	// winter none): clear cloudy rain heavy storm fog snow blizzard heatwave drought
	const Base BASES[CLIMATE_COUNT] = {
		// classic: ServerEnvironment's WEATHER_WEIGHTS (not used: classic keeps the old code)
		{ { 0.25f, 0.25f, 0.25f, 0.25f }, 0.0f, { 12, 24, 11, -3 }, 40,
		  { { 3, 3, 3, 1.2f, 1, 1.5f, 0.4f, 0, 0, 0 }, { 4, 2, 1, 0.5f, 2, 0.3f, 0, 0, 1.5f, 0.8f },
		    { 2, 3, 3, 2, 1, 3, 0.3f, 0, 0, 0 }, { 2, 3, 0.6f, 0, 0, 2, 4, 1.2f, 0, 0 } }, 1, 0, 0 },
		// temperate oceanic: mild, rain and fog all year, few storms, little snow
		{ { 0.25f, 0.25f, 0.25f, 0.25f }, -1, { 9, 16, 10, 4 }, 34,
		  { { 3, 4, 4, 1.2f, 0.5f, 2, 0.3f, 0, 0, 0 }, { 4, 4, 2.5f, 0.6f, 0.8f, 0.8f, 0, 0, 0.4f, 0.2f },
		    { 2, 4, 4, 2, 0.6f, 3, 0.1f, 0, 0, 0 }, { 2, 4, 3.5f, 1.2f, 0.2f, 2.5f, 1.2f, 0.3f, 0, 0 } }, 1, 0, 0.3f },
		// continental: cold, snowy, dry winters; summer thunderstorms; snowmelt in spring
		{ { 0.2f, 0.3f, 0.2f, 0.3f }, -1, { 9, 20, 8, -8 }, 38,
		  { { 3, 3, 2.5f, 0.8f, 0.8f, 1.2f, 0.8f, 0.1f, 0, 0 }, { 4, 2, 1, 0.6f, 3, 0.3f, 0, 0, 1.5f, 0.6f },
		    { 3, 3, 2, 0.8f, 0.3f, 2.5f, 0.6f, 0, 0, 0 }, { 3, 2.5f, 0.2f, 0, 0, 1.5f, 4, 1.5f, 0, 0 } }, 1, 0, 1.2f },
		// Mediterranean: dry, hot summers; wet, mild winters, hardly any snow
		{ { 0.25f, 0.35f, 0.2f, 0.2f }, -1, { 15, 26, 18, 10 }, 42,
		  { { 4, 3, 2, 0.6f, 0.8f, 0.6f, 0, 0, 0.2f, 0 }, { 6, 1, 0.2f, 0.1f, 0.8f, 0.1f, 0, 0, 2.5f, 2 },
		    { 3, 3, 2.5f, 1.2f, 1.2f, 1, 0, 0, 0.3f, 0 }, { 2.5f, 3.5f, 3.5f, 1.5f, 0.4f, 1.5f, 0.15f, 0, 0, 0 } }, 1, 0, 0 },
		// steppe: dry; hot summers of heat and drought; cold, snowy winters; low water
		{ { 0.2f, 0.35f, 0.2f, 0.25f }, -1, { 10, 24, 9, -6 }, 42,
		  { { 4, 3, 1.2f, 0.3f, 0.6f, 0.5f, 0.3f, 0.1f, 0, 0.3f }, { 6, 2, 0.4f, 0.1f, 1.2f, 0, 0, 0, 2.5f, 2.5f },
		    { 5, 3, 0.8f, 0.2f, 0.2f, 0.8f, 0.3f, 0, 0, 0.6f }, { 4, 3, 0, 0, 0, 1, 2.5f, 1.5f, 0, 0 } }, 0.5f, 0, 0.6f },
		// hot desert: clear, heatwaves, drought; rare, violent storms (their flash floods)
		{ { 0.25f, 0.4f, 0.2f, 0.15f }, -1, { 24, 34, 26, 16 }, 48,
		  { { 7, 1, 0.1f, 0.05f, 0.2f, 0, 0, 0, 2, 2 }, { 7, 0.5f, 0, 0.02f, 0.15f, 0, 0, 0, 4, 3 },
		    { 7, 1, 0.1f, 0.1f, 0.25f, 0, 0, 0, 2, 2 }, { 6, 2, 0.4f, 0.1f, 0.15f, 0.3f, 0, 0, 0.2f, 0.5f } }, 1, 0, 0 },
		// river oasis: the desert's weather, and the river's annual flood from upstream
		{ { 0.25f, 0.4f, 0.2f, 0.15f }, -1, { 24, 34, 26, 16 }, 48,
		  { { 7, 1, 0.1f, 0.05f, 0.2f, 0, 0, 0, 2, 2 }, { 7, 0.5f, 0, 0.02f, 0.15f, 0, 0, 0, 4, 3 },
		    { 7, 1, 0.1f, 0.1f, 0.25f, 0, 0, 0, 2, 2 }, { 6, 2, 0.4f, 0.1f, 0.15f, 0.3f, 0, 0, 0.2f, 0.5f } }, 1, 2.5f, 0 },
		// monsoon: the dry season (summer's slot) from late autumn to early summer, the wet season
		// (autumn's) from June to October: rain and storms every day
		{ { 0.0f, 0.6f, 0.4f, 0.0f }, 0.8f, { 27, 27, 28, 27 }, 44,
		  { { 0 }, { 7, 2, 0.2f, 0, 0.1f, 0.8f, 0, 0, 1.5f, 1 },
		    { 0.5f, 2, 4, 4, 3, 1.2f, 0, 0, 0, 0 }, { 0 } }, 1.3f, 0, 0 },
		// tropical rainforest: rain, storms and fog all year, a little drier for a third of it
		{ { 0.0f, 0.35f, 0.65f, 0.0f }, 0.95f, { 27, 27, 26, 27 }, 36,
		  { { 0 }, { 2, 3, 3, 1, 1.5f, 2, 0, 0, 0, 0 },
		    { 0.8f, 3, 4, 2.5f, 2.5f, 2.5f, 0, 0, 0, 0 }, { 0 } }, 1, 0, 0 },
		// subarctic: a long winter of snow and blizzards, a short mild summer, a spring melt
		{ { 0.15f, 0.15f, 0.15f, 0.55f }, -1, { 0, 13, 0, -18 }, 32,
		  { { 3, 3, 1, 0.2f, 0.1f, 1.5f, 2, 0.5f, 0, 0 }, { 4, 3, 2, 0.5f, 1, 1.2f, 0.2f, 0, 0.3f, 0 },
		    { 2, 4, 2.5f, 0.8f, 0.1f, 2, 1.5f, 0.3f, 0, 0 }, { 3, 2.5f, 0, 0, 0, 1.2f, 4, 2, 0, 0 } }, 1, 0, 1.5f },
		// (10: CLIMATE_AUTO, no class; the oceanic's numbers, never used)
		{ { 0.25f, 0.25f, 0.25f, 0.25f }, -1, { 9, 16, 10, 4 }, 34,
		  { { 3, 4, 4, 1.2f, 0.5f, 2, 0.3f, 0, 0, 0 }, { 4, 4, 2.5f, 0.6f, 0.8f, 0.8f, 0, 0, 0.4f, 0.2f },
		    { 2, 4, 4, 2, 0.6f, 3, 0.1f, 0, 0, 0 }, { 2, 4, 3.5f, 1.2f, 0.2f, 2.5f, 1.2f, 0.3f, 0, 0 } }, 1, 0, 0.3f },
		// maritime subarctic (Reykjavik, Torshavn, northern Norway's coast): cool summers, winters about
		// 0 C (rain, sleet and snow by turns), overcast, wet and windy all year, the weather changing by
		// the hour; the sea already in its numbers (DeriveClimate doesn't mild it again)
		{ { 0.2f, 0.2f, 0.25f, 0.35f }, -1, { 2, 10.5f, 5, 0.5f }, 24,
		  { { 2, 4, 3.5f, 1.2f, 0.1f, 2, 1, 0.3f, 0, 0 }, { 3, 4, 3, 0.8f, 0.2f, 2.5f, 0, 0, 0, 0 },
		    { 1.5f, 4, 4, 2, 0.2f, 2, 0.6f, 0.3f, 0, 0 }, { 1.5f, 3.5f, 4, 2, 0.3f, 1.5f, 2.5f, 1.2f, 0, 0 } }, 1, 0, 0.5f },
	};
	// the weather's dynamics by class (ClimateProfile::pace, windiness, fronts), the share of the
	// rain that comes as showers, and the gales' weights by season
	struct Dynamics { float pace[4], windy[4], fronts, showers, gale[4]; };
	const Dynamics DYNAMICS[CLIMATE_COUNT] = {
		{ { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, 0.0f, 0.0f, { 0, 0, 0, 0 } },                                          // classic (unused)
		{ { 0.5f, 0.6f, 0.5f, 0.45f }, { 1.2f, 1.0f, 1.25f, 1.4f }, 0.75f, 0.45f, { 0.4f, 0.1f, 0.6f, 0.9f } },     // oceanic
		{ { 0.9f, 1.0f, 1.0f, 2.2f }, { 1.0f, 0.85f, 0.95f, 1.0f }, 0.45f, 0.35f, { 0.15f, 0.05f, 0.2f, 0.25f } },  // continental
		{ { 0.9f, 1.8f, 0.8f, 0.7f }, { 1.0f, 0.9f, 0.95f, 1.1f }, 0.5f, 0.35f, { 0.1f, 0.02f, 0.15f, 0.3f } },     // Mediterranean
		{ { 1.0f, 1.6f, 1.2f, 2.0f }, { 1.2f, 1.0f, 1.1f, 1.2f }, 0.35f, 0.4f, { 0.3f, 0.1f, 0.25f, 0.3f } },       // steppe
		{ { 2.2f, 2.8f, 2.2f, 2.0f }, { 1.0f, 1.0f, 0.9f, 0.9f }, 0.2f, 0.3f, { 0.2f, 0.15f, 0.2f, 0.2f } },        // hot desert (dust gales)
		{ { 2.2f, 2.8f, 2.2f, 2.0f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.2f, 0.3f, { 0.2f, 0.15f, 0.2f, 0.2f } },        // river oasis
		{ { 1.0f, 1.6f, 1.2f, 1.0f }, { 1.0f, 0.8f, 1.2f, 1.0f }, 0.3f, 0.4f, { 0, 0.1f, 0.3f, 0 } },               // monsoon
		{ { 0.6f, 0.7f, 0.6f, 0.6f }, { 0.6f, 0.6f, 0.6f, 0.6f }, 0.2f, 0.5f, { 0, 0.05f, 0.05f, 0 } },             // rainforest
		{ { 0.8f, 0.8f, 0.8f, 1.6f }, { 1.0f, 0.9f, 1.1f, 1.1f }, 0.5f, 0.35f, { 0.2f, 0.1f, 0.3f, 0.4f } },        // subarctic
		{ { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, 0.5f, 0.4f, { 0, 0, 0, 0 } },                                          // (auto: none)
		{ { 0.3f, 0.35f, 0.3f, 0.25f }, { 1.5f, 1.25f, 1.6f, 1.8f }, 0.85f, 0.5f, { 0.8f, 0.3f, 1.0f, 1.4f } },      // maritime subarctic
	};
	// the wind roses (ClimateProfile::windSteady ...): steadiness per season, the tail, a second
	// peak (degrees from the prevailing wind, share), the air mass from the other side per season
	struct Rose { float steady[4], tail, secondAt, second, airMass[4]; };
	const Rose ROSES[CLIMATE_COUNT] = {
		{ { 2, 2, 2, 2 }, 0.1f, 180, 0, { 0, 0, 0, 0 } },                                   // classic (unused)
		{ { 1.8f, 2.0f, 1.8f, 1.5f }, 0.12f, 165, 0.08f, { -2.5f, 3.0f, -1.5f, -6.0f } },      // oceanic: winter easterlies
		{ { 1.3f, 1.4f, 1.3f, 1.2f }, 0.18f, 180, 0.10f, { -1.5f, 2.5f, -1.5f, -4.0f } },      // continental
		{ { 1.5f, 1.8f, 1.5f, 1.4f }, 0.15f, 160, 0.10f, { 2.0f, 4.0f, 2.0f, 1.0f } },         // Mediterranean: the sirocco
		{ { 1.5f, 1.6f, 1.5f, 1.4f }, 0.15f, 180, 0.10f, { -2.0f, 3.0f, -2.0f, -5.0f } },      // steppe
		{ { 5.0f, 5.5f, 5.0f, 4.5f }, 0.04f, 180, 0.03f, { 0, 0, 0, 0 } },                     // hot desert: the steady trades
		{ { 5.0f, 5.5f, 5.0f, 4.5f }, 0.04f, 180, 0.03f, { 0, 0, 0, 0 } },                     // river oasis
		{ { 2.5f, 2.5f, 2.5f, 2.5f }, 0.08f, 180, 0.0f, { 0, 0, 0, 0 } },                      // monsoon (its seasons turn it)
		{ { 1.0f, 1.0f, 1.0f, 1.0f }, 0.25f, 180, 0.0f, { 0, 0, 0, 0 } },                      // rainforest: light, from anywhere
		{ { 1.2f, 1.3f, 1.2f, 1.1f }, 0.20f, 180, 0.10f, { -2.0f, 2.0f, -2.0f, -6.0f } },      // subarctic
		{ { 2, 2, 2, 2 }, 0.1f, 180, 0, { 0, 0, 0, 0 } },                                   // (auto: none)
		{ { 1.3f, 1.5f, 1.3f, 1.1f }, 0.12f, 170, 0.22f, { -2.0f, 1.0f, -2.0f, -4.0f } },      // maritime subarctic: Iceland's easterlies
	};
	const char* SEASON_KEYS[4] = { "spring", "summer", "autumn", "winter" };
	const char* WEATHER_KEYS[WEATHER_COUNT] = { "clear", "cloudy", "rain", "heavy rain", "thunderstorm", "fog", "snow", "blizzard", "heatwave", "drought",
		"showers", "sleet", "gale" };

	float WinterCentredAnchor(const float share[4]) { return Frac(0.875f + share[3] * 0.5f); }

	// Environment\climates\<key>.json, where a mod or redata has one: its numbers over the class's
	void ApplyDataFile(int cls, ClimateProfile& p)
	{
		const std::string path = std::string("Environment\\climates\\") + KEYS[cls] + ".json";
		if (!FileExists(path.c_str()))
			return;
		char* data = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &data, &size, 1);
		if (!data)
			return;
		const nlohmann::json j = NetJson::Parse(std::string_view(data, size), NetJson::MAX_FILE_DEPTH);
		free(data);
		if (j.is_discarded() || !j.is_object()) {
			printf("Climate: %s is no JSON object; the built-in %s is used\n", path.c_str(), KEYS[cls]);
			return;
		}
		auto four = [&](const char* name, float out[4]) {
			if (!j.contains(name))
				return false;
			const auto& v = j[name];
			for (int s = 0; s < 4; s++) {
				if (v.is_array() && s < (int)v.size() && v[s].is_number()) out[s] = v[s].get<float>();
				else if (v.is_object() && v.contains(SEASON_KEYS[s]) && v[SEASON_KEYS[s]].is_number()) out[s] = v[SEASON_KEYS[s]].get<float>();
			}
			return true;
		};
		const bool shares = four("share", p.share);
		four("meanC", p.meanC);
		four("pace", p.pace);
		four("windiness", p.windiness);
		p.fronts = std::clamp(j.value("fronts", p.fronts), 0.0f, 1.0f);
		if (j.contains("anchor") && j["anchor"].is_number())
			p.anchor = Frac(j["anchor"].get<float>());
		else if (shares)
			p.anchor = WinterCentredAnchor(p.share);
		p.maxC = j.value("maxC", p.maxC);
		p.rainFlood = j.value("rainFlood", p.rainFlood);
		p.snowmeltM = j.value("snowmeltM", p.snowmeltM);
		if (j.contains("annualFlood") && j["annualFlood"].is_object()) {
			const auto& a = j["annualFlood"];
			p.annualRiseM = a.value("riseM", p.annualRiseM);
			p.annualStart = a.value("start", p.annualStart);
			p.annualPeak = a.value("peak", p.annualPeak);
			p.annualEnd = a.value("end", p.annualEnd);
		}
		if (j.contains("weights") && j["weights"].is_object())
			for (int s = 0; s < 4; s++) {
				const auto ws = j["weights"].value(SEASON_KEYS[s], nlohmann::json());
				if (ws.is_object())
					for (int w = 0; w < WEATHER_COUNT; w++)
						if (ws.contains(WEATHER_KEYS[w]) && ws[WEATHER_KEYS[w]].is_number())
							p.weights[s][w] = std::max(0.0f, ws[WEATHER_KEYS[w]].get<float>());
			}
		printf("Climate: %s read\n", path.c_str());
	}
}

const char* ClimateName(int cls) { return cls >= 0 && cls < CLIMATE_COUNT ? NAMES[cls] : "The map's"; }
const char* ClimateKey(int cls) { return cls >= 0 && cls < CLIMATE_COUNT ? KEYS[cls] : "map"; }

int ClimateFromKey(const std::string& key)
{
	std::string k = Lower(key);
	for (char& c : k)
		if (c == '_' || c == '-')
			c = ' ';
	if (k == "auto" || k == "from the map")
		return CLIMATE_AUTO;
	if (k == "temperate oceanic" || k == "temperate" || k == "oceanic")
		return CLIMATE_OCEANIC;
	if (k == "hot desert")
		return CLIMATE_DESERT;
	if (k == "nile" || k == "oasis" || k == "riveroasis")
		return CLIMATE_RIVER_OASIS;
	if (k == "tropical rainforest" || k == "tropical")
		return CLIMATE_RAINFOREST;
	if (k == "maritime" || k == "subpolar oceanic" || k == "subarctic maritime" || k == "maritimesubarctic")
		return CLIMATE_MARITIME_SUBARCTIC;
	for (int c = 0; c < CLIMATE_COUNT; c++)
		if (ClimateIsClass(c) && (k == KEYS[c] || k == Lower(NAMES[c])))
			return c;
	return -1;
}

bool ClimateTwoSeasons(int cls) { return cls == CLIMATE_MONSOON || cls == CLIMATE_RAINFOREST; }

const char* ClimateSeasonName(int cls, int season)
{
	if (ClimateTwoSeasons(cls)) {
		if (season == 1) return "Dry season";
		if (season == 2) return "Wet season";
	}
	return SeasonName(season);
}

ClimateProfile ClimateBase(int cls)
{
	ClimateProfile p;
	if (!ClimateIsClass(cls))
		cls = CLIMATE_CLASSIC;
	const Base& b = BASES[cls];
	p.cls = cls;
	memcpy(p.share, b.share, sizeof(p.share));
	memcpy(p.meanC, b.meanC, sizeof(p.meanC));
	memcpy(p.weights, b.weights, sizeof(p.weights));
	p.anchor = b.anchor < 0.0f ? WinterCentredAnchor(p.share) : b.anchor;
	p.maxC = b.maxC;
	p.rainFlood = b.rainFlood;
	p.annualRiseM = b.annualRiseM;
	p.snowmeltM = b.snowmeltM;
	if (cls != CLIMATE_CLASSIC) {
		// the dynamics: the spells' pace, the wind, the fronts; part of the rain as showers, the gales
		const Dynamics& d = DYNAMICS[cls];
		for (int s = 0; s < 4; s++) {
			p.pace[s] = d.pace[s];
			p.windiness[s] = d.windy[s];
			float* w = p.weights[s];
			w[WEATHER_SHOWERS] = w[WEATHER_RAIN] * d.showers;
			w[WEATHER_RAIN] -= w[WEATHER_SHOWERS];
			w[WEATHER_GALE] = d.gale[s];
		}
		p.fronts = d.fronts;
		const Rose& r = ROSES[cls];
		for (int s = 0; s < 4; s++) {
			p.windSteady[s] = r.steady[s];
			p.airMassC[s] = r.airMass[s];
		}
		p.windTail = r.tail;
		p.windSecondAt = r.secondAt;
		p.windSecond = r.second;
		ApplyDataFile(cls, p);
	}
	return p;
}

float ClimateInputs::maritime() const
{
	return std::max(seaShare, 0.6f * upwindSea);
}

float ClimateWindFrom(float latitude)
{
	const float a = std::fabs(latitude);
	const bool south = latitude < 0.0f;
	const float trade = south ? 135.0f : 45.0f, west = south ? 285.0f : 250.0f, polar = south ? 115.0f : 65.0f;
	// (the shorter way round between two bearings, eased)
	auto blend = [](float from, float to, float t) {
		t = t * t * (3.0f - 2.0f * t);
		float d = to - from;
		d -= 360.0f * std::floor((d + 180.0f) / 360.0f);
		const float b = from + d * t;
		return b - 360.0f * std::floor(b / 360.0f);
	};
	if (a <= 25.0f)
		return trade;
	if (a < 35.0f)
		return blend(trade, west, (a - 25.0f) / 10.0f);
	if (a <= 63.0f)
		return west;
	if (a < 73.0f)
		return blend(west, polar, (a - 63.0f) / 10.0f);
	return polar;
}

ClimateInputs MeasureClimate(const Terrain* t, const std::vector<std::pair<float, float>>& trees, float latitude, bool warmCurrent)
{
	ClimateInputs in;
	in.latitude = latitude;
	in.trees = (int)trees.size();
	in.windFrom = ClimateWindFrom(latitude);
	in.warmCurrent = warmCurrent;
	if (!t)
		return in;
	const auto [w, h] = t->getNumPlayableTiles();
	if (w <= 0 || h <= 0)
		return in;
	std::vector<uint8_t> sea = t->seaTiles.size() == (size_t)w * h ? t->seaTiles : OpenSeaTiles(const_cast<Terrain*>(t));
	int water = 0, seaCount = 0, land = 0, desert = 0, snow = 0, steep = 0;
	// the upwind part: each tile's place along the way the wind comes from (0 the middle, 1 the
	// upwind edge; east +x, north +z as Wind.h), its sea weighted by it
	const float fa = in.windFrom * 3.14159265f / 180.0f, fx = dm::sin(fa), fz = dm::cos(fa);
	const float reach = std::max(0.5f * w * std::fabs(fx) + 0.5f * h * std::fabs(fz), 1.0f);
	double upWeight = 0.0, upSea = 0.0;
	float lowestWater = 1e30f;
	std::vector<float> heights;
	heights.reserve((size_t)w * h);
	const float tan25 = dm::tan(25.0f * 3.14159265f / 180.0f);
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++) {
			const TerrainTile* tile = t->getPlayableTile(x, z);
			if (!tile)
				continue;
			const bool isSea = (size_t)z * w + x < sea.size() && sea[(size_t)z * w + x];
			if (const float u = ((x + 0.5f - 0.5f * w) * fx + (z + 0.5f - 0.5f * h) * fz) / reach; u > 0.0f) {
				upWeight += u;
				if (isSea && tile->fullOfWater)
					upSea += u;
			}
			if (tile->fullOfWater) {
				water++;
				seaCount += isSea;
				lowestWater = std::min(lowestWater, tile->waterLevel);
				if (!isSea && (x == 0 || z == 0 || x == w - 1 || z == h - 1))
					in.riverFromEdge = true;
				continue;
			}
			land++;
			const float cx = x * 5.0f + 2.5f, cz = z * 5.0f + 2.5f;
			const float y = t->getHeight(cx, cz);
			heights.push_back(y);
			const float gx = (t->getHeight(cx + 2.5f, cz) - t->getHeight(cx - 2.5f, cz)) / 5.0f;
			const float gz = (t->getHeight(cx, cz + 2.5f) - t->getHeight(cx, cz - 2.5f)) / 5.0f;
			if (std::sqrt(gx * gx + gz * gz) > tan25)
				steep++;
			if (tile->texture && tile->texture->grp) {
				const std::string g = Lower(tile->texture->grp->name);
				if ((Has(g, "sand") || Has(g, "desert") || Has(g, "dune") || Has(g, "dust")) && !Has(g, "beach") && !Has(g, "shore"))
					desert++;
				else if (Has(g, "snow") || Has(g, "ice") || Has(g, "glacier") || Has(g, "frost"))
					snow++;
			}
		}
	const int all = std::max(1, w * h);
	in.seaShare = (float)seaCount / all;
	in.waterShare = (float)water / all;
	in.upwindSea = upWeight > 0.0 ? (float)(upSea / upWeight) : 0.0f;
	if (land > 0) {
		in.desertShare = (float)desert / land;
		in.snowShare = (float)snow / land;
		in.steepShare = (float)steep / land;
		std::sort(heights.begin(), heights.end());
		const float p5 = heights[(size_t)(heights.size() * 0.05)], p95 = heights[std::min(heights.size() - 1, (size_t)(heights.size() * 0.95))];
		in.reliefM = p95 - p5;
		double sum = 0.0;
		for (float y : heights)
			sum += y;
		const float base = water > 0 ? lowestWater : heights.front();
		in.meanHeightM = std::max(0.0f, (float)(sum / heights.size()) - base);
	}
	// the forest: 40 m cells (8 by 8 tiles) with land, and of them those with a tree
	const int CELL = 8, cw = (w + CELL - 1) / CELL, ch = (h + CELL - 1) / CELL;
	std::vector<uint8_t> cell((size_t)cw * ch, 0); // 1 land, 3 land with a tree
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++)
			if (const TerrainTile* tile = t->getPlayableTile(x, z); tile && !tile->fullOfWater)
				cell[(size_t)(z / CELL) * cw + x / CELL] = 1;
	for (const auto& [tx, tz] : trees) {
		const int x = (int)std::floor(tx / 5.0f), z = (int)std::floor(tz / 5.0f);
		if (x >= 0 && z >= 0 && x < w && z < h && cell[(size_t)(z / CELL) * cw + x / CELL])
			cell[(size_t)(z / CELL) * cw + x / CELL] = 3;
	}
	int landCells = 0, wooded = 0;
	for (uint8_t c : cell) {
		landCells += c != 0;
		wooded += c == 3;
	}
	in.forest = landCells > 0 ? (float)wooded / landCells : 0.0f;
	return in;
}

int ClimateClassFor(const ClimateInputs& in, bool* mountain)
{
	const float lat = std::fabs(in.latitude);
	const float d = in.desertShare, snow = in.snowShare, f = in.forest;
	// (the sea as the climate feels it: the upwind sea counts; a warm current makes a coast of it)
	const float sea = in.warmCurrent ? std::max(in.maritime(), 0.25f) : in.maritime();
	int c;
	if (lat < 10.0f)
		c = d > 0.4f ? CLIMATE_DESERT : CLIMATE_RAINFOREST;
	else if (lat < 23.0f)
		c = d > 0.3f ? CLIMATE_DESERT : CLIMATE_MONSOON;
	else if (lat < 35.0f)
		c = f >= 0.6f && d < 0.1f ? CLIMATE_MONSOON : sea >= 0.1f && d < 0.15f ? CLIMATE_MEDITERRANEAN : CLIMATE_DESERT;
	else if (lat < 45.0f) {
		if (d > 0.4f) c = CLIMATE_DESERT;
		else if (snow >= 0.2f) c = CLIMATE_CONTINENTAL;
		else if (d > 0.15f && sea < 0.05f) c = CLIMATE_STEPPE;
		else c = CLIMATE_MEDITERRANEAN;
	}
	else if (lat < 58.0f) {
		if (snow >= 0.1f) c = CLIMATE_CONTINENTAL;
		else if (d > 0.25f && sea < 0.05f) c = CLIMATE_STEPPE;
		else c = CLIMATE_OCEANIC;
	}
	else {
		// the far north: oceanic below 64 on a coast without snow; a maritime subarctic on the
		// coasts further north or with some snow (Iceland, the Faroes, the fjords); inland subarctic
		const bool maritime = sea >= 0.2f;
		c = maritime && snow < 0.1f && lat < 64.0f ? CLIMATE_OCEANIC : maritime && snow < 0.35f ? CLIMATE_MARITIME_SUBARCTIC : CLIMATE_SUBARCTIC;
	}
	// a dry land with a river from beyond the map: the annual flood
	if ((c == CLIMATE_DESERT || c == CLIMATE_STEPPE) && in.riverFromEdge && in.waterShare - sea > 0.02f)
		c = CLIMATE_RIVER_OASIS;
	if (mountain)
		*mountain = in.reliefM > 150.0f || (snow > 0.25f && in.steepShare > 0.15f);
	return c;
}

ClimateProfile DeriveClimate(const ClimateInputs& in, int forced)
{
	bool mountain = false;
	int cls = ClimateClassFor(in, &mountain);
	if (ClimateIsClass(forced))
		cls = forced;
	ClimateProfile p = ClimateBase(cls);
	p.inputs = in;
	if (cls == CLIMATE_CLASSIC)
		return p;
	// (the upwind sea counts as the sea; a warm current half a coast more)
	const float o = std::clamp(in.maritime() / 0.25f + (in.warmCurrent ? 0.5f : 0.0f), 0.0f, 1.0f);
	const bool builtInSea = cls == CLIMATE_MARITIME_SUBARCTIC;
	const float f = std::clamp(in.forest, 0.0f, 1.0f);
	const float d = std::clamp(in.desertShare, 0.0f, 1.0f);
	// the sea: milder (the seasons nearer the year's mean), foggier
	float mean = 0.0f, total = 0.0f;
	for (int s = 0; s < 4; s++) {
		mean += p.meanC[s] * p.share[s];
		total += p.share[s];
	}
	mean = total > 0.0f ? mean / total : 11.0f;
	for (int s = 0; s < 4; s++)
		p.meanC[s] = mean + (p.meanC[s] - mean) * (builtInSea ? 1.0f : 1.0f - 0.4f * o) - 0.0065f * in.meanHeightM;
	// a warm current (the Gulf Stream's): milder autumns and winters, more so the further north
	if (in.warmCurrent && std::fabs(in.latitude) > 40.0f) {
		const float k = std::clamp((std::fabs(in.latitude) - 40.0f) / 20.0f, 0.0f, 1.0f);
		p.meanC[0] += 1.0f * k;
		p.meanC[2] += 1.5f * k;
		p.meanC[3] += 3.0f * k;
	}
	// the wind: from where the latitude has it prevail (the monsoon's dry season the trade wind,
	// its wet season the onshore wind from the other side); windier by the sea; the weather more
	// changeable by the sea
	for (int s = 0; s < 4; s++) {
		p.windFrom[s] = in.windFrom;
		p.windiness[s] *= 1.0f + 0.25f * o;
		if (!builtInSea)
			p.pace[s] *= 1.0f - 0.25f * o;
	}
	if (cls == CLIMATE_MONSOON)
		p.windFrom[2] = in.latitude < 0.0f ? 315.0f : 225.0f;
	for (int s = 0; s < 4; s++) {
		float* w = p.weights[s];
		w[WEATHER_FOG] *= (1.0f + o) * (1.0f + 0.5f * f);
		for (int k : { WEATHER_RAIN, WEATHER_HEAVY_RAIN, WEATHER_THUNDERSTORM, WEATHER_SHOWERS })
			w[k] *= (1.0f + 0.2f * f) * (1.0f - 0.6f * d);
		w[WEATHER_SNOW] *= 1.0f - 0.6f * d;
		w[WEATHER_CLEAR] *= 1.0f + d;
	}
	// forest: the floods' peaks damped (the rise lower and slower)
	p.floodDamp = 1.0f - 0.5f * f;
	// the mountain: a longer winter (from spring and autumn), more snow and fog, a spring melt
	p.mountain = mountain && !ClimateTwoSeasons(cls);
	if (p.mountain) {
		const float more = std::min(0.1f, p.share[0] * 0.5f + p.share[2] * 0.5f);
		p.share[0] -= more * 0.5f;
		p.share[2] -= more * 0.5f;
		p.share[3] += more;
		p.anchor = WinterCentredAnchor(p.share);
		for (int s = 0; s < 4; s++) {
			p.weights[s][WEATHER_SNOW] *= 1.5f;
			p.weights[s][WEATHER_BLIZZARD] *= 1.5f;
			p.weights[s][WEATHER_FOG] *= 1.3f;
			p.meanC[s] -= 2.0f;
		}
		p.snowmeltM += 1.0f;
	}
	return p;
}

int ClimateSeasonAt(const float share[4], float anchor, float yearFraction, float* into)
{
	const float x = Frac(yearFraction - anchor);
	float cum = 0.0f;
	int last = 0;
	for (int s = 0; s < 4; s++) {
		if (share[s] <= 0.0f)
			continue;
		last = s;
		if (x < cum + share[s]) {
			if (into)
				*into = (x - cum) / share[s];
			return s;
		}
		cum += share[s];
	}
	if (into)
		*into = 1.0f;
	return last;
}

float ClimateSeasonStart(const float share[4], float anchor, int season)
{
	float cum = 0.0f;
	for (int s = 0; s < season && s < 4; s++)
		cum += std::max(share[s], 0.0f);
	return Frac(anchor + cum);
}

float ClimateCurve(const float share[4], float anchor, float yearFraction, const float values[4])
{
	float mids[4], vals[4];
	int n = 0;
	float cum = 0.0f;
	for (int s = 0; s < 4; s++) {
		if (share[s] <= 0.0f)
			continue;
		mids[n] = Frac(anchor + cum + share[s] * 0.5f);
		vals[n] = values[s];
		n++;
		cum += share[s];
	}
	if (n == 0)
		return values[0];
	if (n == 1)
		return vals[0];
	for (int i = 0; i < n; i++) {
		const int j = (i + 1) % n;
		const float span = Frac(mids[j] - mids[i]);
		const float d = Frac(yearFraction - mids[i]);
		if (span > 0.0f && d < span) {
			const float f = d / span;
			return vals[i] + (vals[j] - vals[i]) * (1.0f - dm::cos(3.14159265f * f)) * 0.5f;
		}
	}
	return vals[0];
}

float ClimateAnnualRise(const ClimateProfile& p, float yearFraction)
{
	if (p.annualRiseM <= 0.0f)
		return 0.0f;
	const float up = Frac(p.annualPeak - p.annualStart), down = Frac(p.annualEnd - p.annualPeak);
	const float d = Frac(yearFraction - p.annualStart);
	auto ease = [](float f) { return (1.0f - dm::cos(3.14159265f * std::clamp(f, 0.0f, 1.0f))) * 0.5f; };
	if (up > 0.0f && d < up)
		return p.annualRiseM * ease(d / up);
	if (down > 0.0f && d < up + down)
		return p.annualRiseM * (1.0f - ease((d - up) / down));
	return 0.0f;
}

std::string ClimateProfile::describe() const
{
	char buf[320];
	const float lat = inputs.latitude;
	snprintf(buf, sizeof(buf), "%s%s (%.1f %s: %.0f%% sea, %.0f%% forest, %.0f%% desert, %.0f%% snow, relief %.0f m%s)",
		ClimateName(cls), mountain ? ", mountain" : "", std::fabs(lat), lat < 0.0f ? "S" : "N", inputs.seaShare * 100.0f,
		std::min(inputs.forest, 9.99f) * 100.0f, inputs.desertShare * 100.0f, inputs.snowShare * 100.0f, inputs.reliefM,
		inputs.riverFromEdge ? ", a river from beyond" : "");
	return buf;
}

std::string ClimateProfile::toText() const
{
	std::ostringstream o;
	o.precision(9);
	o << cls << ' ' << (mountain ? 1 : 0);
	for (float v : share) o << ' ' << v;
	o << ' ' << anchor;
	for (float v : meanC) o << ' ' << v;
	o << ' ' << maxC << ' ' << rainFlood << ' ' << floodDamp << ' ' << annualRiseM << ' ' << annualStart << ' ' << annualPeak << ' ' << annualEnd << ' ' << snowmeltM;
	for (int s = 0; s < 4; s++)
		for (int w = 0; w < WEATHER_CLASSIC_COUNT; w++)
			o << ' ' << weights[s][w];
	const ClimateInputs& i = inputs;
	o << ' ' << i.latitude << ' ' << i.seaShare << ' ' << i.waterShare << ' ' << i.forest << ' ' << i.desertShare << ' ' << i.snowShare << ' '
		<< i.reliefM << ' ' << i.meanHeightM << ' ' << i.steepShare << ' ' << (i.riverFromEdge ? 1 : 0) << ' ' << i.trees;
	// (the weather's dynamics after it: a save from before them reads without, ClimateBase's then)
	o << " dyn";
	for (int s = 0; s < 4; s++)
		o << ' ' << pace[s] << ' ' << windiness[s] << ' ' << windFrom[s];
	o << ' ' << fronts;
	for (int s = 0; s < 4; s++)
		for (int w = WEATHER_CLASSIC_COUNT; w < WEATHER_COUNT; w++)
			o << ' ' << weights[s][w];
	o << ' ' << i.windFrom << ' ' << i.upwindSea << ' ' << (i.warmCurrent ? 1 : 0);
	o << " rose";
	for (int s = 0; s < 4; s++)
		o << ' ' << windSteady[s] << ' ' << airMassC[s];
	o << ' ' << windTail << ' ' << windSecondAt << ' ' << windSecond;
	return o.str();
}

// (a save line without a wind rose: the class's own)
static void RoseFromBase(ClimateProfile& p)
{
	const ClimateProfile b = ClimateBase(p.cls);
	for (int s = 0; s < 4; s++) {
		p.windSteady[s] = b.windSteady[s];
		p.airMassC[s] = b.airMassC[s];
	}
	p.windTail = b.windTail;
	p.windSecondAt = b.windSecondAt;
	p.windSecond = b.windSecond;
}

bool ClimateProfile::fromText(const std::string& line)
{
	std::istringstream l(line);
	ClimateProfile p;
	int m = 0, river = 0;
	l >> p.cls >> m;
	for (float& v : p.share) l >> v;
	l >> p.anchor;
	for (float& v : p.meanC) l >> v;
	l >> p.maxC >> p.rainFlood >> p.floodDamp >> p.annualRiseM >> p.annualStart >> p.annualPeak >> p.annualEnd >> p.snowmeltM;
	for (int s = 0; s < 4; s++)
		for (int w = 0; w < WEATHER_CLASSIC_COUNT; w++)
			l >> p.weights[s][w];
	ClimateInputs& i = p.inputs;
	l >> i.latitude >> i.seaShare >> i.waterShare >> i.forest >> i.desertShare >> i.snowShare >> i.reliefM >> i.meanHeightM >> i.steepShare >> river >> i.trees;
	if (l.fail() || !ClimateIsClass(p.cls))
		return false;
	p.mountain = m != 0;
	i.riverFromEdge = river != 0;
	std::string tag;
	if (l >> tag && tag == "dyn") {
		int warm = 0;
		for (int s = 0; s < 4; s++)
			l >> p.pace[s] >> p.windiness[s] >> p.windFrom[s];
		l >> p.fronts;
		for (int s = 0; s < 4; s++)
			for (int w = WEATHER_CLASSIC_COUNT; w < WEATHER_COUNT; w++)
				l >> p.weights[s][w];
		l >> i.windFrom >> i.upwindSea >> warm;
		i.warmCurrent = warm != 0;
		if (l.fail())
			return false;
		std::string rose;
		if (l >> rose && rose == "rose") {
			for (int s = 0; s < 4; s++)
				l >> p.windSteady[s] >> p.airMassC[s];
			l >> p.windTail >> p.windSecondAt >> p.windSecond;
			if (l.fail())
				return false;
		}
		else
			RoseFromBase(p);
	}
	else {
		// (a save from before the dynamics: the class's own, the rain as it was, no gales; the wind
		// by the latitude)
		const ClimateProfile b = ClimateBase(p.cls);
		for (int s = 0; s < 4; s++) {
			p.pace[s] = b.pace[s];
			p.windiness[s] = b.windiness[s];
			p.windFrom[s] = ClimateWindFrom(i.latitude);
		}
		p.fronts = b.fronts;
		i.windFrom = ClimateWindFrom(i.latitude);
		RoseFromBase(p);
	}

	*this = p;
	return true;
}

int ClimateWeatherFromKey(const std::string& key)
{
	std::string k = Lower(key);
	for (char& c : k)
		if (c == '_' || c == '-')
			c = ' ';
	if (k == "heavyrain")
		k = "heavy rain";
	for (int w = 0; w < WEATHER_COUNT; w++)
		if (k == WEATHER_KEYS[w])
			return w;
	return -1;
}

int ClimateChainState(int w)
{
	return w == WEATHER_SNOW || w == WEATHER_SLEET ? WEATHER_RAIN : w == WEATHER_BLIZZARD ? WEATHER_HEAVY_RAIN : w;
}

namespace {
	// how near two weathers are (one spell to the next; symmetric): the rain's kinds to each
	// other, clouds before and after everything, heat to a thunderstorm and drought, showers to
	// clearing; fog and gales seldom meet
	float Nearness(int a, int b)
	{
		enum { C = WEATHER_CLEAR, O = WEATHER_CLOUDY, R = WEATHER_RAIN, H = WEATHER_HEAVY_RAIN, T = WEATHER_THUNDERSTORM,
			F = WEATHER_FOG, X = WEATHER_HEATWAVE, D = WEATHER_DROUGHT, S = WEATHER_SHOWERS, G = WEATHER_GALE };
		struct Pair { int a, b; float v; };
		static const Pair pairs[] = {
			{ C, O, 1.0f }, { C, R, 0.25f }, { C, H, 0.1f }, { C, T, 0.3f }, { C, F, 0.8f }, { C, X, 1.0f }, { C, D, 0.8f }, { C, S, 0.8f }, { C, G, 0.3f },
			{ O, R, 1.0f }, { O, H, 0.5f }, { O, T, 0.4f }, { O, F, 0.8f }, { O, X, 0.2f }, { O, D, 0.3f }, { O, S, 0.7f }, { O, G, 0.6f },
			{ R, H, 1.0f }, { R, T, 0.4f }, { R, F, 0.5f }, { R, X, 0.05f }, { R, D, 0.05f }, { R, S, 1.0f }, { R, G, 0.7f },
			{ H, T, 0.6f }, { H, F, 0.2f }, { H, X, 0.05f }, { H, D, 0.05f }, { H, S, 0.8f }, { H, G, 1.0f },
			{ T, F, 0.2f }, { T, X, 1.0f }, { T, D, 0.3f }, { T, S, 0.8f }, { T, G, 0.6f },
			{ F, X, 0.1f }, { F, D, 0.1f }, { F, S, 0.2f }, { F, G, 0.05f },
			{ X, D, 1.0f }, { X, S, 0.2f }, { X, G, 0.1f },
			{ D, S, 0.1f }, { D, G, 0.4f },
			{ S, G, 0.6f },
		};
		if (a == b) // (another spell of the same: the calm ones more readily than the storms)
			return a == C || a == O || a == F || a == D || a == X ? 0.5f : 0.2f;
		for (const Pair& p : pairs)
			if ((p.a == a && p.b == b) || (p.a == b && p.b == a))
				return p.v;
		return 0.05f;
	}
}

void ClimateWeatherChain(const float weightsIn[WEATHER_COUNT], float fronts, float P[WEATHER_COUNT][WEATHER_COUNT])
{
	constexpr int N = WEATHER_COUNT;
	// the chain's states: snow and sleet with the rain, the blizzard with the heavy rain
	double w[N] = {}, total = 0.0;
	for (int i = 0; i < N; i++) {
		w[ClimateChainState(i)] += std::max(weightsIn[i], 0.0f);
		total += std::max(weightsIn[i], 0.0f);
	}
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			P[i][j] = 0.0f;
	if (total <= 0.0)
		return;
	for (double& v : w)
		v /= total;
	// a symmetric flow M[i][j] = s_i w_i A_ij s_j w_j whose rows sum to w_i (so the chain stays in
	// each weather w_i of the time): s by symmetric scaling (Sinkhorn's), in doubles, a fixed count
	double A[N][N], s[N];
	for (int i = 0; i < N; i++) {
		s[i] = 1.0;
		for (int j = 0; j < N; j++)
			A[i][j] = Nearness(i, j);
	}
	for (int it = 0; it < 200; it++)
		for (int i = 0; i < N; i++) {
			if (w[i] <= 0.0)
				continue;
			double r = 0.0;
			for (int j = 0; j < N; j++)
				r += A[i][j] * s[j] * w[j];
			r *= s[i];
			if (r > 0.0)
				s[i] /= std::sqrt(r);
		}
	double M[N][N];
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			M[i][j] = s[i] * w[i] * A[i][j] * s[j] * w[j];
	// the fronts: a circulation along clear, clouding over, rain, showers, clearing (and heat
	// breaking in a thunderstorm, then clearing): added one way and taken the other, every
	// weather's in and out flows stay equal, so the shares stay theirs
	auto cycle = [&](std::initializer_list<int> order, float strength) {
		const std::vector<int> c(order);
		double least = 1e30;
		for (size_t k = 0; k < c.size(); k++) {
			const int a = c[k], b = c[(k + 1) % c.size()];
			if (w[a] <= 0.0)
				return;
			least = std::min(least, std::min(M[a][b], M[b][a]));
		}
		const double f = 0.9 * strength * least;
		for (size_t k = 0; k < c.size(); k++) {
			const int a = c[k], b = c[(k + 1) % c.size()];
			M[a][b] += f;
			M[b][a] -= f;
		}
	};
	cycle({ WEATHER_CLEAR, WEATHER_CLOUDY, WEATHER_RAIN, WEATHER_SHOWERS }, std::clamp(fronts, 0.0f, 1.0f));
	cycle({ WEATHER_HEATWAVE, WEATHER_THUNDERSTORM, WEATHER_CLEAR }, 0.6f);
	for (int i = 0; i < N; i++) {
		double row = 0.0;
		for (int j = 0; j < N; j++)
			row += std::max(M[i][j], 0.0);
		for (int j = 0; j < N; j++)
			P[i][j] = w[i] > 0.0 && row > 0.0 ? (float)(std::max(M[i][j], 0.0) / row) : (float)w[j];
	}
}

float ClimateWindAway(const ClimateProfile& p, int season, float fromDeg)
{
	const float d = (fromDeg - p.windFrom[std::clamp(season, 0, 3)]) * 3.14159265f / 180.0f;
	return 0.5f * (1.0f - dm::cos(d));
}

float ClimateMeanAway(const ClimateProfile& p, int season)
{
	// (the rose's own mean of ClimateWindAway, by its 72 bins: the tail at 1/2, the peaks by their curves)
	season = std::clamp(season, 0, 3);
	const float k = std::max(p.windSteady[season], 0.05f), tail = std::clamp(p.windTail, 0.0f, 1.0f);
	const float second = std::min(std::clamp(p.windSecond, 0.0f, 1.0f), 1.0f - tail), main = 1.0f - tail - second;
	const float off = p.windSecondAt * 3.14159265f / 180.0f;
	float sa = 0.0f, sb = 0.0f, ma = 0.0f, mb = 0.0f;
	for (int i = 0; i < 72; i++) {
		const float d = (i + 0.5f) * (2.0f * 3.14159265f / 72);
		const float a = dm::exp(k * (dm::cos(d) - 1.0f)), b = dm::exp(k * (dm::cos(d - off) - 1.0f));
		sa += a;
		sb += b;
		ma += a * 0.5f * (1.0f - dm::cos(d));
		mb += b * 0.5f * (1.0f - dm::cos(d));
	}
	return 0.5f * tail + main * ma / sa + second * mb / sb;
}

float ClimateDrawWindFrom(const ClimateProfile& p, int season, int chainState, float r)
{
	// 72 bins of 5 degrees: the tail even, the peak and the second peak as von Mises curves
	// (exp(k (cos d - 1)), each scaled to its share)
	season = std::clamp(season, 0, 3);
	float k = std::max(p.windSteady[season], 0.05f), tail = std::clamp(p.windTail, 0.0f, 1.0f), second = std::clamp(p.windSecond, 0.0f, 1.0f);
	// (the rain comes on the prevailing wind; the clear, still, hot or foggy spells more often
	// from elsewhere: an easterly's cold clear winter days)
	if (chainState == WEATHER_RAIN || chainState == WEATHER_HEAVY_RAIN || chainState == WEATHER_SHOWERS || chainState == WEATHER_GALE) {
		k *= 1.4f;
		tail *= 0.6f;
		second *= 0.5f;
	}
	else if (chainState == WEATHER_CLEAR || chainState == WEATHER_FOG || chainState == WEATHER_HEATWAVE || chainState == WEATHER_DROUGHT) {
		k *= 0.75f;
		tail *= 1.4f;
		second *= 1.6f;
	}
	tail = std::min(tail, 1.0f);
	second = std::min(second, 1.0f - tail);
	const float main = 1.0f - tail - second;
	const int N = 72;
	float a[N], b[N], sa = 0.0f, sb = 0.0f;
	for (int i = 0; i < N; i++) {
		const float d = (i + 0.5f) * (2.0f * 3.14159265f / N);
		a[i] = dm::exp(k * (dm::cos(d) - 1.0f));
		b[i] = dm::exp(k * (dm::cos(d - p.windSecondAt * 3.14159265f / 180.0f) - 1.0f));
		sa += a[i];
		sb += b[i];
	}
	float total = 0.0f, w[N];
	for (int i = 0; i < N; i++) {
		w[i] = tail / N + main * a[i] / sa + second * b[i] / sb;
		total += w[i];
	}
	float x = std::clamp(r, 0.0f, 0.999999f) * total;
	int i = 0;
	for (; i < N - 1; i++) {
		if (x < w[i])
			break;
		x -= w[i];
	}
	// (the bins are centred on the prevailing wind: bin 0 from -2.5 to +2.5 degrees)
	const float within = w[i] > 0.0f ? std::clamp(x / w[i], 0.0f, 1.0f) : 0.5f;
	float from = p.windFrom[season] + (i + within) * (360.0f / N) - 180.0f / N;
	from -= 360.0f * std::floor(from / 360.0f);
	return from;
}

int ClimateDrawWeather(const float row[WEATHER_COUNT], float r)
{
	float total = 0.0f;
	for (int w = 0; w < WEATHER_COUNT; w++)
		total += row[w];
	if (total <= 0.0f)
		return WEATHER_CLEAR;
	r *= total;
	int last = WEATHER_CLEAR;
	for (int w = 0; w < WEATHER_COUNT; w++) {
		if (row[w] <= 0.0f)
			continue;
		last = w;
		if (r < row[w])
			return w;
		r -= row[w];
	}
	return last;
}

int ClimatePrecipitation(int state, float T, int previous)
{
	// (a little hysteresis: the kind falling now holds on half a degree past its line)
	const bool wasSnow = previous == WEATHER_SNOW || previous == WEATHER_BLIZZARD;
	const bool wasSleet = previous == WEATHER_SLEET;
	const float snowLine = wasSnow ? 0.5f : 0.0f, rainLine = wasSleet || wasSnow ? 2.5f : 2.0f;
	switch (state) {
	case WEATHER_RAIN:
	case WEATHER_SNOW:
	case WEATHER_SLEET:
		return T <= snowLine ? WEATHER_SNOW : T <= rainLine ? WEATHER_SLEET : WEATHER_RAIN;
	case WEATHER_HEAVY_RAIN:
	case WEATHER_BLIZZARD:
		return T <= snowLine ? WEATHER_BLIZZARD : T <= rainLine ? WEATHER_SLEET : WEATHER_HEAVY_RAIN;
	case WEATHER_SHOWERS:
		return T <= snowLine ? WEATHER_SNOW : WEATHER_SHOWERS; // (snow showers fall as snow)
	default:
		return state;
	}
}

bool OriginalMapLatitude(const std::string& mapPath, float& latitude)
{
	// docs/engine/map-climate.md A5: the Kingmaker provinces from their marker on the campaign map
	// (a linear fit from Angland, 52 N, to Andalus, 37.5 N), the multiplayer maps by their name
	// and look
	static const std::map<std::string, float> table = {
		{ "ch2_angland", 52 }, { "ch2_rusland", 51 }, { "ch2_tharingia", 50 }, { "ch2_cravant", 49 }, { "ch2_bohemundia", 48 },
		{ "ch2_losatia", 48 }, { "ch2_valakia", 47 }, { "ch2_aquilos", 47 }, { "ch2_amboise", 46.5f }, { "ch2_ostrovir", 44.5f },
		{ "ch2_illyricus", 44 }, { "ch2_magiaria", 44 }, { "ch2_dacianus", 44 }, { "ch2_occitania", 44 }, { "ch2_ibericus", 43.5f },
		{ "ch2_ryetia", 43 }, { "ch2_etruscia", 39 }, { "ch2_liguriensis", 39 }, { "ch2_akaia", 38.5f }, { "ch2_burgosia", 38 },
		{ "ch2_andalus", 37.5f }, { "ch2_samnos", 37 },
		{ "8 player flynn's fjords", 61 }, { "4 player snow peak", 62 }, { "4 player sutherlands siege", 58 }, { "3 player 3 isles", 57 },
		{ "4 player four islands", 55 }, { "2 player lakes", 54 }, { "8 player fields of gothnak", 53 }, { "2 player heavy forest", 52 },
		{ "6 player cufflin's cove", 51 }, { "7 player van berger hill", 51 }, { "2 player coastline", 50 }, { "2 player battleground", 50 },
		{ "6 player tribes unite", 50 }, { "2 player fortress", 49 }, { "4 player addo's cross", 49 }, { "2 player forking river", 48 },
		{ "2 player raised centre", 48 }, { "4 player fields of blood", 48 }, { "8 player continent", 48 }, { "2 player 4 peaks", 47 },
		{ "5 player marjoria's keep", 47 }, { "2 player horseshoe", 46 }, { "2 player valley", 46 }, { "5 player morden pass", 46 },
		{ "6 player great river", 45 }, { "3 player the bad place", 45 }, { "6 player rocky valleys", 43 }, { "3 player plateau", 42 },
		{ "2 player olympus", 40 }, { "3 player ysuma island", 38 }, { "7 player battle of abbasid", 35 },
	};
	// the multiplayer maps' terrains (Maps\<x>\<x>.bcm, which games and the editor know them by:
	// server.mapFile); the provinces' are named as their levels
	static const std::map<std::string, std::string> terrains = {
		{ "128_4peaks", "2 player 4 peaks" }, { "128_plateaunik", "2 player battleground" }, { "128_coastline", "2 player coastline" },
		{ "128_forking_river", "2 player forking river" }, { "128_fortress", "2 player fortress" }, { "128_heavy_forest", "2 player heavy forest" },
		{ "256_horseshoe", "2 player horseshoe" }, { "128_lake", "2 player lakes" }, { "128_olympus", "2 player olympus" },
		{ "128_raised_centre", "2 player raised centre" }, { "128_valley", "2 player valley" }, { "200_3_isles", "3 player 3 isles" },
		{ "128_plateau", "3 player plateau" }, { "256_bad_place", "3 player the bad place" }, { "ysuma island", "3 player ysuma island" },
		{ "256_level_world", "4 player addo's cross" }, { "fields of blood", "4 player fields of blood" }, { "256_4_islands", "4 player four islands" },
		{ "256_snow_peak", "4 player snow peak" }, { "sutherlands siege", "4 player sutherlands siege" }, { "marjoria's keep", "5 player marjoria's keep" },
		{ "morden pass", "5 player morden pass" }, { "300_chokepoints", "6 player cufflin's cove" }, { "320_great_river", "6 player great river" },
		{ "320_rocky_valleys", "6 player rocky valleys" }, { "tribes unite", "6 player tribes unite" }, { "battle of abbasid", "7 player battle of abbasid" },
		{ "van berger hill", "7 player van berger hill" }, { "448_continent", "8 player continent" }, { "fields of gothnak", "8 player fields of gothnak" },
		{ "320 flynn's fjord", "8 player flynn's fjords" },
	};
	std::string s = mapPath;
	const size_t slash = s.find_last_of("\\/");
	if (slash != std::string::npos)
		s = s.substr(slash + 1);
	const size_t dot = s.rfind('.');
	if (dot != std::string::npos)
		s = s.substr(0, dot);
	s = Lower(s);
	if (const auto t = terrains.find(s); t != terrains.end())
		s = t->second;
	const auto it = table.find(s);
	if (it == table.end())
		return false;
	latitude = it->second;
	return true;
}
