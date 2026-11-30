// wkbai - the map's climate (see Climate.h)
// Licensed under the GNU General Public License 3

#include "Climate.h"
#include "terrain.h"
#include "TrnTextureDb.h"
#include "file.h"
#include "util/DetMath.h"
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

	const char* NAMES[CLIMATE_COUNT] = { "Classic", "Temperate oceanic", "Continental", "Mediterranean", "Steppe", "Hot desert",
		"River oasis", "Monsoon", "Tropical rainforest", "Subarctic" };
	const char* KEYS[CLIMATE_COUNT] = { "classic", "oceanic", "continental", "mediterranean", "steppe", "desert",
		"river oasis", "monsoon", "rainforest", "subarctic" };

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
	};
	const char* SEASON_KEYS[4] = { "spring", "summer", "autumn", "winter" };
	const char* WEATHER_KEYS[WEATHER_COUNT] = { "clear", "cloudy", "rain", "heavy rain", "thunderstorm", "fog", "snow", "blizzard", "heatwave", "drought" };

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
		const nlohmann::json j = nlohmann::json::parse(std::string(data, size), nullptr, false);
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

const char* ClimateName(int cls) { return cls >= 0 && cls < CLIMATE_COUNT ? NAMES[cls] : cls == CLIMATE_AUTO ? "From the map" : "The map's"; }
const char* ClimateKey(int cls) { return cls >= 0 && cls < CLIMATE_COUNT ? KEYS[cls] : cls == CLIMATE_AUTO ? "auto" : "map"; }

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
	for (int c = 0; c < CLIMATE_COUNT; c++)
		if (k == KEYS[c] || k == Lower(NAMES[c]))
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
	cls = std::clamp(cls, 0, CLIMATE_COUNT - 1);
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
	if (cls != CLIMATE_CLASSIC)
		ApplyDataFile(cls, p);
	return p;
}

ClimateInputs MeasureClimate(const Terrain* t, const std::vector<std::pair<float, float>>& trees, float latitude)
{
	ClimateInputs in;
	in.latitude = latitude;
	in.trees = (int)trees.size();
	if (!t)
		return in;
	const auto [w, h] = t->getNumPlayableTiles();
	if (w <= 0 || h <= 0)
		return in;
	std::vector<uint8_t> sea = t->seaTiles.size() == (size_t)w * h ? t->seaTiles : OpenSeaTiles(const_cast<Terrain*>(t));
	int water = 0, seaCount = 0, land = 0, desert = 0, snow = 0, steep = 0;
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
	const float sea = in.seaShare, d = in.desertShare, snow = in.snowShare, f = in.forest;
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
	else
		c = sea >= 0.2f && snow < 0.1f && lat < 64.0f ? CLIMATE_OCEANIC : CLIMATE_SUBARCTIC;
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
	if (forced >= 0 && forced < CLIMATE_COUNT)
		cls = forced;
	ClimateProfile p = ClimateBase(cls);
	p.inputs = in;
	if (cls == CLIMATE_CLASSIC)
		return p;
	const float o = std::clamp(in.seaShare / 0.25f, 0.0f, 1.0f);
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
		p.meanC[s] = mean + (p.meanC[s] - mean) * (1.0f - 0.4f * o) - 0.0065f * in.meanHeightM;
	for (int s = 0; s < 4; s++) {
		float* w = p.weights[s];
		w[WEATHER_FOG] *= (1.0f + o) * (1.0f + 0.5f * f);
		for (int k : { WEATHER_RAIN, WEATHER_HEAVY_RAIN, WEATHER_THUNDERSTORM })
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
		for (int w = 0; w < WEATHER_COUNT; w++)
			o << ' ' << weights[s][w];
	const ClimateInputs& i = inputs;
	o << ' ' << i.latitude << ' ' << i.seaShare << ' ' << i.waterShare << ' ' << i.forest << ' ' << i.desertShare << ' ' << i.snowShare << ' '
		<< i.reliefM << ' ' << i.meanHeightM << ' ' << i.steepShare << ' ' << (i.riverFromEdge ? 1 : 0) << ' ' << i.trees;
	return o.str();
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
		for (int w = 0; w < WEATHER_COUNT; w++)
			l >> p.weights[s][w];
	ClimateInputs& i = p.inputs;
	l >> i.latitude >> i.seaShare >> i.waterShare >> i.forest >> i.desertShare >> i.snowShare >> i.reliefM >> i.meanHeightM >> i.steepShare >> river >> i.trees;
	if (l.fail() || p.cls < 0 || p.cls >= CLIMATE_COUNT)
		return false;
	p.mountain = m != 0;
	i.riverFromEdge = river != 0;
	*this = p;
	return true;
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
