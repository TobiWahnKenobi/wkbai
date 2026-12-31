// wkbai - the server's day and night, seasons and weather (see ServerEnvironment.h)
// Licensed under the GNU General Public License 3

#include "ServerEnvironment.h"
#include "util/DetMath.h"
#include "server.h"
#include "network.h"
#include "terrain.h"
#include "TrnTextureDb.h"
#include "tags.h"
#include "util/SimRandom.h"
#include "gameset/gameset.h"
#include "gameset/GameObjBlueprint.h"
#include "gameset/ScriptContext.h"
#include "gameset/actions.h"
#include "MovementController.h"
#include "gfx/EnhancedTerrainData.h"
#include "WaterDesign.h"
#include "FogKinds.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <sstream>

namespace {
	constexpr float PI = 3.14159265358979f;
	float Rand01() { return SimRand() / (float)SIM_RAND_MAX; }
	float Approach(float x, float target, float up, float down) {
		return x < target ? std::min(target, x + up) : std::max(target, x - down);
	}
	float Quantize(float x, float step) { return std::round(x / step) * step; }
	// gentle, normal, harsh: how far a season strays from the year's mean, and how its extreme
	// weather comes
	const float SEVERITY_SCALE[3] = { 0.6f, 1.0f, 1.45f };
	bool IsHarshWeather(int w) {
		return w == WEATHER_HEAVY_RAIN || w == WEATHER_THUNDERSTORM || w == WEATHER_BLIZZARD || w == WEATHER_HEATWAVE || w == WEATHER_DROUGHT
			|| w == WEATHER_GALE;
	}
	// each season's weather, by weight (spring, summer, autumn, winter)
	const float WEATHER_WEIGHTS[4][WEATHER_COUNT] = {
		//  clear cloudy rain  heavy storm fog   snow  blizz heat  drought
		{ 3.0f, 3.0f, 3.0f, 1.2f, 1.0f, 1.5f, 0.4f, 0.0f, 0.0f, 0.0f },
		{ 4.0f, 2.0f, 1.0f, 0.5f, 2.0f, 0.3f, 0.0f, 0.0f, 1.5f, 0.8f },
		{ 2.0f, 3.0f, 3.0f, 2.0f, 1.0f, 3.0f, 0.3f, 0.0f, 0.0f, 0.0f },
		{ 2.0f, 3.0f, 0.6f, 0.0f, 0.0f, 2.0f, 4.0f, 1.2f, 0.0f, 0.0f },
	};
	// what each weather looks like: clouds, precipitation, fog
	struct WeatherLook { float cloud, precip, fog; };
	const WeatherLook WEATHER_LOOK[WEATHER_COUNT] = {
		{ 0.05f, 0.0f, 0.0f }, { 0.6f, 0.0f, 0.0f }, { 0.85f, 0.5f, 0.0f }, { 0.95f, 1.0f, 0.1f }, { 1.0f, 0.9f, 0.0f },
		{ 0.5f, 0.0f, 0.85f }, { 0.85f, 0.6f, 0.1f }, { 1.0f, 1.0f, 0.4f }, { 0.0f, 0.0f, 0.0f }, { 0.05f, 0.0f, 0.0f },
		// showers (their clouds and rain come and go: update), sleet, a gale
		{ 0.7f, 0.6f, 0.0f }, { 0.9f, 0.55f, 0.1f }, { 0.55f, 0.0f, 0.0f },
	};
	// the weather's pull on the temperature (degrees C)
	const float WEATHER_TEMPERATURE[WEATHER_COUNT] = { 0.0f, -1.0f, -2.0f, -3.0f, -3.0f, -1.0f, -2.0f, -7.0f, 8.0f, 5.0f, -1.5f, -2.0f, -2.0f };
	// the water's level, metres: floods in heavy rain, low water in drought
	const float WEATHER_WATER[WEATHER_COUNT] = { 0.0f, 0.0f, 0.5f, 1.5f, 1.0f, 0.0f, 0.0f, 0.0f, -0.7f, -1.5f, 0.3f, 0.3f, 0.0f };
	float Hash01(uint32_t n)
	{
		n ^= n >> 16; n *= 0x7feb352du; n ^= n >> 15; n *= 0x846ca68bu; n ^= n >> 16;
		return (n & 0xFFFFFFu) / 16777216.0f;
	}
	uint32_t TimeBits(float t)
	{
		uint32_t b;
		memcpy(&b, &t, 4);
		return b;
	}

	bool ContainsCI(const std::string& s, const char* what) {
		std::string a = s;
		for (char& c : a) c = (char)std::tolower((unsigned char)c);
		return a.find(what) != std::string::npos;
	}
}

uint8_t ServerEnvironment::kindOf(const GameObjBlueprint* bp) const
{
	auto it = kinds.find(bp);
	if (it != kinds.end())
		return it->second;
	uint8_t k = K_OTHER;
	const std::string& n = bp->name;
	if (bp->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
		if (n.size() >= 10 && n.compare(n.size() - 10, 10, "Foundation") == 0)
			k = K_FOUNDATION;
		else if (ContainsCI(n, "manor") || ContainsCI(n, "village") || ContainsCI(n, "keep") || ContainsCI(n, "castle") || ContainsCI(n, "palace"))
			k = K_SHELTER;
	}
	else if (bp->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
		static const char* machines[] = { "cart", "boat", "ram", "bombard", "trebuchet", "catapult", "cannon", "siege", "elemental",
			"ship", "cog", "infernal", "mangonel", "ballista", "tower", "rocket", "organ", "engine" };
		if (n.rfind("Dead ", 0) == 0)
			k = K_OTHER;
		else if (ContainsCI(n, "undead") || ContainsCI(n, "gibbering horde"))
			k = K_UNDEAD;
		else {
			k = K_LIVING;
			for (const char* m : machines)
				if (ContainsCI(n, m))
					k = K_MACHINE;
		}
	}
	kinds[bp] = k;
	return k;
}

float ServerEnvironment::speedFactorFor(const ServerGameObject* obj) const
{
	if (!enabled() || obj->blueprint->canWalkOnWater())
		return 1.0f;
	// the undead: the mud drags at them far more (to a quarter of their speed on soaked ground)
	if (kindOf(obj->blueprint) == K_UNDEAD)
		return std::clamp(Quantize(1.0f - 0.75f * state.wetness - 0.35f * state.snowCover, 0.05f), 0.25f, 1.0f);
	// a peasant's walk to its shelter and back, sped up on short days (PeasantLodging)
	if (obj->lodgeSpeed != 1.0f)
		return state.speedFactor * obj->lodgeSpeed;
	return state.speedFactor;
}

float ServerEnvironment::fireRisk() const
{
	if (!settings.seasons || (state.weather != WEATHER_HEATWAVE && state.weather != WEATHER_DROUGHT))
		return 0.0f;
	const float base = state.weather == WEATHER_HEATWAVE ? 1.0f : 0.75f;
	return std::clamp(base * SEVERITY_SCALE[std::clamp(state.severity, 0, 2)] - state.wetness - state.rain, 0.0f, 1.5f);
}

// how well the land burns: grass, fields, meadows and forest floor well, bare ground less, rock,
// sand, snow, roads and water not; trees around it more
float ServerEnvironment::fuelAt(Server& server, const Vector3& pos)
{
	Terrain* t = server.terrain;
	const auto [w, h] = t->getNumPlayableTiles();
	const int tx = (int)(pos.x / 5.0f), tz = (int)(pos.z / 5.0f);
	if (tx < 0 || tz < 0 || tx >= w || tz >= h)
		return 0.0f;
	const TerrainTile* tile = t->getPlayableTile(tx, tz);
	if (!tile || tile->fullOfWater || state.snowCover > 0.2f)
		return 0.0f;
	float fuel = 0.6f;
	if (tile->texture && tile->texture->grp) {
		const std::string& g = tile->texture->grp->name;
		if (ContainsCI(g, "grass") || ContainsCI(g, "field") || ContainsCI(g, "meadow") || ContainsCI(g, "forest") || ContainsCI(g, "moss") || ContainsCI(g, "green"))
			fuel = 1.0f;
		else if (ContainsCI(g, "rock") || ContainsCI(g, "sand") || ContainsCI(g, "snow") || ContainsCI(g, "road") || ContainsCI(g, "river") || ContainsCI(g, "beach")
			|| ContainsCI(g, "stone") || ContainsCI(g, "cliff") || ContainsCI(g, "water") || ContainsCI(g, "cobble") || ContainsCI(g, "path"))
			fuel = 0.05f;
	}
	int greenTrees = 0, burntTrees = 0;
	if (server.tiles)
		for (int dz = -1; dz <= 1; dz++)
			for (int dx = -1; dx <= 1; dx++) {
				if (tx + dx < 0 || tz + dz < 0 || tx + dx >= w || tz + dz >= h)
					continue;
				for (const auto& ref : server.tiles[(tz + dz) * w + tx + dx].objList)
					if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && ContainsCI(o->blueprint->name, "tree")) {
						if (charred.count(o->id))
							burntTrees++;
						else {
							fuel += 0.25f;
							greenTrees++;
						}
					}
			}
	// a burnt wood has nothing left to burn: it stops the next fire (igniteAt's least is 0.3)
	if (burntTrees >= 2 && burntTrees > greenTrees)
		return std::min(fuel, 0.2f);
	return std::min(fuel, 2.0f);
}

// how long the trees a patch lit burn on: the clients' flames shrink from 60 s, out at 90 s
static constexpr float TREE_FIRE_SECONDS = 80.0f;
// and until when they set the trees near them alight
static constexpr float TREE_SPREAD_SECONDS = 60.0f;

bool ServerEnvironment::igniteAt(Server& server, const Vector3& at, float life, int gen)
{
	if (fires.size() >= MAX_FIRE_PATCHES)
		return false;
	const auto [tw, th] = server.terrain->getNumPlayableTiles();
	const int tile = (int)(at.z / 5.0f) * tw + (int)(at.x / 5.0f);
	if (at.x < 0 || at.z < 0 || at.x >= tw * 5.0f || at.z >= th * 5.0f || burnt.count(tile))
		return false;
	for (const Wildfire& f : fires)
		if ((f.pos - at).sqlen2xz() < 4.0f * 4.0f)
			return false;
	const float fuel = fuelAt(server, at);
	if (fuel < 0.3f)
		return false;
	Wildfire f;
	f.pos = Vector3(at.x, server.terrain->getHeight(at.x, at.z), at.z);
	f.born = state.time;
	// (under trees, up to 1.6 times as long: the burning trees go on burning a while, play test 17:
	// "charred/burnt trees should burn a bit longer"; fuelAt counts a quarter more a tree, up to 2)
	f.life = life * (1.0f + 0.6f * std::clamp(fuel - 1.0f, 0.0f, 1.0f));
	f.gen = gen;
	burnt.insert(tile);
	if (charTrees(server, f.pos) > 0)
		f.trees = TREE_FIRE_SECONDS;
	static const GameObjBlueprint* burning = nullptr;
	static uint64_t of = 0; // (the game set's serial: a pointer, its address could be the last one's)
	if (of != server.gameSet->serial) {
		of = server.gameSet->serial;
		burning = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_CONTAINER, "Big Burning Object");
		if (!burning)
			burning = server.gameSet->findBlueprint(Tags::GAMEOBJCLASS_CONTAINER, "Burning Object");
	}
	// owned by a player, as the Firestorm's flames are (the client draws them in its colour): the
	// neutral player where the map has one, else the first
	ServerGameObject* owner = nullptr;
	if (ServerGameObject* level = server.getLevel())
		for (const auto& [type, children] : level->children)
			for (CommonGameObject* c : children)
				if (c->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && !((ServerGameObject*)c)->deleted
					&& (!owner || c->blueprint->name == "Neutral Player") && (!owner || owner->blueprint->name != "Neutral Player"))
					owner = (ServerGameObject*)c;
	if (burning && owner)
		if (ServerGameObject* v = server.spawnObject(burning, owner, f.pos, Vector3(0, Rand01() * 6.28f, 0)))
			f.visual = v;
	fires.push_back(f);
	stats.fireCells++;
	return true;
}

// the trees and bushes within 6 m of a burning patch are charred (only how they are drawn: no
// random numbers, the wood they hold as it was)
int ServerEnvironment::charTrees(Server& server, const Vector3& at)
{
	if (!server.tiles)
		return 0;
	int caught = 0;
	const auto [w, h] = server.terrain->getNumPlayableTiles();
	const int tx = (int)(at.x / 5.0f), tz = (int)(at.z / 5.0f);
	for (int dz = -2; dz <= 2; dz++)
		for (int dx = -2; dx <= 2; dx++) {
			if (tx + dx < 0 || tz + dz < 0 || tx + dx >= w || tz + dz >= h)
				continue;
			for (const auto& ref : server.tiles[(tz + dz) * w + tx + dx].objList)
				if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && (o->position - at).sqlen2xz() < 6.0f * 6.0f
					&& (ContainsCI(o->blueprint->name, "tree") || ContainsCI(o->blueprint->name, "bush")) && !ContainsCI(o->blueprint->name, "bird"))
					if (charred.insert(o->id).second) {
						charredOrder.push_back(o->id);
						caught += ContainsCI(o->blueprint->name, "tree") ? 1 : 0;
					}
		}
	return caught;
}

void ServerEnvironment::fireLanded(Server& server, const Vector3& pos, bool sure)
{
	const float risk = fireRisk();
	if (risk <= 0.0f || (!sure && Rand01() >= 0.35f * risk))
		return;
	// a large fire at once: the patch and a ring around it
	bool any = igniteAt(server, pos, 40.0f + 20.0f * Rand01());
	for (int i = 0; i < 4; i++) {
		const float a = Rand01() * 6.28f, d = 5.0f + 3.0f * Rand01();
		any |= igniteAt(server, pos + Vector3(dm::cos(a) * d, 0, dm::sin(a) * d), 30.0f + 20.0f * Rand01());
	}
	if (any) {
		stats.wildfires++;
		stats.fromMissiles++;
		if (trace)
			printf("ENVIRONMENT t=%.0f a flaming missile sets the land alight at (%.0f, %.0f)\n", state.time, pos.x, pos.z);
	}
}

void ServerEnvironment::updateFires(Server& server)
{
	const float risk = fireRisk();
	if (risk <= 0.0f && fires.empty()) {
		burnt.clear(); // the land grows back once the heat is over
		return;
	}
	const auto [aw, ah] = server.terrain->getPlayableArea();
	// the wind (Wind.h, with its effects on): the fires break out more often, spread faster and
	// further, mostly downwind (within an arc that narrows as it blows harder), burn hotter and out
	// sooner, and in a strong wind throw embers ahead. w 0 (off): every chance as without it, and
	// no random numbers more
	const float w = windFireFactor();
	const float downwind = dm::atan2(wind.dirZ, wind.dirX);
	auto spreadAngle = [&]() { return w > 0.0f ? downwind + (Rand01() - 0.5f) * 6.28f / (1.0f + 1.5f * w) : Rand01() * 6.28f; };
	// out of nowhere: once in about three minutes in a full heatwave, somewhere that burns
	if (risk > 0.0f && Rand01() < 0.006f * risk * (1.0f + 0.5f * w)) {
		for (int tries = 0; tries < 12; tries++) {
			const Vector3 at(Rand01() * aw, 0, Rand01() * ah);
			if (fuelAt(server, at) >= 0.9f && igniteAt(server, at, 25.0f + 20.0f * Rand01())) {
				stats.wildfires++;
				stats.spontaneous++;
				if (trace)
					printf("ENVIRONMENT t=%.0f a wildfire breaks out at (%.0f, %.0f)\n", state.time, at.x, at.z);
				break;
			}
		}
	}
	// from the burning buildings (whoever set them alight: torches, flaming arrows, lightning)
	if (risk > 0.0f) {
		const int alias = server.gameSet->aliases.names.getIndex("Burning Buildings");
		if (alias >= 0)
			for (const auto& ref : server.aliases[alias])
				if (ServerGameObject* b = ref.getFrom<Server>(); b && !b->deleted && Rand01() < 0.04f * risk * (1.0f + w)) {
					const float a = spreadAngle(), d = 7.0f + 6.0f * Rand01() + 3.0f * w;
					if (igniteAt(server, b->position + Vector3(dm::cos(a) * d, 0, dm::sin(a) * d), 25.0f + 15.0f * Rand01())) {
						stats.wildfires++;
						stats.fromBuildings++;
					}
				}
	}
	// spreading, burning out, the harm done
	const int hp = server.gameSet->items.names.getIndex("Hit Points");
	const int setFire = server.gameSet->actionSequences.names.getIndex("Set Fire to Building if Fire Proofing fails");
	const auto [tw, th] = server.terrain->getNumPlayableTiles();
	std::vector<std::pair<Vector3, float>> spreadTo; // where, the generation
	std::vector<std::pair<SrvGORef, float>> hurt;
	std::set<uint32_t> buildingsDone;
	// the weather putting the fires out, slowly: rain, snow falling and lying, and the cold make
	// them burn out sooner, as the weather comes on (its values rise over time: the oldest patches
	// go first), and damp air (the ground's wetness, fog, cloud, rain, snow) holds back their
	// spreading. Both from the weather as it is now: nothing kept, the same on every machine and
	// after a snapshot. (The user's play test 17: "Rain should slowly put out fires (as would snow
	// and cold). In humid air fire would also not spread as rapidly." It had been a step: a
	// patch's life cut to 0.4 above 0.3 of rain.)
	const float cold = std::clamp((5.0f - state.temperatureC) / 15.0f, 0.0f, 1.0f);
	const float douse = 1.0f + 1.5f * state.rain + 1.0f * state.snowfall + 0.8f * state.snowCover + 0.8f * cold;
	const float dryAir = std::clamp(1.0f - 0.6f * state.wetness - 0.5f * state.fog - 0.2f * state.cloudCover - 0.8f * state.rain - 0.5f * state.snowfall, 0.1f, 1.0f);
	for (size_t i = 0; i < fires.size();) {
		Wildfire& f = fires[i];
		const float age = state.time - f.born;
		const float burned = age * douse;
		const bool groundOut = burned > f.life / (1.0f + 0.4f * w);
		if (groundOut && burned > f.trees) {
			if (ServerGameObject* v = f.visual.get())
				server.deleteObject(v);
			fires.erase(fires.begin() + i);
			continue;
		}
		// to the land around: much in the heat, a little once it is over
		const float spread = 0.1f * std::max(risk, 0.15f) * (1.0f + w) * dryAir;
		const int reach = (int)(12.0f * std::max(risk, 0.3f) * (1.0f + 0.5f * w));
		if (!groundOut && f.gen < reach && Rand01() < spread) {
			const float a = spreadAngle(), d = 5.0f + 4.0f * Rand01() + 3.0f * w;
			spreadTo.push_back({ f.pos + Vector3(dm::cos(a) * d, 0, dm::sin(a) * d), (float)(f.gen + 1) });
		}
		// from a burning tree to the trees near it, in the heat and dry (no rain): the crowns catch
		// one another 6-14 m off, the more trees burn there the likelier (the user's play test 17:
		// "when a tree burns and it is hot and not raining there is a higher chance for nearby trees
		// to burn as well"). The trees in the tiles around in their order there (no new state: the
		// same on every machine and after a snapshot)
		if (f.trees > 0.0f && burned < TREE_SPREAD_SECONDS && risk > 0.0f && state.rain <= 0.0f && server.tiles && f.gen < reach + reach / 2) {
			auto isTree = [](const ServerGameObject* o) {
				return ContainsCI(o->blueprint->name, "tree") && !ContainsCI(o->blueprint->name, "bird");
			};
			const int fx = (int)(f.pos.x / 5.0f), fz = (int)(f.pos.z / 5.0f);
			int burningHere = 0;
			std::vector<Vector3> near;
			for (int dz = -3; dz <= 3; dz++)
				for (int dx = -3; dx <= 3; dx++) {
					if (fx + dx < 0 || fz + dz < 0 || fx + dx >= tw || fz + dz >= th)
						continue;
					for (const auto& ref : server.tiles[(fz + dz) * tw + fx + dx].objList)
						if (const ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && isTree(o)) {
							const float d2 = (o->position - f.pos).sqlen2xz();
							if (d2 < 6.0f * 6.0f) burningHere++;
							else if (d2 < 14.0f * 14.0f && !charred.count(o->id)) near.push_back(o->position); // (not one burnt already)
						}
				}
			if (burningHere > 0 && !near.empty() && Rand01() < 0.12f * risk * (1.0f + w) * dryAir * std::min(burningHere, 4) / 4.0f) {
				const size_t pick = std::min(near.size() - 1, (size_t)(Rand01() * near.size()));
				spreadTo.push_back({ near[pick], (float)(f.gen + 1) });
			}
		}
		// embers carried 12-30 m downwind (a strong wind and more)
		if (!groundOut && w > 1.0f && f.gen < reach && Rand01() < 0.04f * (w - 1.0f) * dryAir) {
			const float a = downwind + (Rand01() - 0.5f) * 0.6f, d = 12.0f + 7.0f * w * Rand01();
			spreadTo.push_back({ f.pos + Vector3(dm::cos(a) * d, 0, dm::sin(a) * d), (float)(f.gen + 1) });
		}
		// who is in it, what stands on it
		const int tx = (int)(f.pos.x / 5.0f), tz = (int)(f.pos.z / 5.0f);
		if (server.tiles)
			for (int dz = -1; dz <= 1; dz++)
				for (int dx = -1; dx <= 1; dx++) {
					if (tx + dx < 0 || tz + dz < 0 || tx + dx >= tw || tz + dz >= th)
						continue;
					auto& tile = server.tiles[(tz + dz) * tw + tx + dx];
					if (ServerGameObject* b = tile.building.getFrom<Server>(); b && !b->deleted && setFire >= 0
						&& buildingsDone.insert(b->id).second && Rand01() < 0.05f * (1.0f + w)) {
						SrvScriptContext ctx(&server, b);
						auto _ = ctx.change(ctx.sequenceExecutor, b);
						server.gameSet->actionSequences[setFire].run(&ctx);
						stats.buildingsFired++;
					}
					for (const auto& ref : tile.objList)
						if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER
							&& !o->blueprint->canWalkOnWater() && (o->position - f.pos).sqlen2xz() < 4.5f * 4.5f)
							hurt.emplace_back(o, 0.04f * (1.0f + 0.5f * w));
				}
		i++;
	}
	for (const auto& [at, gen] : spreadTo)
		igniteAt(server, at, 20.0f + 15.0f * Rand01(), (int)gen);
	for (auto& [ref, frac] : hurt)
		if (ServerGameObject* o = ref.get()) {
			const bool wasAlive = hp >= 0 && o->getItem(hp) > 0.0f;
			damage(server, o, frac, "burned to death");
			if (ServerGameObject* u = ref.get(); wasAlive && (!u || u->getItem(hp) <= 0.0f)) {
				stats.fireDeaths++;
				countDeath(o, 3);
			}
		}
	stats.fireCellsMost = std::max(stats.fireCellsMost, (int)fires.size());
	// (the tests: where the fire is, every 10 s: its patches' middle, and the wind)
	if (trace && !fires.empty() && (int)state.time % 10 == 0) {
		Vector3 mid;
		for (const Wildfire& f : fires)
			mid += f.pos;
		mid = mid * (1.0f / fires.size());
		printf("ENVIRONMENT t=%.0f fire: %zu patches around (%.0f, %.0f), %zu tiles burnt; wind factor %.2f to (%.2f, %.2f)\n", state.time, fires.size(),
			mid.x, mid.z, burnt.size(), w, wind.dirX, wind.dirZ);
	}
}

// ---- river currents (see ServerEnvironment.h) ----

void ServerEnvironment::prepareCurrents(Server& server)
{
	currentsPrepared = true;
	flowGrid.clear();
	currentTiles.clear();
	Terrain* t = server.terrain;
	if (!t)
		return;
	if (!floodPrepared)
		prepareFloods(server);
	const Terrain::AsRead asRead(t);
	const auto [w, h] = t->getNumPlayableTiles();
	const int W = (int)t->width, edge = (int)t->edge;
	// (the same flow the clients draw, from the terrain and the map's water design alone: no
	// graphics setting goes into it)
	const std::vector<uint8_t> flow = BuildWaterFlow(t);
	flowGrid.assign((size_t)w * h, FlowCell());
	auto toInt8 = [](float v) { return (int8_t)std::clamp((int)std::lround(v * 127.0f), -127, 127); };
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++) {
			const TerrainTile* tile = t->getPlayableTile(x, z);
			if (!tile || !tile->fullOfWater)
				continue;
			FlowCell& c = flowGrid[z * w + x];
			const size_t fi = ((size_t)(z + edge) * W + (x + edge)) * 4;
			c.water = true;
			if (fi + 3 < flow.size()) {
				c.dx = toInt8(flow[fi] / 255.0f * 2.0f - 1.0f);
				c.dz = toInt8(flow[fi + 1] / 255.0f * 2.0f - 1.0f);
				c.speed = flow[fi + 2];
			}
			const float mean = 0.25f * (t->getVertex(edge + x, edge + z) + t->getVertex(edge + x + 1, edge + z) + t->getVertex(edge + x, edge + z + 1)
				+ t->getVertex(edge + x + 1, edge + z + 1));
			const float depth = std::max(tile->waterLevel - mean, 0.0f);
			c.depth = (uint8_t)std::clamp((int)std::lround(depth / 0.02f), 0, 255);
			// (a waterway of the map's water design with its own speed: that)
			if (const WaterDesign* design = t->waterDesign.get(); design && !design->waterways.empty()) {
				// (its points' own speeds along it, where it has them)
				const float ms = design->designedSpeed(x * 5.0f + 2.5f, z * 5.0f + 2.5f);
				if (ms > 0.0f)
					c.designed = (uint8_t)std::clamp((int)std::lround(ms * 10.0f), 1, 255);
			}
			if (depth <= 1.5f)
				currentTiles.push_back(z * w + x);
		}
	// the way to the shore: down the distance from the land, over the water
	static const int nx[8] = { 1, -1, 0, 0, 1, 1, -1, -1 }, nz[8] = { 0, 0, 1, -1, 1, -1, 1, -1 };
	std::vector<int> dist((size_t)w * h, -1);
	std::vector<int> queue;
	for (int i = 0; i < w * h; i++)
		if (!flowGrid[i].water) {
			dist[i] = 0;
			queue.push_back(i);
		}
	for (size_t qi = 0; qi < queue.size(); qi++) {
		const int i = queue[qi], x = i % w, z = i / w;
		for (int k = 0; k < 8; k++) {
			const int ax = x + nx[k], az = z + nz[k];
			if (ax < 0 || az < 0 || ax >= w || az >= h || dist[az * w + ax] >= 0)
				continue;
			dist[az * w + ax] = dist[i] + 1;
			queue.push_back(az * w + ax);
		}
	}
	for (int i = 0; i < w * h; i++) {
		if (!flowGrid[i].water)
			continue;
		const int x = i % w, z = i / w;
		float sx = 0, sz = 0;
		for (int k = 0; k < 8; k++) {
			const int ax = x + nx[k], az = z + nz[k];
			if (ax < 0 || az < 0 || ax >= w || az >= h || dist[az * w + ax] < 0 || dist[az * w + ax] >= dist[i])
				continue;
			const float l = (k < 4) ? 1.0f : 0.7071f;
			sx += nx[k] * l;
			sz += nz[k] * l;
		}
		const float l = std::sqrt(sx * sx + sz * sz);
		if (l > 1e-4f) {
			flowGrid[i].sx = toInt8(sx / l);
			flowGrid[i].sz = toInt8(sz / l);
		}
	}
	// flooded land: the nearest water's flow, and the way away from it (12 tiles out at most)
	std::vector<int> source((size_t)w * h, -1);
	queue.clear();
	for (int i = 0; i < w * h; i++)
		if (flowGrid[i].water) {
			source[i] = i;
			queue.push_back(i);
		}
	for (size_t qi = 0; qi < queue.size(); qi++) {
		const int i = queue[qi], x = i % w, z = i / w;
		const int s = source[i];
		if (std::abs(x - s % w) + std::abs(z - s / w) >= 12)
			continue;
		for (int k = 0; k < 4; k++) {
			const int ax = x + nx[k], az = z + nz[k];
			if (ax < 0 || az < 0 || ax >= w || az >= h || source[az * w + ax] >= 0)
				continue;
			source[az * w + ax] = s;
			queue.push_back(az * w + ax);
		}
	}
	for (const FloodTile& ft : floodTiles) {
		const int s = source[ft.tile];
		if (s < 0 || s == ft.tile)
			continue;
		FlowCell& c = flowGrid[ft.tile];
		c.dx = flowGrid[s].dx;
		c.dz = flowGrid[s].dz;
		c.speed = flowGrid[s].speed;
		c.designed = flowGrid[s].designed;
		const float ax = (float)(ft.tile % w - s % w), az = (float)(ft.tile / w - s / w), l = std::sqrt(ax * ax + az * az);
		if (l > 0.0f) {
			c.sx = toInt8(ax / l);
			c.sz = toInt8(az / l);
		}
	}
	printf("River currents: %zu tiles of water to stand in, %zu flood tiles\n", currentTiles.size(), floodTiles.size());
}

const std::vector<int>& ServerEnvironment::wadeableTiles(Server& server)
{
	if (!currentsPrepared)
		prepareCurrents(server);
	return currentTiles;
}

ServerEnvironment::CurrentAt ServerEnvironment::currentAtTile(int ti) const
{
	CurrentAt c;
	if (ti < 0 || ti >= (int)flowGrid.size())
		return c;
	const FlowCell& f = flowGrid[ti];
	const float rise = state.waterRise;
	const bool flood = rise >= FLOOD_RISE;
	if (f.water) {
		c.water = true;
		c.metres = f.depth * 0.02f + std::max(rise, 0.0f) * (ti < (int)riseScale.size() ? riseScale[ti] : 1.0f);
		// (the tide's water lower: Tide.h; a flat the ebb has left is no water)
		if (const Terrain* t = Server::instance ? Server::instance->terrain : nullptr; t && t->tide && gridW > 0) {
			c.metres += t->tideOffset(t->edge + ti % gridW, t->edge + ti / gridW);
			if (c.metres <= 0.05f && !flood)
				return CurrentAt();
		}
		c.depth = flood ? DEPTH_FLOOD : c.metres <= 0.75f ? DEPTH_SHALLOW : DEPTH_NORMAL;
	}
	else {
		const int fi = ti < (int)floodIndex.size() ? floodIndex[ti] : -1;
		if (fi < 0 || !flood)
			return c;
		c.metres = floodTiles[fi].water + rise * floodTiles[fi].scale - floodTiles[fi].ground;
		if (c.metres <= 0.3f)
			return c;
		c.depth = DEPTH_FLOOD;
	}
	c.flow = (f.designed ? designedFlow(f.designed * 0.1f) : f.speed / 255.0f) * EnvWaterFlowFactor(rise, state.rain);
	c.speed = c.flow < FLOW_SLOW ? 0 : c.flow < FLOW_NORMAL ? 1 : 2;
	c.dir = Vector3(f.dx / 127.0f, 0, f.dz / 127.0f);
	if (c.dir.len2xz() > 1e-4f)
		c.dir = c.dir.normal2xz();
	c.shore = Vector3(f.sx / 127.0f, 0, f.sz / 127.0f);
	if (c.shore.len2xz() > 1e-4f)
		c.shore = c.shore.normal2xz();
	c.drag = CURRENT_DRAG[c.depth - 1][c.speed];
	c.harm = CURRENT_HARM[c.depth - 1][c.speed];
	return c;
}

float ServerEnvironment::designedFlow(float ms)
{
	if (ms <= 0.5f)
		return std::max(ms, 0.0f) / 0.5f * 0.3f;
	if (ms <= 1.2f)
		return 0.3f + (ms - 0.5f) / 0.7f * 0.15f;
	return 0.45f + (ms - 1.2f) * 0.2f;
}

uint8_t ServerEnvironment::waterHardiness(const GameObjBlueprint* bp) const
{
	auto it = hardiness.find(bp);
	if (it != hardiness.end())
		return it->second;
	const std::string& n = bp->name;
	uint8_t h = WATER_ANY;
	if (ContainsCI(n, "abaddon") || ContainsCI(n, "michael"))
		h = WATER_UNHARMED;
	else if (ContainsCI(n, "behemoth") || ContainsCI(n, "elemental") || ContainsCI(n, "horde spewer"))
		h = WATER_HUGE;
	else if (kindOf(bp) == K_MACHINE && !bp->canWalkOnWater())
		h = WATER_MACHINE;
	hardiness[bp] = h;
	return h;
}

ServerEnvironment::CurrentAt ServerEnvironment::currentHere(const Vector3& p) const
{
	// (none under the ice, as applyCurrents has it)
	if (!currentsPrepared || !settings.riverCurrents || (Server::instance && Server::instance->terrain && Server::instance->terrain->waterFrozen))
		return CurrentAt();
	const int x = (int)std::floor(p.x / 5.0f), z = (int)std::floor(p.z / 5.0f);
	if (x < 0 || z < 0 || gridW <= 0 || x >= gridW || z >= gridH)
		return CurrentAt();
	return currentAtTile(z * gridW + x);
}

bool ServerEnvironment::PathCost::around(const Vector3& a, const Vector3& b, int margin) const
{
	if (cost.empty())
		return false;
	const int x0 = std::clamp((int)std::floor(std::min(a.x, b.x) / 5.0f) - margin, 0, w), x1 = std::clamp((int)std::floor(std::max(a.x, b.x) / 5.0f) + margin + 1, 0, w);
	const int z0 = std::clamp((int)std::floor(std::min(a.z, b.z) / 5.0f) - margin, 0, h), z1 = std::clamp((int)std::floor(std::max(a.z, b.z) / 5.0f) + margin + 1, 0, h);
	auto at = [&](int x, int z) { return sum[(size_t)z * (w + 1) + x]; };
	return at(x1, z1) - at(x0, z1) - at(x1, z0) + at(x0, z0) > 0;
}

// the water the currents make dangerous now, for the path finding (only rebuilt when it changes)
void ServerEnvironment::buildPathCost(float now)
{
	pathCostAt = now;
	std::vector<std::pair<int, int32_t>> tiles;
	// (none under the ice: the ways go straight over a frozen river)
	if (settings.riverCurrents && currentsPrepared && !(Server::instance && Server::instance->terrain && Server::instance->terrain->waterFrozen)) {
		auto add = [&](int ti) {
			const CurrentAt c = currentAtTile(ti);
			if (c.depth != DEPTH_NONE)
				if (const int v = CURRENT_PATH_COST[c.depth - 1][c.speed]; v > 0)
					tiles.push_back({ ti, v });
		};
		for (int ti : currentTiles)
			add(ti);
		if (state.waterRise >= FLOOD_RISE)
			for (const FloodTile& ft : floodTiles)
				add(ft.tile);
		std::sort(tiles.begin(), tiles.end());
	}
	// the tide's flats (Tide.h): wadeable tidal water costs more while the tide rises (the land
	// units' ways keep to dry land unless the flats save much), a little while it falls
	if (tidesOn() && tides.any() && !tidalTiles.empty() && Server::instance) {
		bool rising[TIDE_REGIONS];
		for (int r = 0; r < TIDE_REGIONS; r++)
			rising[r] = r < tides.regions && TideShapeRate(settings, now, tides.lag[r]) > 0.0f;
		const Terrain* t = Server::instance->terrain;
		const int pw = gridW;
		for (const TidalTile& tt : tidalTiles) {
			if (tt.cls == 2 || pw <= 0)
				continue;
			const int fx = t->edge + tt.tile % pw, fz = t->edge + tt.tile / pw;
			const uint8_t r = tides.region[(size_t)fz * tides.width + fx];
			tiles.push_back({ tt.tile, rising[r < TIDE_REGIONS ? r : 0] ? (tt.cls == 0 ? 250 : 120) : 30 });
		}
		// (a tile with both a current's and the tide's cost: the higher)
		std::sort(tiles.begin(), tiles.end());
		std::vector<std::pair<int, int32_t>> merged;
		for (const auto& p : tiles)
			if (!merged.empty() && merged.back().first == p.first)
				merged.back().second = std::max(merged.back().second, p.second);
			else
				merged.push_back(p);
		tiles = std::move(merged);
	}
	if (tiles == pathCost.tiles && (!tiles.empty() || pathCost.cost.empty()))
		return;
	pathCost.tiles = std::move(tiles);
	if (pathCost.tiles.empty()) {
		pathCost.cost.clear();
		pathCost.sum.clear();
		return;
	}
	const int w = gridW, h = gridH;
	pathCost.w = w;
	pathCost.h = h;
	pathCost.cost.assign((size_t)w * h, 0);
	for (const auto& [ti, v] : pathCost.tiles)
		pathCost.cost[ti] = v;
	pathCost.sum.assign((size_t)(w + 1) * (h + 1), 0);
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++)
			pathCost.sum[(size_t)(z + 1) * (w + 1) + x + 1] = (pathCost.cost[(size_t)z * w + x] > 0 ? 1 : 0) + pathCost.sum[(size_t)z * (w + 1) + x + 1]
				+ pathCost.sum[(size_t)(z + 1) * (w + 1) + x] - pathCost.sum[(size_t)z * (w + 1) + x];
}

ServerEnvironment::CurrentAt ServerEnvironment::currentAt(Server& server, const Vector3& p)
{
	if (!currentsPrepared)
		prepareCurrents(server);
	const int x = (int)std::floor(p.x / 5.0f), z = (int)std::floor(p.z / 5.0f);
	if (x < 0 || z < 0 || gridW <= 0 || x >= gridW || z >= gridH)
		return CurrentAt();
	return currentAtTile(z * gridW + x);
}

namespace {
	// a leg of a walk the current gives (as ServerGameObject::startMovement's, at this speed, the
	// unit's animation as it is)
	void CurrentLeg(Server& server, ServerGameObject* o, const Vector3& to, float speed, bool swims)
	{
		const float now = server.timeManager.currentTime;
		// swimming: its "Swim" (its own, the Scout's, or one made from its walk: SwimAnim.h), else
		// (no walk to make one from) its walk, slower; wading
		// (shallow water, on its way): as it walks
		if (swims || !o->movement.isMoving()) {
			static uint64_t of = 0; // (the serial: another game set can be made at the same address)
			static int swimAnim = -1, moveAnim = -1;
			if (of != server.gameSet->serial) {
				of = server.gameSet->serial;
				swimAnim = server.gameSet->animations.names.getIndex("Swim");
				moveAnim = server.gameSet->animations.names.getIndex("Move");
			}
			const auto* app = o->blueprint->getAppearance(o->subtype, o->appearance);
			const bool hasSwim = swims && swimAnim >= 0 && app && app->animations.count(swimAnim);
			const int anim = hasSwim ? swimAnim : moveAnim;
			if (anim >= 0 && o->animationIndex != anim)
				o->setAnimation(anim, false, -1, -1.0f, hasSwim || !swims ? 1.0f : 0.6f);
		}
		o->movement.startMovement(o->position, to, now, speed);
		o->currentSpeed = speed;
		NetPacketWriter npw{ NETCLIMSG_OBJECT_MOVEMENT_STARTED };
		npw.writeUint32(o->id);
		npw.writeVector3(o->position);
		npw.writeVector3(to);
		npw.writeFloat(now);
		npw.writeFloat(speed);
		// (as Server::sendToAll: not to a guest still waiting for the game's state)
		for (size_t i = 0; i < server.clientLinks.size(); i++)
			if (i >= server.clientInfos.size() || !server.clientInfos[i].awaitingState)
				server.clientLinks[i]->send(npw);
	}
}

void ServerEnvironment::applyCurrents(Server& server)
{
	if (!server.tiles || !server.terrain)
		return;
	// the water frozen (walkable ice), or the setting off: no currents; who was carried goes on
	const bool on = settings.riverCurrents && !server.terrain->waterFrozen;
	if (on && !currentsPrepared)
		prepareCurrents(server);
	const int hp = server.gameSet->items.names.getIndex("Hit Points");
	// the units in water that does something, by id
	std::map<uint32_t, std::pair<SrvGORef, CurrentAt>> inWater;
	auto look = [&](int ti) {
		const CurrentAt c = currentAtTile(ti);
		if (c.depth == DEPTH_NONE || (c.drag <= 0.0f && c.harm <= 0.0f))
			return;
		// (on flooded land, the water where each stands: by the tile's middle, a unit swum ashore
		// up the dry side of a shore tile had been dragged and hurt on, the user's flood play
		// test of 17.9, 2026-12-02: "lose health even after they are back on shore walking")
		const int fi = !c.water && ti < (int)floodIndex.size() ? floodIndex[ti] : -1;
		for (const auto& ref : server.tiles[ti].objList)
			if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && !(o->flags & CommonGameObject::fTerminated)
				&& o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !o->blueprint->canWalkOnWater() && (hp < 0 || o->getItem(hp) > 0.0f)) {
				CurrentAt here = c;
				if (fi >= 0) {
					here.metres = floodTiles[fi].water + state.waterRise * floodTiles[fi].scale - server.terrain->getHeight(o->position.x, o->position.z);
					if (here.metres <= 0.3f)
						continue;
				}
				inWater.emplace(o->id, std::make_pair(SrvGORef(o), here));
			}
	};
	if (on) {
		for (int ti : currentTiles)
			look(ti);
		if (state.waterRise >= FLOOD_RISE)
			for (const FloodTile& ft : floodTiles)
				look(ft.tile);
	}
	stats.carriedMost = std::max(stats.carriedMost, (int)inWater.size());
	struct Hit { SrvGORef obj; float frac; };
	std::vector<Hit> hits;
	std::set<uint32_t> carried;
	const auto [pw, ph] = server.terrain->getNumPlayableTiles();
	auto blocked = [&](ServerGameObject* o, const Vector3& p) {
		const int tx = (int)std::floor(p.x / 5.0f), tz = (int)std::floor(p.z / 5.0f);
		return tx < 0 || tz < 0 || tx >= pw || tz >= ph || MovementController::isTileBlocked(o->blueprint, tx, tz);
	};
	for (auto& [id, entry] : inWater) {
		ServerGameObject* o = entry.first.get();
		if (!o)
			continue;
		const CurrentAt& c = entry.second;
		const uint8_t k = kindOf(o->blueprint);
		// the harm (flooded land deeper than applyFloods drowns in: as before, not on top)
		const uint8_t hardy = waterHardiness(o->blueprint);
		if (hardy == WATER_UNHARMED)
			continue; // (otherworldly: walks the bed, untouched)
		float harm = c.harm * (k == K_UNDEAD ? 2.0f : 1.0f);
		// (a war machine goes under where the water would carry it: not in the shallows)
		if (hardy == WATER_MACHINE)
			harm = c.depth != DEPTH_SHALLOW && c.drag > 0.0f ? MACHINE_SINK : 0.0f;
		if (!c.water && (k == K_UNDEAD ? c.metres > 0.5f : (c.metres > 1.0f && (k == K_LIVING || k == K_MACHINE))))
			harm = 0.0f;
		if (harm > 0.0f)
			hits.push_back({ o, harm });
		// carried along, swimming
		const bool member = o->parent && o->parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION;
		if (member || c.drag <= 0.0f)
			continue;
		Swimmer& s = swimmers[id];
		const bool pathing = o->movementController.isMoving() && !o->movementController.isPending() && o->movement.isMoving();
		if (pathing) {
			const Vector3 d = o->movement.getDestination();
			if (!s.pathing || (d - s.leg).sqlen2xz() > 0.01f)
				s.node = d; // (a leg of its own: its path's next point)
		}
		s.pathing = pathing;
		// (war machines and the huge can't swim: dragged on their way, the machines a little)
		const bool swims = c.depth != DEPTH_SHALLOW && hardy == WATER_ANY && k != K_MACHINE;
		const bool canSwim = hardy == WATER_ANY && k != K_MACHINE;
		const float own = o->computeSpeed() * (swims ? SWIM_SHARE : 1.0f) * (canSwim || c.depth == DEPTH_SHALLOW ? 1.0f : 0.0f);
		const float drag = c.drag * (hardy == WATER_MACHINE ? MACHINE_DRAG : 1.0f);
		Vector3 want;
		if (s.pathing && (s.node - o->position).len2xz() > 0.05f)
			want = (s.node - o->position).normal2xz() * own;
		else if (swims)
			want = c.shore * own;
		Vector3 v = want + c.dir * drag;
		Vector3 to = o->position + v * 1.5f;
		// (never into water too deep for it, a building, off the map: then its own way only)
		if (blocked(o, to)) {
			v = want;
			to = o->position + v * 1.5f;
			if (v.len2xz() < 0.05f || blocked(o, to))
				continue;
		}
		const float speed = v.len2xz();
		if (speed < 0.05f)
			continue;
		to.y = server.terrain->getHeightEx(to.x, to.z, false);
		CurrentLeg(server, o, to, speed, swims);
		s.leg = to;
		carried.insert(id);
		stats.carriedSeconds++;
	}
	// the ones out of the water (or let go): on their way again, to their path's point
	for (auto it = swimmers.begin(); it != swimmers.end();) {
		if (carried.count(it->first)) {
			++it;
			continue;
		}
		ServerGameObject* o = (ServerGameObject*)server.findObject(it->first);
		if (o && !o->deleted && o->movement.isMoving() && (o->movement.getDestination() - it->second.leg).sqlen2xz() < 0.01f) {
			if (it->second.pathing && o->movementController.isMoving())
				o->startMovement(it->second.node);
			else if (!o->movementController.isMoving())
				o->stopMovement();
		}
		it = swimmers.erase(it);
	}
	buildPathCost(server.timeManager.currentTime);
	if (trace && !inWater.empty())
		printf("ENVIRONMENT t=%.0f currents: %zu units in the water, %zu carried, %zu hurt\n", state.time, inWater.size(), carried.size(), hits.size());
	for (auto& [ref, frac] : hits)
		if (ServerGameObject* o = ref.get()) {
			const bool wasAlive = hp >= 0 && o->getItem(hp) > 0.0f;
			damage(server, o, frac, "swept away by the river");
			if (ServerGameObject* u = ref.get(); wasAlive && (!u || u->getItem(hp) <= 0.0f)) {
				stats.drowned++;
				stats.sweptAway++;
				countDeath(o, 2);
			}
		}
}

// ---- artillery breaks the ice (ServerEnvironment.h) ----

float ServerEnvironment::ShotHoleRadius(const std::string& name)
{
	auto has = [&](const char* s) {
		return std::search(name.begin(), name.end(), s, s + strlen(s), [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); }) != name.end();
	};
	// (the game set's: "Trebuchet Ball", "Greek Fire Trebuchet Ball", "Bombard Ball", "Mangonel
	// Ball", "Mangonel Boat Ball", "Ship Mangonel Ball", "Rocket"; a mod's cannons and catapults)
	if (has("trebuchet"))
		return 5.5f;
	if (has("bombard") || has("cannon"))
		return 4.0f;
	if (has("mangonel") || has("catapult"))
		return 3.5f;
	if (has("rocket"))
		return 2.5f;
	return 0.0f;
}

void ServerEnvironment::iceStruck(Server& server, ServerGameObject* missile, const Vector3& at)
{
	if (!settings.seasons || !settings.breakingIce || !server.terrain || !server.terrain->waterFrozen || !missile)
		return;
	const float radius = ShotHoleRadius(missile->blueprint->name);
	if (radius <= 0.0f)
		return;
	// (a hit high above the ice, a tower's, a cliff's: none)
	if (at.y > server.terrain->getHeightEx(at.x, at.z, true) + 4.0f)
		return;
	breakIce(server, at, radius, server.unitHistory.resolve(server, missile));
}

bool ServerEnvironment::breakIce(Server& server, const Vector3& at, float radius, uint32_t shooter)
{
	Terrain* t = server.terrain;
	if (!settings.seasons || !settings.breakingIce || !t || !t->waterFrozen || radius <= 0.0f)
		return false;
	const int tx = (int)std::floor(at.x / 5.0f) + t->edge, tz = (int)std::floor(at.z / 5.0f) + t->edge;
	const TerrainTile* tile = t->getTile(tx, tz);
	if (!tile || !tile->fullOfWater)
		return false;
	if (!holesOnTerrain)
		holesToTerrain(server);
	// on the ice, or on a hole (open or freezing over again: the last one it is in)
	int into = -1;
	float intoDist = 0.0f;
	for (size_t i = 0; i < holes.size(); i++) {
		const float dx = at.x - holes[i].x, dz = at.z - holes[i].z;
		const float d = std::sqrt(dx * dx + dz * dz);
		if (d <= std::max(holes[i].widest, holes[i].radius)) {
			into = (int)i;
			intoDist = d;
		}
	}
	if (into < 0 && !t->frozenAt(tx, tz))
		return false;
	if (!floodPrepared)
		prepareFloods(server);
	int index;
	if (into >= 0 && intoDist + radius <= holes[into].widest) {
		// the new ice of a hole closing broken again, as far as the shot reaches
		IceHole& h = holes[into];
		h.radius = std::max(h.radius, std::min(h.widest, intoDist + radius));
		if (shooter)
			h.shooter = shooter;
		index = into;
	}
	else {
		if (holes.size() >= ICE_HOLES_MOST) {
			// (the most: the smallest one goes, frozen over at once)
			size_t smallest = 0;
			for (size_t i = 1; i < holes.size(); i++)
				if (holes[i].radius < holes[smallest].radius)
					smallest = i;
			holes.erase(holes.begin() + smallest);
		}
		IceHole h;
		h.x = at.x;
		h.z = at.z;
		h.radius = h.widest = radius;
		h.shooter = shooter;
		h.born = server.timeManager.currentTime;
		holes.push_back(h);
		index = (int)holes.size() - 1;
	}
	stats.iceHolesBroken++;
	holesToTerrain(server);
	sendIceHoles(server, nullptr);
	if (trace)
		printf("ENVIRONMENT t=%.1f ice broken at (%.1f, %.1f), %.1f m, by %u: %zu holes\n", (float)server.timeManager.currentTime, at.x, at.z, radius, shooter, holes.size());
	iceHoleUnits(server, index, true);
	return true;
}

void ServerEnvironment::holesToTerrain(Server& server)
{
	holesOnTerrain = true;
	if (!server.terrain)
		return;
	std::vector<Terrain::IceHole> list;
	list.reserve(holes.size());
	for (const IceHole& h : holes)
		list.push_back({ h.x, h.z, h.radius, h.widest });
	server.terrain->setIceHoles(list);
}

void ServerEnvironment::sendIceHoles(Server& server, NetLink* only)
{
	NetLongWriter msg(NETCLIMSG_ICE_HOLES); // (256 bytes are 15 holes)
	const size_t n = std::min<size_t>(holes.size(), 65535);
	msg.writeUint16((uint16_t)n);
	for (size_t i = 0; i < n; i++) {
		msg.writeFloat(holes[i].x);
		msg.writeFloat(holes[i].z);
		msg.writeFloat(holes[i].radius);
		msg.writeFloat(holes[i].widest);
	}
	if (only)
		only->send(NetPacket(msg.data));
	else // (as Server::sendToAll: not to a guest still waiting for the game's state)
		for (size_t i = 0; i < server.clientLinks.size(); i++)
			if (i >= server.clientInfos.size() || !server.clientInfos[i].awaitingState)
				server.clientLinks[i]->send(NetPacket(msg.data));
	holesSent = true;
}

void ServerEnvironment::iceHoleUnits(Server& server, int only, bool fell)
{
	Terrain* t = server.terrain;
	if (!server.tiles || !t)
		return;
	const auto [pw, ph] = t->getNumPlayableTiles();
	const int hp = server.gameSet->items.names.getIndex("Hit Points");
	const float now = server.timeManager.currentTime;
	const bool deepKnown = gridW == pw && gridH == ph && deepGrid.size() == (size_t)pw * ph;
	// whether a hole opened a tile (Terrain::setIceHoles' rule)
	auto covers = [&](const IceHole& h, int x, int z) {
		const float dx = (x + 0.5f) * 5.0f - h.x, dz = (z + 0.5f) * 5.0f - h.z;
		return (x == (int)std::floor(h.x / 5.0f) && z == (int)std::floor(h.z / 5.0f)) || dx * dx + dz * dz <= h.radius * h.radius;
	};
	// the units in the holes' open deep water, by id, with the hole (the last one over their tile)
	std::map<uint32_t, std::pair<SrvGORef, int>> inHole;
	const int first = only >= 0 ? only : 0, last = only >= 0 ? only + 1 : (int)holes.size();
	for (int hi = first; hi < last && deepKnown && !t->iceOpen.empty(); hi++) {
		const IceHole& h = holes[hi];
		if (h.radius < Terrain::ICE_HOLE_MIN)
			continue;
		const int x0 = std::max(0, (int)std::floor((h.x - h.radius) / 5.0f)), x1 = std::min(pw - 1, (int)std::floor((h.x + h.radius) / 5.0f));
		const int z0 = std::max(0, (int)std::floor((h.z - h.radius) / 5.0f)), z1 = std::min(ph - 1, (int)std::floor((h.z + h.radius) / 5.0f));
		for (int z = z0; z <= z1; z++)
			for (int x = x0; x <= x1; x++) {
				if (!deepGrid[z * pw + x] || !covers(h, x, z) || !t->iceOpenAt(t->edge + x, t->edge + z))
					continue;
				for (const auto& ref : server.tiles[z * pw + x].objList)
					if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && !(o->flags & CommonGameObject::fTerminated)
						&& o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !o->blueprint->canWalkOnWater() && (hp < 0 || o->getItem(hp) > 0.0f))
						inHole[o->id] = std::make_pair(SrvGORef(o), hi);
			}
	}
	// the ones out of the water (or the hole frozen over round them): on the ice again
	if (!fell)
		for (auto it = iceSwimmers.begin(); it != iceSwimmers.end();) {
			if (inHole.count(*it)) {
				++it;
				continue;
			}
			ServerGameObject* o = server.findObject(*it);
			if (o && !o->deleted && !(o->flags & CommonGameObject::fTerminated)) {
				stats.iceSwamOut++;
				if (!o->movementController.isMoving())
					o->stopMovement();
			}
			it = iceSwimmers.erase(it);
		}
	struct Hit { SrvGORef obj; float frac; };
	std::vector<Hit> hits;
	for (auto& [id, entry] : inHole) {
		ServerGameObject* o = entry.first.get();
		if (!o)
			continue;
		const IceHole& h = holes[entry.second];
		const uint8_t hardy = waterHardiness(o->blueprint);
		if (hardy == WATER_UNHARMED)
			continue; // (otherworldly: walks the bed, untouched)
		const uint8_t k = kindOf(o->blueprint);
		const bool machine = hardy == WATER_MACHINE || k == K_MACHINE;
		const bool fallsNow = fell && !iceSwimmers.count(id);
		if (fell && !fallsNow)
			continue; // (swimming already: the next update's)
		float harm = fallsNow ? ICE_FALL_HARM : (machine ? ICE_MACHINE_SINK : ICE_WATER_HARM * (k == K_UNDEAD ? 2.0f : 1.0f));
		if (fallsNow)
			stats.iceFallen++;
		// the shooter's: a death in the hole is its kill (UnitHistory::terminated)
		if (h.shooter && h.shooter != o->id) {
			o->lastHitBy = h.shooter;
			o->lastHitTime = now;
		}
		hits.push_back({ o, harm });
		iceSwimmers.insert(id);
		if (!fallsNow)
			stats.iceSwimSeconds++;
		// swimming out (not a formation's member: its formation leads it; machines and the huge
		// can't swim)
		const bool member = o->parent && o->parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION;
		if (member || machine || hardy != WATER_ANY)
			continue;
		const float speed = o->computeSpeed() * SWIM_SHARE;
		if (speed < 0.05f)
			continue;
		// the nearest ice or shore it can walk on: along 8 ways, the way out of the hole first
		auto walkable = [&](const Vector3& q) {
			const int x = (int)std::floor(q.x / 5.0f), z = (int)std::floor(q.z / 5.0f);
			return x >= 0 && z >= 0 && x < pw && z < ph && !t->iceOpenAt(t->edge + x, t->edge + z) && !MovementController::isTileBlocked(o->blueprint, x, z);
		};
		Vector3 away(o->position.x - h.x, 0, o->position.z - h.z);
		away = away.len2xz() < 0.1f ? Vector3(1, 0, 0) : away.normal2xz();
		Vector3 dir = away;
		float best = 1e30f;
		for (int a = 0; a < 8; a++) {
			const float angle = (float)((a + 1) / 2) * (a % 2 ? 1.0f : -1.0f) * 0.785398163f;
			const float c = dm::cos(angle), s = dm::sin(angle);
			const Vector3 d(away.x * c - away.z * s, 0, away.x * s + away.z * c);
			for (int step = 1; step <= 16 && step * 1.5f < best; step++)
				if (walkable(o->position + d * (step * 1.5f))) {
					best = step * 1.5f;
					dir = d;
					break;
				}
		}
		// (1 m onto it; a leg of 1.5 s, as the currents')
		const float travel = std::min(speed * 1.5f, best < 1e29f ? best + 1.0f : speed * 1.5f);
		Vector3 to = o->position + dir * travel;
		to.y = t->getHeightEx(to.x, to.z, false);
		CurrentLeg(server, o, to, travel / 1.5f, true);
	}
	if (trace && !inHole.empty())
		printf("ENVIRONMENT t=%.1f ice holes: %zu holes, %zu units in them%s\n", now, holes.size(), inHole.size(), fell ? " (fell in)" : "");
	for (auto& [ref, frac] : hits)
		if (ServerGameObject* o = ref.get()) {
			const bool wasAlive = hp >= 0 && o->getItem(hp) > 0.0f;
			damage(server, o, frac, "drowned under the ice");
			if (ServerGameObject* u = ref.get(); wasAlive && (!u || u->getItem(hp) <= 0.0f)) {
				stats.drowned++;
				stats.iceDrowned++;
				countDeath(o, 2);
				iceSwimmers.erase(o->id);
			}
		}
}

// ---- ebb and tide (Tide.h) ----

void ServerEnvironment::prepareTides(Server& server)
{
	tidesPrepared = true;
	Terrain* t = server.terrain;
	tidalTiles.clear();
	const Terrain::AsRead asRead(t);
	// (the terrain's open sea kept for the next map of it: a new range in the F9 panel without the
	// flow solve under it, which stalled the server's frame for a second; by the terrain's instance,
	// per thread: a server's own)
	thread_local std::vector<uint8_t> seaCache;
	thread_local uint32_t seaOf = 0;
	if (!t || seaOf != t->instanceId)
		seaCache.clear();
	seaOf = t ? t->instanceId : 0;
	tides = BuildTideMap(t, settings, nullptr, &seaCache);
	if (!tides.any()) {
		t->tide.reset();
		return;
	}
	t->tide = std::make_shared<TideMap>(tides);
	TideShapes(tides, settings, server.timeManager.currentTime, t->tideShape);
	// (the path finding's cached tiles looked at again: from now on with the tide)
	t->revision++;
	const auto [pw, ph] = t->getNumPlayableTiles();
	// (the grid the path cost is laid on, also without the floods and the currents)
	if (gridW <= 0 || gridH <= 0) {
		gridW = pw;
		gridH = ph;
	}
	for (int z = 0; z < ph; z++)
		for (int x = 0; x < pw; x++) {
			const int fx = t->edge + x, fz = t->edge + z;
			const Terrain::Tile* tile = t->getTile(fx, fz);
			if (!tides.tidal(fx, fz) || !tile->fullOfWater || tile->slopedWater)
				continue;
			const float bed = std::min({ t->getVertex(fx, fz), t->getVertex(fx + 1, fz), t->getVertex(fx, fz + 1), t->getVertex(fx + 1, fz + 1) });
			tidalTiles.push_back({ z * pw + x, tile->waterLevel, bed, 255 });
		}
	printf("ENVIRONMENT tides: %zu tidal tiles\n", tidalTiles.size());
}

float ServerEnvironment::tidalDepthAt(const Vector3& p, float ahead) const
{
	const Terrain* t = Server::instance ? Server::instance->terrain : nullptr;
	if (!tidesOn() || !t || !tides.any() || p.x < 0.0f || p.z < 0.0f)
		return -1000.0f;
	const int fx = t->edge + (int)(p.x / 5.0f), fz = t->edge + (int)(p.z / 5.0f);
	const Terrain::Tile* tile = t->getTile(fx, fz);
	if (!tile || !tile->fullOfWater || tile->slopedWater || !tides.tidal(fx, fz))
		return -1000.0f;
	float shapes[TIDE_REGIONS];
	TideShapes(tides, settings, Server::instance->timeManager.currentTime + ahead, shapes);
	return tile->waterLevel + tides.offset(fx, fz, shapes) - t->getHeight(p.x, p.z);
}

bool ServerEnvironment::tideRising(const Vector3& p) const
{
	const Terrain* t = Server::instance ? Server::instance->terrain : nullptr;
	if (!tidesOn() || !t || !tides.any())
		return false;
	const int fx = t->edge + (int)(std::max(p.x, 0.0f) / 5.0f), fz = t->edge + (int)(std::max(p.z, 0.0f) / 5.0f);
	int r = 0;
	if (fx < tides.width && fz < tides.height && tides.region[(size_t)fz * tides.width + fx] < TIDE_REGIONS)
		r = tides.region[(size_t)fz * tides.width + fx];
	return TideShapeRate(settings, Server::instance->timeManager.currentTime, tides.lag[r]) > 0.0f;
}

void ServerEnvironment::sendTide(Server& server, NetLink* only)
{
	if (!tidesOn() && !tideSent)
		return;
	NetPacketWriter msg(NETCLIMSG_TIDE);
	msg.writeUint8(tidesOn() ? 1 : 0);
	// the clock the tide runs by (also without day and night) and the moon
	msg.writeUint16((uint16_t)settings.dayLengthMin);
	msg.writeUint8((uint8_t)settings.startHour);
	msg.writeFloat(settings.dayShift);
	msg.writeUint8((uint8_t)settings.startSeason);
	msg.writeUint8((uint8_t)settings.moonPhase);
	msg.writeFloat(settings.moonStart);
	msg.writeFloat(settings.tideRange);
	msg.writeFloat(settings.tideLag);
	for (int r = 0; r < TIDE_REGIONS; r++) {
		msg.writeFloat(settings.tideRegionRange[r]);
		msg.writeFloat(settings.tideRegionLag[r]);
	}
	// (what the clients were told last: the test's)
	tideStats.sent++;
	tideStats.sentOn = tidesOn() ? 1 : 0;
	tideStats.sentRange = settings.tideRange;
	if (only)
		only->send(msg);
	else
		for (NetLink* link : server.clientLinks)
			link->send(msg);
}

void ServerEnvironment::sendTideOff(Server& server)
{
	// (the settings with the switch off: sendTide sends them whatever it was before)
	tideSent = true;
	sendTide(server);
	tideSent = false;
}

void ServerEnvironment::sendStart(Server& server)
{
	// a save game: its own day, weather, wind and tide
	if (started)
		sendPending(server);
	if (!enabled())
		send(server); // (the game's sky)
	if (started || !enabled())
		return;
	const EnvironmentSettings settingsBefore = settings;
	const EnvironmentState stateBefore = state;
	const float now = server.timeManager.currentTime;
	// (as startClock will set it at the first step)
	if (!clockStarted && now > 0.0f) {
		auto frac = [](float x) { return x - std::floor(x); };
		settings.dayShift = frac(settings.dayShift - now / settings.dayLengthS() + 1e-5f);
		settings.yearShift = frac(settings.yearShift - now / (4.0f * settings.seasonLengthS()) + 1e-5f);
	}
	state.time = now;
	state.dayFraction = EnvDayFraction(settings, now);
	state.yearFraction = EnvYearFraction(settings, now);
	if (settings.seasons) {
		static const float means[4] = { 12.0f, 24.0f, 11.0f, -3.0f };
		state.season = settings.startSeason;
		state.temperatureC = means[std::clamp(state.season, 0, 3)];
	}
	send(server);
	settings = settingsBefore;
	state = stateBefore;
}

void ServerEnvironment::sendPending(Server& server)
{
	if (tidesOn() && !tideSent) {
		sendTide(server);
		tideSent = true;
	}
	if (windOn() && !windSent)
		sendWind(server);
	// (the day, the sun and the weather too: a game paused from its start had shown the save's
	// light at noon whatever its hour)
	if (enabled() && !environmentSent) {
		send(server);
		environmentSent = true;
	}
}

void ServerEnvironment::tideToTerrain(Server& server, float now, bool logChanges)
{
	Terrain* t = server.terrain;
	tideAt = now;
	TideShapes(tides, settings, now, t->tideShape);
	const int pw = t->getNumPlayableTiles().first;
	const int stride = t->width + 1;
	// the tiles whose water crossed a depth that counts: looked at again by the path finding
	for (TidalTile& tt : tidalTiles) {
		const int x = tt.tile % pw, z = tt.tile / pw;
		const float depth = tt.level + t->tideOffset(t->edge + x, t->edge + z) - tt.bed;
		const uint8_t cls = depth < TIDE_BOAT_DRAFT ? 1 : depth > TIDE_WADE_DEPTH ? 2 : 0;
		if (cls != tt.cls) {
			if (tt.cls != 255 && logChanges) {
				t->changedVertices.push_back((t->edge + z + 1) * stride + t->edge + x + 1);
				tideStats.tilesChanged++;
			}
			tt.cls = cls;
		}
	}
}

void ServerEnvironment::iceToTerrain(Server& server)
{
	// (frozen or thawed: the path finding's cached blocked tiles are looked at again)
	// (the sea only out from its coasts, as far as the winter is hard)
	if (const bool frozen = state.ice >= ICE_WALKABLE; frozen != server.terrain->waterFrozen
		|| (frozen && SeaIceReach(state.severity, state.ice) != server.terrain->seaIceReach)) {
		if (frozen)
			PrepareSeaIce(server.terrain);
		server.terrain->waterFrozen = frozen;
		server.terrain->seaIceReach = frozen ? SeaIceReach(state.severity, state.ice) : 0.0f;
		server.terrain->revision++;
	}
}

void ServerEnvironment::restoreOnTerrain(Server& server)
{
	const Restore was = restore;
	restore = Restore();
	// (the fog in the sight ranges from the first step on, not only from the next update)
	if (state.fogKinds)
		FogToSight(server.nightSight, state, server.terrain);
	if (!was.there || !server.terrain || !server.tiles)
		return;
	if (was.floods && !floodPrepared)
		prepareFloods(server);
	if (settings.seasons && was.floods)
		iceToTerrain(server);
	if (!holesOnTerrain)
		holesToTerrain(server);
	if (was.currents && !currentsPrepared)
		prepareCurrents(server);
	if (tidesOn() && was.tideAt >= 0.0f) {
		prepareTides(server);
		if (tides.any())
			tideToTerrain(server, was.tideAt, false);
	}
	if (pathCostAt >= 0.0f)
		buildPathCost(pathCostAt);
}

void ServerEnvironment::updateTides(Server& server)
{
	Terrain* t = server.terrain;
	if (!tidesOn()) {
		// (switched off: the sea at the map's level again)
		if (t && t->tide) {
			t->tide.reset();
			t->revision++;
			tidesPrepared = false;
		}
		if (tideSent)
			sendTideOff(server);
		return;
	}
	const float now = server.timeManager.currentTime;
	if (tidesPrepared && !tideSent) { // (a loaded game: its clients at once)
		sendTide(server);
		tideSent = true;
	}
	if (tidesPrepared && nextTideUpdate >= 0.0f && now < nextTideUpdate)
		return;
	nextTideUpdate = now + 1.0f;
	if (!tidesPrepared)
		prepareTides(server);
	if (!tideSent) {
		sendTide(server);
		tideSent = true;
	}
	if (!tides.any() || !server.tiles)
		return;
	const auto [pw, ph] = t->getNumPlayableTiles();
	tideToTerrain(server, now, true);
	for (int r = 0; r < tides.regions; r++)
		tideStats.lowest = std::min(tideStats.lowest, tides.range[r] * t->tideShape[r]);
	// the path finding's cost of the flats (buildPathCost: again only when it changed)
	buildPathCost(now);
	// who is on the tidal water: the boats aground, the land units cut off
	const int hp = server.gameSet->items.names.getIndex("Hit Points");
	struct Hit { SrvGORef obj; float frac; };
	std::vector<Hit> hits;
	std::set<uint32_t> swimming, stuck;
	int wading = 0;
	for (const TidalTile& tt : tidalTiles) {
		if (server.tiles[tt.tile].objList.empty())
			continue;
		const int x = tt.tile % pw, z = tt.tile / pw;
		const float level = tt.level + t->tideOffset(t->edge + x, t->edge + z);
		for (const auto& ref : server.tiles[tt.tile].objList) {
			ServerGameObject* o = ref.getFrom<Server>();
			if (!o || o->deleted || (o->flags & CommonGameObject::fTerminated) || o->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER
				|| (hp >= 0 && o->getItem(hp) <= 0.0f))
				continue;
			const float depth = level - t->getHeight(o->position.x, o->position.z);
			if (o->blueprint->canWalkOnWater()) {
				// aground: stopped, held until the water is back (10 cm over the draft)
				const bool was = aground.count(o->id) != 0;
				if (depth < TIDE_BOAT_DRAFT || (was && depth < TIDE_BOAT_DRAFT + 0.1f)) {
					stuck.insert(o->id);
					if (o->movementController.isMoving())
						o->stopMovement();
				}
				continue;
			}
			if (t->frozenAt(t->edge + x, t->edge + z))
				continue; // (on the ice)
			const uint8_t hardy = waterHardiness(o->blueprint);
			const uint8_t k = kindOf(o->blueprint);
			const float limit = k == K_UNDEAD ? TIDE_UNDEAD_DEPTH : TIDE_DROWN_DEPTH;
			if (depth <= limit) {
				if (depth > 0.05f)
					wading++;
				continue;
			}
			if (hardy == WATER_UNHARMED)
				continue;
			const bool machine = hardy == WATER_MACHINE || k == K_MACHINE;
			hits.push_back({ o, machine ? MACHINE_SINK * 0.5f : k == K_UNDEAD ? 0.1f : 0.05f });
			swimming.insert(o->id);
			tideStats.swimSeconds++;
			// swimming out to the nearest land it can stand on (not a formation's member: its
			// formation leads it; machines and the huge can't swim)
			const bool member = o->parent && o->parent->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION;
			if (member || machine || hardy != WATER_ANY)
				continue;
			const float speed = o->computeSpeed() * SWIM_SHARE;
			if (speed < 0.05f)
				continue;
			auto standable = [&](const Vector3& q) {
				const int qx = (int)std::floor(q.x / 5.0f), qz = (int)std::floor(q.z / 5.0f);
				if (qx < 0 || qz < 0 || qx >= pw || qz >= ph || MovementController::isTileBlocked(o->blueprint, qx, qz))
					return false;
				const int fx = t->edge + qx, fz = t->edge + qz;
				const Terrain::Tile* tile = t->getTile(fx, fz);
				return !tile->fullOfWater || !tides.tidal(fx, fz)
					|| tile->waterLevel + t->tideOffset(fx, fz) - t->getHeight(q.x, q.z) <= 0.5f * limit;
			};
			Vector3 dir(1, 0, 0);
			float best = 1e30f;
			for (int a = 0; a < 8; a++) {
				const float angle = a * 0.785398163f;
				const Vector3 d(dm::cos(angle), 0, dm::sin(angle));
				for (int step = 1; step <= 40 && step * 1.5f < best; step++)
					if (standable(o->position + d * (step * 1.5f))) {
						best = step * 1.5f;
						dir = d;
						break;
					}
			}
			if (best > 1e29f)
				continue; // (nowhere to go within 60 m: it treads water)
			const float travel = std::min(speed * 1.5f, best + 1.0f);
			Vector3 to = o->position + dir * travel;
			to.y = t->getHeightEx(to.x, to.z, false);
			CurrentLeg(server, o, to, travel / 1.5f, true);
		}
	}
	tideStats.wadeSeconds += wading;
	// out of the water: on their way (an idle one stops)
	for (uint32_t id : tideSwimmers)
		if (!swimming.count(id)) {
			tideStats.swamOut++;
			if (ServerGameObject* o = server.findObject(id); o && !o->deleted && !(o->flags & CommonGameObject::fTerminated) && !o->movementController.isMoving())
				o->stopMovement();
		}
	tideSwimmers = std::move(swimming);
	aground = std::move(stuck);
	tideStats.agroundSeconds += (int)aground.size();
	tideStats.agroundMost = std::max(tideStats.agroundMost, (int)aground.size());
	if (trace && (int)now % 30 == 0)
		printf("ENVIRONMENT t=%.0f tide: %.2f m (region 0), %zu swimming, %zu boats aground, %d wading\n", now,
			tides.range[0] * t->tideShape[0], tideSwimmers.size(), aground.size(), wading);
	for (auto& [ref, frac] : hits)
		if (ServerGameObject* o = ref.get()) {
			const bool wasAlive = hp >= 0 && o->getItem(hp) > 0.0f;
			damage(server, o, frac, "drowned in the tide");
			if (ServerGameObject* u = ref.get(); wasAlive && (!u || u->getItem(hp) <= 0.0f)) {
				stats.drowned++;
				tideStats.drowned++;
				countDeath(o, 2);
				tideSwimmers.erase(o->id);
			}
		}
}

void ServerEnvironment::updateIceHoles(Server& server)
{
	// (a game loaded: the terrain and the clients get its holes)
	if (!holesOnTerrain)
		holesToTerrain(server);
	if (!holesSent)
		sendIceHoles(server, nullptr);
	if (holes.empty() && iceSwimmers.empty())
		return;
	bool changed = false;
	if (!server.terrain->waterFrozen) {
		// the ice gone: its holes too (who swam in them swims on in the open water)
		changed = !holes.empty();
		holes.clear();
	}
	else {
		const float t = forceIceTemperature > -999.0f ? forceIceTemperature : iceTemperature();
		if (t < 0.0f && !holes.empty()) {
			const float rate = std::clamp(-t * ICE_CLOSE_RATE, ICE_CLOSE_MIN, ICE_CLOSE_MAX);
			for (IceHole& h : holes) {
				if (h.radius > 0.0f) {
					h.radius -= rate;
					if (h.radius < Terrain::ICE_HOLE_MIN)
						h.radius = 0.0f;
				}
				else
					h.widest -= 2.0f * rate; // (the thin new ice fading out)
			}
			holes.erase(std::remove_if(holes.begin(), holes.end(), [](const IceHole& h) { return h.radius <= 0.0f && h.widest <= 0.0f; }), holes.end());
			changed = true;
		}
	}
	if (changed) {
		holesToTerrain(server);
		sendIceHoles(server, nullptr);
	}
	iceHoleUnits(server, -1, false);
}

float ServerEnvironment::roofSnow(uint32_t id) const
{
	auto it = roofs.find(id);
	return state.snowCover * (1.0f - (it != roofs.end() ? it->second.melt : 0.0f));
}

float ServerEnvironment::fireShare(uint32_t id) const
{
	auto it = roofs.find(id);
	return it != roofs.end() ? it->second.share : 1.0f;
}

// the weather on burning buildings (see ServerEnvironment.h): rain puts their fires out, snow
// on their roofs slows them; once a second, in the order of the ids, no random numbers
void ServerEnvironment::updateBuildingFires(Server& server)
{
	const GameSet& gs = *server.gameSet;
	static uint64_t of = 0; // (the serial: another game set can be made at the same address)
	static int strengthItem = -1, effectsItem = -1, proofItem = -1, burningAlias = -1, stopSeq = -1, fireFx = -1;
	static float maxStrength = 27.0f;
	if (of != gs.serial) {
		of = gs.serial;
		strengthItem = gs.items.names.getIndex("Fire Strength (SI)");
		effectsItem = gs.items.names.getIndex("Fire Effects Attached");
		proofItem = gs.items.names.getIndex("Snow Fire Proofing");
		burningAlias = gs.aliases.names.getIndex("Burning Buildings");
		stopSeq = gs.actionSequences.names.getIndex("Stop Building Burning");
		fireFx = gs.specialEffectTags.names.getIndex("Building Fire");
		auto mv = gs.definedValues.find("Max Fire Strength (SI)");
		maxStrength = mv != gs.definedValues.end() && mv->second > 0.0f ? mv->second : 27.0f;
	}
	if (strengthItem < 0 || burningAlias < 0)
		return;
	const float snow = state.snowCover;
	const float douse = RAIN_DOUSE * state.rain * std::sqrt(std::max(state.rain, 0.0f));

	// the burning buildings
	std::vector<ServerGameObject*> burning;
	if (auto al = server.aliases.find(burningAlias); al != server.aliases.end())
		for (const auto& ref : al->second)
			if (ServerGameObject* b = ref.getFrom<Server>(); b && !b->deleted && !(b->flags & CommonGameObject::fTerminated))
				burning.push_back(b);
	std::sort(burning.begin(), burning.end(), [](ServerGameObject* a, ServerGameObject* b) { return a->id < b->id; });
	std::set<uint32_t> lit;
	for (ServerGameObject* b : burning) {
		float s = b->getItem(strengthItem);
		if (s <= 0.0f)
			continue;
		auto it = roofs.find(b->id);
		const float roof = snow * (1.0f - (it != roofs.end() ? it->second.melt : 0.0f));
		const bool weather = douse > 0.0f || roof > 0.0f;
		if (!weather && (it == roofs.end() || it->second.peak <= 0.0f))
			continue; // (burning as the game set has it)
		Roof& r = it != roofs.end() ? it->second : roofs[b->id];
		lit.insert(b->id);
		r.peak = std::max(r.peak, s);
		const float was = s;
		s -= douse;
		s = std::min(s, maxStrength * (1.0f - SNOW_CAP * roof));
		if (snow > 0.0f)
			r.melt = std::min(1.0f, r.melt + ROOF_MELT + ROOF_MELT_HOT * std::min(was, maxStrength) / maxStrength);
		if (!weather) // (the weather gone: the fire back as it was, its flames growing again)
			r.peak = std::max(s, r.peak - 0.5f);
		if (s <= 0.5f) {
			// put out: as by the peasants (Extinguish.cpp), the effects, the sound, the extinguishers
			if (trace)
				printf("ENVIRONMENT t=%.0f the rain puts out the fire of %u\n", state.time, b->id);
			if (stopSeq >= 0) {
				SrvScriptContext ctx(&server, b);
				auto _ = ctx.change(ctx.sequenceExecutor, b);
				gs.actionSequences[stopSeq].run(&ctx);
			}
			else
				b->setItem(strengthItem, 0.0f);
			stats.rainedOut++;
			r.peak = 0.0f;
			r.share = 1.0f;
			lit.erase(b->id);
			continue;
		}
		if (s != was)
			b->setItem(strengthItem, s);
		r.share = r.peak > 0.0f ? std::clamp(s / r.peak, 0.0f, 1.0f) : 1.0f;
		// one "Building Fire" fewer as it dies down (the game set adds one above 10 and 20)
		if (effectsItem >= 0 && fireFx >= 0) {
			const float attached = b->getItem(effectsItem);
			if (attached > 1.0f && s < 10.0f * (attached - 1.0f) - 1.0f) {
				b->detachLoopingSpecialEffect(fireFx);
				b->setItem(effectsItem, attached - 1.0f);
				stats.firesShrunk++;
			}
		}
	}
	// the roofs not burning: the snow falling covers them again; the ones gone, or bare and out
	for (auto it = roofs.begin(); it != roofs.end();) {
		Roof& r = it->second;
		if (!lit.count(it->first)) {
			r.peak = 0.0f;
			r.share = 1.0f;
			r.melt = snow > 0.0f ? std::max(0.0f, r.melt - ROOF_COVER * state.snowfall) : 0.0f;
		}
		else if (snow <= 0.0f)
			r.melt = 0.0f;
		ServerGameObject* o = (ServerGameObject*)server.findObject(it->first);
		if (!o || o->deleted || (r.peak <= 0.0f && r.melt <= 0.0f) || (r.share >= 1.0f && r.melt <= 0.0f && douse <= 0.0f && snow <= 0.0f))
			it = roofs.erase(it);
		else
			++it;
	}
	// the snow's Fire Proofing on every building (only while there is snow, and once more after)
	if (proofItem >= 0 && (snow > 0.0f || snowProofed)) {
		auto walk = [&](ServerGameObject* obj, auto& self) -> void {
			for (const auto& [type, children] : obj->children)
				for (CommonGameObject* c : children) {
					ServerGameObject* so = (ServerGameObject*)c;
					if (so->deleted || (so->flags & CommonGameObject::fTerminated))
						continue;
					if (so->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
						const float v = std::round(SNOW_PROOFING * roofSnow(so->id));
						if (so->getItem(proofItem) != v)
							so->setItem(proofItem, v);
					}
					self(so, self);
				}
		};
		walk(server.getLevel(), walk);
		snowProofed = snow > 0.0f;
	}
}

std::string ServerEnvironment::FireSharesPacket(const std::vector<std::pair<uint32_t, uint8_t>>& shares)
{
	NetLongWriter msg(NETCLIMSG_FIRE_SHARES); // (256 bytes are 50 fires)
	const size_t n = std::min<size_t>(shares.size(), 255);
	msg.writeUint8((uint8_t)n);
	for (size_t i = 0; i < n; i++) {
		msg.writeUint32(shares[i].first);
		msg.writeUint8(shares[i].second);
	}
	return std::move(msg.data);
}

// the burning buildings' fires as the weather left them (NETCLIMSG_FIRE_SHARES): every one not
// whole, when they changed (all of them to a client joining)
void ServerEnvironment::sendFireShares(Server& server, NetLink* only)
{
	std::vector<std::pair<uint32_t, uint8_t>> now;
	for (const auto& [id, r] : roofs)
		if (r.peak > 0.0f && r.share < 0.995f && now.size() < 255)
			now.push_back({ id, (uint8_t)std::lround(std::clamp(r.share, 0.0f, 1.0f) * 255.0f) });
	if (!only && now == sharesSent)
		return;
	const NetPacket msg(FireSharesPacket(now));
	if (only)
		only->send(msg);
	else {
		sharesSent = now;
		for (NetLink* link : server.clientLinks)
			link->send(msg);
	}
}

float ServerEnvironment::winterAhead(float now, int* severity) const
{
	if (!settings.seasons)
		return 0.0f;
	*severity = settings.severity[3] == 3 ? (resolvedYear >= 0 ? resolvedSeverity[3] : 1) : settings.severity[3];
	if (settings.unevenSeasons()) {
		// (the climate's winter: its own length; none in the tropics)
		const float length = settings.seasonShare[3] * 4.0f * settings.seasonLengthS();
		if (length <= 0.0f)
			return 0.0f;
		float into = 0.0f;
		const int season = settings.seasonAt(EnvYearFraction(settings, now), &into);
		if (season == 3)
			return (1.0f - into) * length;
		if (season == 2 && into >= 0.5f)
			return length;
		return 0.0f;
	}
	const float length = settings.seasonLengthS();
	const float elapsed = settings.seasonsElapsed(now);
	const float into = elapsed - std::floor(elapsed); // the share of the season gone
	const int season = ((int)std::floor(elapsed) + settings.startSeason) % 4;
	if (season == 3)
		return (1.0f - into) * length;
	if (season == 2 && into >= 0.5f)
		return length;
	return 0.0f;
}

float ServerEnvironment::coldFeel() const
{
	return state.temperatureC - (state.weather == WEATHER_BLIZZARD ? 6.0f : state.snowfall * 3.0f) - state.wetness * 2.0f - windChill();
}

float ServerEnvironment::heatFeel() const
{
	// (a wind cools a little in the heat too, less than it chills in the cold)
	return state.temperatureC + (state.weather == WEATHER_DROUGHT ? 3.0f : 0.0f) - 0.4f * windChill();
}

float ServerEnvironment::windFireFactor() const
{
	if (!windOn() || !settings.windEffects)
		return 0.0f;
	return std::clamp(wind.speed / 8.0f, 0.0f, 2.5f);
}

float ServerEnvironment::windChill() const
{
	// about the wind chill's drop at a few degrees above freezing: 1.5 degrees in a gentle breeze
	// (5 m/s), 3 in a strong one (11), 4.7 in a gale (17)
	if (!windOn() || !settings.windEffects || wind.speed <= 1.5f)
		return 0.0f;
	return 0.6f * dm::pow(wind.speed - 1.5f, 0.75f);
}

float ServerEnvironment::windBoatFactor(const Vector3& heading) const
{
	if (!windOn() || !settings.windEffects)
		return 1.0f;
	return WindBoatFactor(heading, wind);
}

// the weather the wind blows by: the seasons' (or the debug panel's held one), else the game's sky
static int WindWeather(const EnvironmentSettings& s, const EnvironmentState& st, int forced)
{
	if (s.seasons || forced >= 0)
		return st.weather;
	if (s.skyWeather > 0)
		return s.skyWeather - 1;
	return s.skyCover >= 70 ? WEATHER_CLOUDY : WEATHER_CLEAR;
}

void ServerEnvironment::updateWind(Server& server)
{
	if (!windOn())
		return;
	const float now = server.timeManager.currentTime;
	if (nextWindUpdate >= 0.0f && now < nextWindUpdate)
		return;
	const bool first = nextWindUpdate < 0.0f;
	nextWindUpdate = now + 1.0f;
	// (with a climate or a script's wind: theirs; classic as before)
	const WindClimate wc = windClimate(now);
	const WindState target = WindTarget(settings, WindWeather(settings, state, forceWeather), now, wc.climate || wc.scriptFrom >= 0.0f || wc.scriptSpeed >= 0.0f ? &wc : nullptr);
	wind.dirX = target.dirX;
	wind.dirZ = target.dirZ;
	if (first) {
		wind.speed = target.speed;
		wind.gustiness = target.gustiness;
	}
	else {
		// the speed follows a change of weather over about 40 s (a storm's front: faster, 15 s)
		const float tau = target.speed > wind.speed + 4.0f ? 15.0f : 40.0f;
		wind.speed += (target.speed - wind.speed) * (1.0f - dm::exp(-1.0f / tau));
		wind.gustiness += (target.gustiness - wind.gustiness) * (1.0f - dm::exp(-1.0f / 30.0f));
	}
	if (trace && (int)now % 60 == 0)
		printf("ENVIRONMENT t=%.0f wind from %s at %.1f m/s (%s), gusts %.2f\n", now, WindCompass(wind.dirX, wind.dirZ), wind.speed,
			WindSpeedName(wind.speed), wind.gustiness);
	sendWind(server);
}

void ServerEnvironment::sendWind(Server& server, NetLink* only)
{
	// (off: nothing, unless the clients had it: then once, flag 4, the debug panel's switch)
	if (!windOn() && !windSent)
		return;
	windSent = windOn();
	NetPacketWriter msg(NETCLIMSG_WIND);
	msg.writeUint8((uint8_t)((settings.windVeers ? 1 : 0) | (settings.windEffects ? 2 : 0) | (windOn() ? 0 : 4)));
	msg.writeUint8((uint8_t)settings.windFrom);
	msg.writeUint8((uint8_t)settings.windStrength);
	msg.writeUint32((uint32_t)settings.windSeed);
	wind.write(msg);
	if (only)
		only->send(msg);
	else
		for (NetLink* link : server.clientLinks)
			link->send(msg);
}

float ServerEnvironment::waterTarget() const
{
	float target = WEATHER_WATER[state.weather] * (state.severity == 0 ? 0.5f : state.severity == 2 ? 1.6f : 1.0f);
	if (climate.active()) {
		// the climate's: the rain's rise times its factor and the forest's damping; the annual
		// flood from upstream (whatever the local weather); the spring's snowmelt by the winter's snow
		target *= climate.rainFlood * (target > 0.0f ? climate.floodDamp : 1.0f);
		if (state.ice > 0.5f)
			target = std::min(target, 0.0f);
		// (a river fed from upstream: the local drought doesn't lower it, its storms still raise it)
		if (climate.annualRiseM > 0.0f)
			target = std::max(target, 0.0f);
		target += ClimateAnnualRise(climate, state.yearFraction);
		if (climate.snowmeltM > 0.0f && state.season == 0 && winterSnow > 0.0f) {
			float into = 0.0f;
			settings.seasonAt(state.yearFraction, &into);
			target += climate.snowmeltM * climate.floodDamp * winterSnow * dm::sin(3.14159265f * std::clamp(into, 0.0f, 1.0f));
		}
	}
	else if (state.ice > 0.5f)
		target = std::min(target, 0.0f);
	target = std::min(target, FLOOD_MAX_RISE);
	if (forceWaterRise > -999.0f)
		target = forceWaterRise;
	return target;
}

bool ServerEnvironment::onDeepWater(const Vector3& p) const
{
	const int tx = (int)(p.x / 5.0f), tz = (int)(p.z / 5.0f);
	return p.x >= 0 && p.z >= 0 && tx < gridW && tz < gridH && (size_t)tz * gridW + tx < deepGrid.size() && deepGrid[tz * gridW + tx];
}

float ServerEnvironment::floodDepthAt(const Vector3& p, float rise) const
{
	const int tx = (int)(p.x / 5.0f), tz = (int)(p.z / 5.0f);
	if (p.x < 0 || p.z < 0 || tx >= gridW || tz >= gridH)
		return 0.0f;
	// (none before the flood's tiles are found: the AI's weather look had read the empty index, a
	// crash in heavy rain at the start of a game, 2026-12-05)
	if ((size_t)tz * gridW + tx >= floodIndex.size())
		return 0.0f;
	const int i = floodIndex[tz * gridW + tx];
	return i < 0 || i >= (int)floodTiles.size() ? 0.0f : std::max(0.0f, floodTiles[i].water + rise * floodTiles[i].scale - floodTiles[i].ground);
}

std::vector<Vector3> ServerEnvironment::firePositions() const
{
	std::vector<Vector3> list;
	for (const Wildfire& f : fires)
		list.push_back(f.pos);
	return list;
}

void ServerEnvironment::countDeath(ServerGameObject* unit, int cause)
{
	if (ServerGameObject* player = unit ? unit->getPlayer() : nullptr)
		stats.deathsBy[player->id][cause]++;
}

void ServerEnvironment::damage(Server& server, ServerGameObject* obj, float fraction, const char* cause)
{
	// (the unit history: a death soon after, without a killer, has this cause)
	if (cause)
		server.unitHistory.noteCause(obj->id, cause, (float)server.timeManager.currentTime);
	const GameSet& gs = *server.gameSet;
	const bool building = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING;
	const int item = gs.items.names.getIndex(building ? "Structural Integrity" : "Hit Points");
	const int cap = gs.items.names.getIndex(building ? "Structural Integrity Capacity" : "Hit Point Capacity");
	if (item < 0)
		return;
	float capacity = cap >= 0 ? obj->getItem(cap) : 0.0f;
	if (capacity <= 0.0f)
		capacity = std::max(obj->getItem(item), 1.0f);
	obj->setItem(item, obj->getItem(item) - capacity * fraction);
	// as the scripts' own damage (Death.cpp: "Being Killed" on "Non Specific Attack")
	const int evt = gs.events.names.getIndex("Non Specific Attack");
	if (evt >= 0)
		obj->sendEvent(evt);
}

const float* ServerEnvironment::weightsFor(int season) const
{
	season = std::clamp(season, 0, 3);
	return climate.active() ? climate.weights[season] : WEATHER_WEIGHTS[season];
}

void ServerEnvironment::resolveClimate(Server& server)
{
	climateKnown = true;
	climate = ClimateProfile();
	settings.climateClass = 0;
	for (float& s : settings.seasonShare)
		s = 0.25f;
	settings.seasonAnchor = 0.0f;
	// (only with the seasons: the climate is the seasons' weather; a game with day and night
	// alone keeps the classic clock and temperature)
	if (!settings.seasons || settings.climate == CLIMATE_CLASSIC || settings.climate < 0 || !server.terrain)
		return;
	climate = MapClimate(server, settings.latitude, settings.climate, settings.warmCurrent);
	settings.climateClass = climate.cls;
	for (int s = 0; s < 4; s++)
		settings.seasonShare[s] = climate.share[s];
	settings.seasonAnchor = climate.anchor;
	printf("ENVIRONMENT climate: %s\n", climate.describe().c_str());
}

ClimateProfile ServerEnvironment::MapClimate(Server& server, float latitude, int climateSetting, bool warmCurrent)
{
	// (the cells they mark and their count: the idmap's order doesn't matter)
	std::vector<std::pair<float, float>> trees;
	for (const auto& [id, cobj] : server.idmap)
		if (const ServerGameObject* obj = (const ServerGameObject*)cobj; obj && !obj->deleted && obj->blueprint && obj->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER && ContainsCI(obj->blueprint->name, "tree"))
			trees.emplace_back(obj->position.x, obj->position.z);
	const ClimateInputs in = MeasureClimate(server.terrain, trees, latitude, warmCurrent);
	return DeriveClimate(in, climateSetting >= 1 && ClimateIsClass(climateSetting) ? climateSetting : CLIMATE_AUTO);
}

void ServerEnvironment::setClimate(Server& server, const ClimateProfile& p)
{
	climate = p;
	climateKnown = true;
	settings.climateClass = p.cls;
	for (int s = 0; s < 4; s++)
		settings.seasonShare[s] = p.share[s];
	settings.seasonAnchor = p.anchor;
	nextUpdate = server.timeManager.currentTime;
	send(server);
}

float ServerEnvironment::harvestFactor(const Vector3& pos) const
{
	if (fertileUntil.empty() || gridW <= 0)
		return 1.0f;
	const int tx = (int)(pos.x / 5.0f), tz = (int)(pos.z / 5.0f);
	if (tx < 0 || tz < 0 || tx >= gridW || tz >= gridH)
		return 1.0f;
	return fertileUntil[(size_t)tz * gridW + tx] > state.time ? FERTILE_HARVEST : 1.0f;
}

float ServerEnvironment::seasonWeight(int season, int weather) const
{
	const float* w = weightsFor(season);
	if (weather < 0 || weather >= WEATHER_COUNT)
		return 0.0f;
	if (!climate.active())
		return w[weather];
	float sum = 0.0f;
	for (int k = 0; k < WEATHER_COUNT; k++)
		if (ClimateChainState(k) == ClimateChainState(weather))
			sum += w[k];
	return sum;
}

void ServerEnvironment::frontFor(int before, int after, float now)
{
	if (!climate.active() || before == after)
		return;
	const int a = ClimateChainState(before), b = ClimateChainState(after);
	const bool wetA = a == WEATHER_RAIN || a == WEATHER_HEAVY_RAIN, wetB = b == WEATHER_RAIN || b == WEATHER_HEAVY_RAIN;
	// (south of the equator the winds turn the other way round)
	const float hemi = settings.latitude < 0.0f ? -1.0f : 1.0f;
	const float r = Hash01(TimeBits(now) ^ 0xF407u);
	if (wetA && (b == WEATHER_SHOWERS || b == WEATHER_CLEAR || b == WEATHER_CLOUDY || b == WEATHER_GALE)) {
		// the cold front passes: the wind veers sharply and gusts, squally behind it
		frontVeer = hemi * (30.0f + 30.0f * r);
		frontGust = 1.5f;
		frontGusty = 1.4f;
	}
	else if ((a == WEATHER_CLEAR || a == WEATHER_CLOUDY || a == WEATHER_FOG) && wetB) {
		// a warm front comes: the wind backs, freshens a little, steadier in the warm sector
		frontVeer = -hemi * (20.0f + 20.0f * r);
		frontGust = 1.15f;
		frontGusty = 0.7f;
	}
	else if (b == WEATHER_THUNDERSTORM) {
		// a storm's outflow: from wherever the storm is
		frontVeer = (r - 0.5f) * 60.0f;
		frontGust = 1.6f;
		frontGusty = 1.3f;
	}
	else if (b == WEATHER_GALE) {
		frontVeer = hemi * (15.0f + 20.0f * r);
		frontGust = 1.2f;
		frontGusty = 1.2f;
	}
	else
		return;
	frontAt = now;
}

float ServerEnvironment::airMassOffset() const
{
	// (the wind the spell has, or a script's: a campaign's bitter easterly brings its cold)
	if (!climate.active() || !settings.seasons || legacyWeather || settings.windFrom != 0)
		return 0.0f;
	const float from = scriptWindFrom >= 0.0f && scriptWindUntil > state.time ? scriptWindFrom : spellFrom;
	if (from < 0.0f)
		return 0.0f;
	const int s = std::clamp(state.season, 0, 3);
	return climate.airMassC[s] * (ClimateWindAway(climate, s, from) - ClimateMeanAway(climate, s));
}

WindClimate ServerEnvironment::windClimate(float now) const
{
	WindClimate c;
	c.climate = climate.active() && settings.seasons && !legacyWeather;
	if (c.climate) {
		const int s = std::clamp(state.season, 0, 3);
		c.from = climate.windFrom[s];
		c.spellFrom = spellFrom;
		c.windiness = climate.windiness[s];
		if (frontAt >= 0.0f && now >= frontAt) {
			// (the turn eases back over about 4 minutes, the gusts over about 2)
			const float k = dm::exp(-(now - frontAt) / 240.0f), g = dm::exp(-(now - frontAt) / 120.0f);
			c.veer = frontVeer * k;
			c.gust = 1.0f + (frontGust - 1.0f) * g;
			c.gustiness = 1.0f + (frontGusty - 1.0f) * g;
		}
	}
	if (windScripted(now)) {
		c.scriptFrom = scriptWindFrom;
		c.scriptSpeed = scriptWindSpeed;
	}
	return c;
}

float ServerEnvironment::climateChain(int season, float weights[WEATHER_COUNT], float P[WEATHER_COUNT][WEATHER_COUNT]) const
{
	const float* seasonWeights = weightsFor(season);
	float total = 0.0f;
	for (int w = 0; w < WEATHER_COUNT; w++) {
		float wt = seasonWeights[w];
		if (!settings.weatherAllowed(w))
			wt = 0.0f;
		if (IsHarshWeather(w))
			wt *= state.severity == 0 ? 0.25f : state.severity == 2 ? 2.0f : 1.0f;
		// (the kinds of fog: the local ones come besides it)
		if (w == WEATHER_FOG && settings.kindsOfFog())
			wt *= FOG_KINDS_WEATHER_WEIGHT;
		weights[w] = wt;
		total += wt;
	}
	ClimateWeatherChain(weights, climate.fronts, P);
	return total;
}

void ServerEnvironment::pickClimateWeather(Server& server, float now)
{
	const int season = state.season;
	// the chain from the weather now (the game's first: as the season's weights have it)
	float weights[WEATHER_COUNT];
	float P[WEATHER_COUNT][WEATHER_COUNT];
	const float total = climateChain(season, weights, P);
	float stationary[WEATHER_COUNT] = {};
	for (int w = 0; w < WEATHER_COUNT; w++)
		stationary[ClimateChainState(w)] += weights[w];
	const int from = ClimateChainState(state.weather);
	// (the weather drawn for now when the last spell began, nextWeather, while the season still has it
	// and the lobby allows it; else, and for the game's first, drawn here)
	const bool foreseen = started && nextWeather >= 0 && nextWeather < WEATHER_COUNT && nextWeatherSeason == season && stationary[nextWeather] > 0.0f;
	int chosen = total <= 0.0f ? WEATHER_CLEAR : foreseen ? nextWeather : ClimateDrawWeather(started ? P[from] : stationary, Rand01());
	const int chainNow = chosen; // (before the temperature's and the debug panel's say)
	// what falls by the temperature now (rain, sleet, snow)
	chosen = ClimatePrecipitation(chosen, state.temperatureC, state.weather);
	if (forceWeather >= 0 && forceWeather < WEATHER_COUNT)
		chosen = forceWeather;
	frontFor(state.weather, chosen, now);
	// the spell's wind from the climate's wind rose: often the last spell's again (a little turned)
	// while the weather stays wet or dry, else a new draw - mostly the prevailing wind, any other
	// now and then, the rain more on the prevailing one
	{
		auto wet = [](int w) {
			const int c = ClimateChainState(w);
			return c == WEATHER_RAIN || c == WEATHER_HEAVY_RAIN || c == WEATHER_SHOWERS || c == WEATHER_GALE || c == WEATHER_THUNDERSTORM;
		};
		const float keep = Rand01(), draw = Rand01(), turn = Rand01();
		if (spellFrom >= 0.0f && started && wet(chosen) == wet(state.weather) && keep < 0.4f)
			spellFrom += (turn - 0.5f) * 30.0f;
		else
			spellFrom = ClimateDrawWindFrom(climate, season, ClimateChainState(chosen), draw);
		spellFrom -= 360.0f * std::floor(spellFrom / 360.0f);
	}
	const int before = state.weather;
	state.weather = chosen;
	// the spell's length: the classic's (a share of the season, or the lobby's custom minutes) by
	// the climate's pace this season, which the lobby's stability scales (frequent 0.4, normal 1,
	// seldom 2; custom: its own minutes)
	float lo, hi, length;
	if (settings.weatherStability == 4 && settings.changeRange(lo, hi))
		length = lo + (hi - lo) * Rand01();
	else {
		static const float STABILITY[5] = { 0.4f, 1.0f, 2.0f, 1.0f, 1.0f };
		const float base = std::clamp(settings.seasonLengthS() * (0.10f + 0.25f * Rand01()), 45.0f, 600.0f);
		length = std::clamp(base * climate.pace[std::clamp(season, 0, 3)] * STABILITY[std::clamp(settings.weatherStability, 0, 4)], 20.0f, 1800.0f);
	}
	weatherEnds = now + length;
	// the weather after this one, drawn now from this one's row (the chain goes by what the chain drew,
	// not by a weather the debug panel holds): known a spell ahead, so its high cloud can come first
	nextWeather = total <= 0.0f ? -1 : ClimateDrawWeather(P[ClimateChainState(chainNow)], Rand01());
	nextWeatherSeason = season;
	if (chosen == WEATHER_THUNDERSTORM)
		nextLightning = now + 4.0f + 6.0f * Rand01();
	if (trace)
		printf("ENVIRONMENT t=%.0f weather %s until %.0f (%s, %.1f C, from %s; then %s)\n", now, WeatherName(chosen), weatherEnds, SeasonName(season),
			state.temperatureC, WeatherName(before), nextWeather >= 0 ? WeatherName(nextWeather) : "-");
}

void ServerEnvironment::scriptWeather(Server& server, int weather, float seconds)
{
	if (weather < 0 || weather >= WEATHER_COUNT)
		return;
	const float now = server.timeManager.currentTime;
	scriptWeatherKind = weather;
	scriptWeatherUntil = seconds > 0.0f ? now + seconds : 1e30f;
	frontFor(state.weather, weather, now);
	state.weather = weather;
	weatherEnds = scriptWeatherUntil;
	if (weather == WEATHER_THUNDERSTORM)
		nextLightning = now + 4.0f;
	printf("ENVIRONMENT script t=%.0f: weather %s for %s\n", now, WeatherName(weather), seconds > 0.0f ? std::to_string((int)seconds).append(" s").c_str() : "good");
	nextUpdate = now;
	send(server);
}

void ServerEnvironment::scriptWind(Server& server, float fromDeg, float speed, float seconds)
{
	const float now = server.timeManager.currentTime;
	if (!windOn()) {
		settings.wind = 1;
		if (settings.windSeed == 0)
			settings.windSeed = 1;
	}
	scriptWindFrom = fromDeg < 0.0f ? -1.0f : fromDeg - 360.0f * std::floor(fromDeg / 360.0f);
	scriptWindSpeed = speed < 0.0f ? -1.0f : std::min(speed, 40.0f);
	scriptWindUntil = seconds > 0.0f ? now + seconds : 1e30f;
	printf("ENVIRONMENT script t=%.0f: wind from %.0f at %.1f m/s\n", now, scriptWindFrom, scriptWindSpeed);
	nextWindUpdate = now;
	updateWind(server);
}

void ServerEnvironment::scriptRelease(Server& server, bool weather, bool windToo)
{
	const float now = server.timeManager.currentTime;
	if (weather && scriptWeatherUntil >= 0.0f) {
		scriptWeatherUntil = -1.0f;
		scriptWeatherKind = -1;
		weatherEnds = now; // (the next update draws on from it)
		nextUpdate = now;
	}
	if (windToo && scriptWindUntil >= 0.0f) {
		scriptWindUntil = scriptWindFrom = scriptWindSpeed = -1.0f;
		nextWindUpdate = now;
	}
}

void ServerEnvironment::scriptCloudsFromAbove(Server& server, int view, float seconds)
{
	const float now = server.timeManager.currentTime;
	scriptCloudsAbove = view < 0 ? -1 : view != 0 ? 1 : 0;
	scriptCloudsAboveUntil = view < 0 ? -1.0f : seconds > 0.0f ? now + seconds : 1e30f;
	printf("ENVIRONMENT script t=%.0f: clouds from above %s\n", now, scriptCloudsAbove < 0 ? "as each client has it" : scriptCloudsAbove ? "on" : "off");
	send(server);
}

bool ServerEnvironment::scriptSetting(Server& server, const std::string& name, float value)
{
	EnvironmentSettings probe = settings;
	if (name != "hour" && name != "season" && name != "weather" && name != "sunrise" && name != "sunset" && !probe.apply(name, value))
		return false;
	debugSet(server, name, value);
	if (name == "climate" || name == "latitude" || name == "warmCurrent") {
		resolveClimate(server);
		nextUpdate = server.timeManager.currentTime;
		send(server);
	}
	return true;
}

bool ServerEnvironment::scriptClimate(Server& server, const std::string& field, int season, float value)
{
	if (!climate.active())
		return false;
	const int s0 = season < 0 ? 0 : std::clamp(season, 0, 3), s1 = season < 0 ? 3 : s0;
	bool ok = true;
	for (int s = s0; s <= s1; s++) {
		if (field == "pace") climate.pace[s] = std::clamp(value, 0.05f, 10.0f);
		else if (field == "windSteady") climate.windSteady[s] = std::clamp(value, 0.05f, 20.0f);
		else if (field == "airMassC") climate.airMassC[s] = std::clamp(value, -30.0f, 30.0f);
		else if (field == "windiness") climate.windiness[s] = std::clamp(value, 0.0f, 4.0f);
		else if (field == "windFrom") climate.windFrom[s] = value - 360.0f * std::floor(value / 360.0f);
		else if (field == "meanC") climate.meanC[s] = std::clamp(value, -60.0f, 60.0f);
		else if (field.compare(0, 7, "weight:") == 0) {
			const int w = ClimateWeatherFromKey(field.substr(7));
			if (w < 0)
				return false;
			climate.weights[s][w] = std::max(value, 0.0f);
		}
		else
			ok = false;
	}
	if (!ok) {
		if (field == "fronts") climate.fronts = std::clamp(value, 0.0f, 1.0f);
		else if (field == "windTail") climate.windTail = std::clamp(value, 0.0f, 1.0f);
		else if (field == "windSecond") climate.windSecond = std::clamp(value, 0.0f, 1.0f);
		else if (field == "windSecondAt") climate.windSecondAt = value - 360.0f * std::floor(value / 360.0f);
		else if (field == "maxC") climate.maxC = value;
		else if (field == "rainFlood") climate.rainFlood = std::max(value, 0.0f);
		else if (field == "snowmeltM") climate.snowmeltM = std::max(value, 0.0f);
		else if (field == "annualRiseM") climate.annualRiseM = std::max(value, 0.0f);
		else return false;
	}
	printf("ENVIRONMENT script t=%.0f: climate %s (season %d) = %g\n", server.timeManager.currentTime, field.c_str(), season, value);
	setClimate(server, climate);
	return true;
}

float ServerEnvironment::fogWeather() const
{
	if (settings.fogStrength >= 0)
		return settings.fogStrength / 100.0f;
	return FogSpellStrength(climate.active() ? climate.cls : (int)CLIMATE_CLASSIC, state.season, fogSpellDraw[0], fogSpellDraw[1]);
}

int ServerEnvironment::weatherAt(Server& server, const Vector3& at) const
{
	if (state.fogKinds && (state.weather == WEATHER_CLEAR || state.weather == WEATHER_CLOUDY || state.weather == WEATHER_HEATWAVE || state.weather == WEATHER_DROUGHT))
		if (const FogMap* m = PrepareFogMap(server.terrain))
			if (LocalFogAt(*m, state, m->blockAt(at.x, at.z)).most() >= FOG_NAMED)
				return WEATHER_FOG;
	return state.weather;
}

void ServerEnvironment::updateFogKinds(Server& server, const SunState& sun, float dt)
{
	const FogMap* map = PrepareFogMap(server.terrain);
	if (!map)
		return;
	const int cls = climate.active() ? climate.cls : (int)CLIMATE_CLASSIC;
	const float now = state.time;
	// a new spell of weather: its numbers (the fog's strength twice, its depth, the sea's and the hills' chance)
	if (weatherEnds != fogSpellEnds) {
		fogSpellEnds = weatherEnds;
		for (float& d : fogSpellDraw)
			d = Rand01();
	}
	if (state.weather == WEATHER_FOG)
		state.fogDepth = dt > 0.0f ? Approach(state.fogDepth, FogSpellDepth(fogSpellDraw[2]), 1.0f, 1.0f) : FogSpellDepth(fogSpellDraw[2]);
	const bool windy = windOn();
	const float speed = windy ? wind.speed : 2.0f;
	const int w = state.weather;
	const float hour = state.dayFraction * 24.0f;
	const float hourS = settings.dayLengthS() / 24.0f; // an hour of the game's day, seconds

	// ---- morning fog: from three hours before sunrise, thickest at it, gone within three after
	float morning = 0.0f;
	const float dayHours = sun.sunset - sun.sunrise;
	if (settings.dayNight && dayHours > 1.0f && dayHours < 23.0f) {
		const int day = (int)std::floor(settings.startHour / 24.0f + settings.dayShift + now / settings.dayLengthS() + 0.25f);
		if (day != fogMorningDay) {
			fogMorningDay = day;
			fogMorningDraw = Rand01();
		}
		float h = hour - sun.sunrise;
		h -= 24.0f * std::floor((h + 12.0f) / 24.0f); // -12..12 hours from sunrise
		const float up = std::clamp((h + 3.0f) / 2.7f, 0.0f, 1.0f), down = std::clamp((h - 0.4f) / 2.3f, 0.0f, 1.0f);
		const float clock = up * up * (3.0f - 2.0f * up) * (1.0f - down * down * (3.0f - 2.0f * down));
		// (the wind down in a valley by night is a good deal lighter than the weather's)
		const float calm = 1.0f - std::clamp((0.6f * speed - 2.4f) / 3.0f, 0.0f, 1.0f);
		const float sky = w == WEATHER_CLEAR ? 1.0f : w == WEATHER_CLOUDY ? 0.8f : 0.0f;
		const float damp = 0.9f + 0.2f * state.wetness;
		const float share = MorningFogShare(cls, state.season);
		// (the night's own number: some mornings stay clear, more of them where fog is rare)
		const float night = std::clamp((share - 0.75f * fogMorningDraw) / 0.35f, 0.0f, 1.0f) * (1.0f - 0.45f * fogMorningDraw);
		morning = std::clamp(clock * calm * sky * damp * night, 0.0f, 1.0f);
	}
	// ---- sea fog: a light wind off the sea, by the season, some spells of dry weather
	float seaStrength = 0.0f, reach = 0.0f;
	if (map->sea) {
		// how far the wind comes off the sea: any wind where the sea lies all round
		const float off = windy ? -(wind.dirX * map->seaDirX + wind.dirZ * map->seaDirZ) : 1.0f;
		const float straight = std::clamp((off + 0.1f) / 0.6f, 0.0f, 1.0f);
		const float onshore = 0.8f + (straight - 0.8f) * map->seaOneWay;
		const float light = std::clamp((speed - 0.5f) / 1.5f, 0.0f, 1.0f) * (1.0f - std::clamp((speed - 6.0f) / 3.0f, 0.0f, 1.0f));
		const float sky = w == WEATHER_CLEAR ? 1.0f : w == WEATHER_CLOUDY ? 0.9f : w == WEATHER_FOG ? 0.7f : w == WEATHER_HEATWAVE ? 0.6f : 0.0f;
		const float spell = std::clamp((SeaFogShare(cls, state.season) * 0.55f - fogSpellDraw[2]) / 0.2f, 0.0f, 1.0f) * (0.6f + 0.4f * fogSpellDraw[1]);
		seaStrength = std::clamp(onshore * light * sky * spell, 0.0f, 1.0f);
		// the midday sun burns it back to the shore
		const float noon = settings.dayNight ? std::clamp(1.0f - std::fabs(hour - 13.5f) / 4.5f, 0.0f, 1.0f) : 0.3f;
		reach = std::clamp(60.0f + 50.0f * speed * onshore, 60.0f, 350.0f) * (1.0f - 0.65f * noon);
		seaStrength *= 1.0f - 0.35f * noon;
	}
	// ---- cloud on the hills: rain and damp air, on a map with high hills
	float hill = 0.0f, base = map->low + 0.75f * map->relief();
	if (map->relief() > 45.0f) {
		static const float WET[WEATHER_COUNT] = { 0.0f, 0.5f, 0.9f, 1.0f, 0.9f, 0.0f, 0.75f, 0.6f, 0.0f, 0.0f, 0.65f, 0.9f, 0.3f };
		// (some spells go without it, more of the dry ones)
		const float spell = std::clamp((HillFogShare(cls, state.season) * (w == WEATHER_CLOUDY ? 0.4f : 0.7f) - fogSpellDraw[3]) / 0.2f, 0.0f, 1.0f);
		const float high = std::clamp((map->relief() - 45.0f) / 20.0f, 0.0f, 1.0f);
		hill = std::clamp(WET[std::clamp(w, 0, WEATHER_COUNT - 1)] * HillFogShare(cls, state.season) * spell * high, 0.0f, 1.0f);
		// the heavier the rain, the lower it hangs; never down in the valleys (50 m over them at least)
		base = map->low + std::max(50.0f, map->relief() * (0.82f - 0.22f * state.rain - 0.15f * fogSpellDraw[0]));
	}
	// held (map.json, a script, the F9 panel)
	if (settings.fogMorning >= 0)
		morning = settings.fogMorning / 100.0f;
	if (settings.fogSea >= 0 && map->sea) {
		seaStrength = settings.fogSea / 100.0f;
		reach = std::max(reach, 200.0f);
	}
	if (settings.fogHills >= 0 && map->relief() > 30.0f)
		hill = settings.fogHills / 100.0f;
	if (dt <= 0.0f || !started || snapFog) {
		snapFog = false;
		state.morningFog = morning;
		state.seaFog = seaStrength;
		state.seaReach = reach;
		state.hillFog = hill;
		state.cloudBase = base;
		return;
	}
	// it comes and goes: morning fog within half an hour of the game's day, the others over a
	// minute and a half; the sea fog's edge and the cloud's base drift
	const float quick = std::clamp(2.0f / std::max(hourS, 1.0f), 1.0f / 60.0f, 1.0f);
	state.morningFog = Approach(state.morningFog, morning, quick, quick);
	state.seaFog = Approach(state.seaFog, seaStrength, 1.0f / 90.0f, 1.0f / 60.0f);
	state.seaReach = Approach(state.seaReach, reach, 3.0f, 3.0f);
	state.hillFog = Approach(state.hillFog, hill, 1.0f / 90.0f, 1.0f / 90.0f);
	state.cloudBase = Approach(state.cloudBase, base, 0.5f, 0.5f);
}

void ServerEnvironment::pickWeather(Server& server, float now)
{
	if (climate.active() && settings.seasons && !legacyWeather) {
		pickClimateWeather(server, now);
		return;
	}
	const int season = state.season;
	const float* seasonWeights = weightsFor(season);
	float weights[WEATHER_COUNT];
	float total = 0.0f;
	for (int w = 0; w < WEATHER_COUNT; w++) {
		float wt = settings.seasons ? seasonWeights[w] : (w == WEATHER_CLEAR ? 1.0f : 0.0f);
		// (custom: only the weathers allowed in this game)
		if (!settings.weatherAllowed(w))
			wt = 0.0f;
		if (IsHarshWeather(w))
			wt *= state.severity == 0 ? 0.25f : state.severity == 2 ? 2.0f : 1.0f;
		if (w == WEATHER_FOG && settings.kindsOfFog())
			wt *= FOG_KINDS_WEATHER_WEIGHT;
		// not the same storm twice running
		if (w == state.weather && IsHarshWeather(w))
			wt *= 0.3f;
		weights[w] = wt;
		total += wt;
	}
	float r = Rand01() * total;
	int chosen = WEATHER_CLEAR;
	for (int w = 0; w < WEATHER_COUNT; w++) {
		if (r < weights[w] || w == WEATHER_COUNT - 1) {
			chosen = w;
			if (weights[w] > 0.0f)
				break;
		}
		r -= weights[w];
	}
	// (none possible: none of the allowed weathers comes in this season, custom; clear then)
	const bool fallback = total <= 0.0f;
	if (weights[chosen] <= 0.0f)
		chosen = WEATHER_CLEAR;
	if (forceWeather >= 0 && forceWeather < WEATHER_COUNT)
		chosen = forceWeather;
	state.weather = chosen;
	nextWeather = -1; // (the classic weather is drawn when its time comes: no veils ahead of it)
	float lo, hi;
	if (settings.changeRange(lo, hi))
		weatherEnds = now + lo + (hi - lo) * Rand01();
	else {
		const float length = settings.seasonLengthS() * (0.10f + 0.25f * Rand01());
		weatherEnds = now + std::clamp(length, 45.0f, 600.0f);
	}
	if (trace && fallback)
		printf("ENVIRONMENT t=%.0f no allowed weather in %s: clear\n", now, SeasonName(season));
	if (chosen == WEATHER_THUNDERSTORM)
		nextLightning = now + 4.0f + 6.0f * Rand01();
	if (trace)
		printf("ENVIRONMENT t=%.0f weather %s until %.0f (%s, %.1f C)\n", now, WeatherName(chosen), weatherEnds, SeasonName(season), state.temperatureC);
}

void ServerEnvironment::strikeLightning(Server& server, const Vector3* near)
{
	// the candidates: every player's characters and buildings, in the tree's order
	std::vector<ServerGameObject*> buildings, walls, characters;
	auto walk = [&](ServerGameObject* obj, auto& self) -> void {
		for (const auto& [type, children] : obj->children)
			for (CommonGameObject* c : children) {
				ServerGameObject* so = (ServerGameObject*)c;
				if (so->deleted || (so->flags & CommonGameObject::fTerminated))
					continue;
				const uint8_t k = kindOf(so->blueprint);
				if (so->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING && k != K_FOUNDATION) {
					// the walls, most of the buildings, apart: lightning goes for houses and towers
					const std::string& n = so->blueprint->name;
					const bool wall = ContainsCI(n, "stockade") || ContainsCI(n, "wall") || ContainsCI(n, "paling") || ContainsCI(n, "gate");
					(wall ? walls : buildings).push_back(so);
				}
				else if (k == K_LIVING || k == K_MACHINE || k == K_UNDEAD)
					characters.push_back(so);
				self(so, self);
			}
	};
	walk(server.getLevel(), walk);
	ServerGameObject* target = nullptr;
	const ServerGameObject* struckTree = nullptr;
	Vector3 groundAt;
	if (near) {
		// (the tests' hook: no random numbers drawn)
		float best = 1e30f;
		for (auto* list : { &buildings, &walls })
			for (ServerGameObject* b : *list)
				if (const float d = (b->position - *near).sqlen2xz(); d < best) {
					best = d;
					target = b;
				}
	}
	else {
		// Where it strikes, as real lightning does (the user, 2026-12-18: "the lightning can hit
		// anywhere ... it also CAN just hit the ground"): the leader comes down over a point of the
		// map, anywhere, the open sea a third more often than the land; whatever stands within its
		// reach of that point takes the strike, else the ground (or the sea) there. The reach is the
		// attractive radius of the electro-geometric model (Eriksson 1987): 0.84 I^0.74 h^0.6 metres
		// for a strike of I kA onto a thing h metres tall, here at half of it (the game's land is
		// more crowded than the real one: at 0.6, with trees 10 m tall, 4 Peaks' woods took 47% of the
		// strikes); I from the measured spread of first strokes (Berger:
		// median about 31 kA). So the taller and the more of them, the likelier: a forest more than
		// a lone tree, a town more than a house, a house more than a man, a tower most
		const auto [aw, ah] = server.terrain->getPlayableArea();
		const auto [tw, th] = server.terrain->getNumPlayableTiles();
		auto waterAt = [&](float x, float z) {
			const int tx = std::clamp((int)(x / 5.0f), 0, tw - 1), tz = std::clamp((int)(z / 5.0f), 0, th - 1);
			const TerrainTile* tile = server.terrain->getPlayableTile(tx, tz);
			return tile && tile->fullOfWater;
		};
		float x = Rand01() * aw, z = Rand01() * ah;
		if (!waterAt(x, z) && Rand01() < 0.25f) {
			x = Rand01() * aw;
			z = Rand01() * ah;
		}
		static const float CURRENT_KA[8] = { 8, 14, 20, 26, 31, 38, 48, 70 };
		const float reachK = 0.5f * 0.84f * dm::pow(CURRENT_KA[SimRand() % 8], 0.74f);
		// how tall each is (metres; the walls apart, the buildings by their kind)
		auto heightOf = [&](const ServerGameObject* o) -> float {
			const std::string& n = o->blueprint->name;
			if (o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
				if (ContainsCI(n, "stockade") || ContainsCI(n, "wall") || ContainsCI(n, "paling") || ContainsCI(n, "gate"))
					return ContainsCI(n, "tower") ? 12.0f : 5.0f;
				if (ContainsCI(n, "palace") || ContainsCI(n, "castle") || ContainsCI(n, "cathedral"))
					return 25.0f;
				if (ContainsCI(n, "tower") || ContainsCI(n, "church") || ContainsCI(n, "mill") || ContainsCI(n, "keep") || ContainsCI(n, "spire"))
					return 18.0f;
				if (ContainsCI(n, "manor") || ContainsCI(n, "village") || ContainsCI(n, "barracks") || ContainsCI(n, "abbey"))
					return 12.0f;
				return 8.0f;
			}
			if (ContainsCI(n, "tree"))
				return 7.0f; // (a wood's trees shield each other: less than their full height)
			const uint8_t k = kindOf(o->blueprint);
			return k == K_MACHINE ? (ContainsCI(n, "tower") ? 10.0f : 3.5f) : 2.0f;
		};
		float bestMargin = 0.0f;
		const Vector3 at(x, 0, z);
		auto consider = [&](const ServerGameObject* o) {
			const float reach = reachK * dm::pow(heightOf(o), 0.6f);
			const float d2 = (o->position - at).sqlen2xz();
			if (d2 >= reach * reach)
				return false;
			const float margin = reach - std::sqrt(d2);
			if (margin <= bestMargin)
				return false;
			bestMargin = margin;
			return true;
		};
		for (auto* list : { &buildings, &walls, &characters })
			for (ServerGameObject* o : *list)
				if (consider(o)) {
					target = o;
					struckTree = nullptr;
				}
		// the trees (in the tiles' lists, which hold every one) within the tallest reach
		if (server.tiles) {
			const int span = (int)(reachK * dm::pow(7.0f, 0.6f) / 5.0f) + 1;
			const int cx = (int)(x / 5.0f), cz = (int)(z / 5.0f);
			for (int tz = std::max(cz - span, 0); tz <= std::min(cz + span, th - 1); tz++)
				for (int tx = std::max(cx - span, 0); tx <= std::min(cx + span, tw - 1); tx++)
					for (const auto& ref : server.tiles[tz * tw + tx].objList)
						if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && o->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER
							&& ContainsCI(o->blueprint->name, "tree") && consider(o)) {
							target = nullptr;
							struckTree = o;
						}
		}
		groundAt = Vector3(x, server.terrain->getHeight(x, z), z);
	}
	state.lightningCount++;
	if (target) {
		state.lightningPos = target->position;
		const bool isBuilding = target->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING;
		(isBuilding ? stats.lightningBuildings : stats.lightningUnits)++;
		// the Act of God's own strike (AOG Lightning.cpp): damage, the building set on fire, the
		// characters around hurt, the effect
		const int seq = server.gameSet->actionSequences.names.getIndex("Damage Done By Direct Lightning");
		const int hpItem = server.gameSet->items.names.getIndex("Hit Points");
		const SrvGORef struck = target;
		const bool struckAlive = !isBuilding && hpItem >= 0 && target->getItem(hpItem) > 0.0f;
		ServerGameObject* struckPlayer = target->getPlayer();
		// (the unit history: the struck and those around it hurt by the strike)
		if (!isBuilding)
			server.unitHistory.noteCause(target->id, "struck by lightning", (float)server.timeManager.currentTime);
		for (ServerGameObject* c : characters)
			if ((c->position - target->position).sqlen2xz() < 15.0f * 15.0f)
				server.unitHistory.noteCause(c->id, "struck by lightning", (float)server.timeManager.currentTime);
		// (a storm's fire is nobody's: not the player of an earlier Act of God, arson or fire
		// trebuchet left as its possible source, who would be credited with the building burnt down)
		if (const int src = server.gameSet->associations.names.getIndex("Possible Source Of Fire"); isBuilding && src >= 0)
			target->clearAssociates(src);
		// (a building: a scratch and set alight, redata's "wkbai patches\Lightning.cpp")
		if (seq >= 0) {
			SrvScriptContext ctx(&server, target);
			auto _ = ctx.change(ctx.sequenceExecutor, target);
			server.gameSet->actionSequences[seq].run(&ctx);
		}
		else {
			damage(server, target, isBuilding ? 0.06f : 1.0f, "struck by lightning");
			if (const int fire = server.gameSet->actionSequences.names.getIndex("Set Fire to Building"); isBuilding && fire >= 0)
				if (ServerGameObject* b = struck.get(); b && !b->deleted) {
					SrvScriptContext ctx(&server, b);
					auto _ = ctx.change(ctx.sequenceExecutor, b);
					server.gameSet->actionSequences[fire].run(&ctx);
				}
		}
		if (ServerGameObject* u = struck.get(); struckAlive && struckPlayer && (!u || u->getItem(hpItem) <= 0.0f))
			stats.deathsBy[struckPlayer->id][4]++;
		if (trace)
			printf("ENVIRONMENT t=%.0f lightning hits (%s) %s %u at (%.0f, %.0f)\n", state.time, seq >= 0 ? "the scripts' strike" : "own damage", target->blueprint->name.c_str(), target->id, target->position.x, target->position.z);
	}
	else if (struckTree) {
		// a tree: split, scorched (drawn charred) and set alight (the user, 2026-12-19: "Struck trees
		// should also burn, with the chance of the fire to spread as usual"): a burning patch at its
		// foot, which spreads, burns out and sets buildings alight as any other (updateFires: in a
		// storm's rain it burns out sooner and spreads little; in the heat a wildfire)
		state.lightningPos = struckTree->position;
		stats.lightningTrees++;
		const uint32_t struckId = struckTree->id;
		const Vector3 foot = struckTree->position;
		if (igniteAt(server, foot, 25.0f + 15.0f * Rand01())) {
			stats.wildfires++;
			stats.fromLightning++;
		}
		// (after the patch, which counts the trees it lights and burns as long as they do)
		if (charred.insert(struckId).second)
			charredOrder.push_back(struckId);
		if (trace)
			printf("ENVIRONMENT t=%.0f lightning hits a tree %u at (%.0f, %.0f)\n", state.time, struckTree->id, struckTree->position.x, struckTree->position.z);
	}
	else {
		state.lightningPos = groundAt;
		stats.lightningGround++;
	}
	const float spacing = state.severity == 0 ? 1.8f : state.severity == 2 ? 0.6f : 1.0f;
	nextLightning = state.time + (5.0f + 15.0f * Rand01()) * spacing;
}

void ServerEnvironment::applyExposure(Server& server)
{
	// the shelters (villages and manors, keep, castle, palace): their players and places
	struct Shelter { CommonGameObject* player; Vector3 pos; };
	std::vector<Shelter> shelters;
	this->shelters.clear();
	std::vector<ServerGameObject*> living;
	auto walk = [&](ServerGameObject* obj, auto& self) -> void {
		for (const auto& [type, children] : obj->children)
			for (CommonGameObject* c : children) {
				ServerGameObject* so = (ServerGameObject*)c;
				if (so->deleted || (so->flags & CommonGameObject::fTerminated))
					continue;
				const uint8_t k = kindOf(so->blueprint);
				if (k == K_SHELTER) {
					shelters.push_back({ so->getPlayer(), so->position });
					this->shelters.push_back({ so->getPlayer() ? so->getPlayer()->id : 0u, so->position });
				}
				else if (k == K_LIVING)
					living.push_back(so);
				self(so, self);
			}
	};
	walk(server.getLevel(), walk);
	const int hp = server.gameSet->items.names.getIndex("Hit Points");
	const float T = state.temperatureC;
	const float coldFeel = this->coldFeel();
	const float heatFeel = this->heatFeel();
	std::set<uint32_t> present;
	for (ServerGameObject* unit : living) {
		CommonGameObject* player = unit->getPlayer();
		if (!player || player->blueprint->name == "Neutral Player")
			continue;
		bool sheltered = (unit->parent && unit->parent->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) || unit->lodging == LODGE_INSIDE;
		for (size_t i = 0; i < shelters.size() && !sheltered; i++) {
			const Shelter& s = shelters[i];
			if (s.player != player && (!s.player || server.getDiplomaticStatus(s.player, player) != 0))
				continue;
			if ((s.pos - unit->position).sqlen2xz() <= 45.0f * 45.0f)
				sheltered = true;
		}
		const bool moving = unit->movement.isMoving();
		auto it = exposure.find(unit->id);
		Exposure e = it != exposure.end() ? it->second : Exposure();
		if (sheltered) {
			e.cold = std::max(0.0f, e.cold - 5.0f);
			e.heat = std::max(0.0f, e.heat - 5.0f);
		}
		else {
			if (coldFeel < 2.0f)
				e.cold += (2.0f - coldFeel) / 6.0f * (moving ? 1.5f : 1.0f) * (1.0f + 0.5f * state.snowCover);
			else
				e.cold = std::max(0.0f, e.cold - 2.0f);
			if (heatFeel > 30.0f)
				e.heat += (heatFeel - 30.0f) / 4.0f * (moving ? 1.5f : 1.0f);
			else
				e.heat = std::max(0.0f, e.heat - 2.0f);
			e.cold = std::min(e.cold, 200.0f);
			e.heat = std::min(e.heat, 200.0f);
		}
		float frac = 0.0f;
		bool cold = false;
		if (!sheltered && e.cold > 100.0f && coldFeel < -4.0f) {
			frac = 0.004f * (-4.0f - coldFeel) / 4.0f;
			cold = true;
		}
		else if (!sheltered && e.heat > 100.0f && heatFeel > 34.0f)
			frac = 0.004f * (heatFeel - 33.0f) / 3.0f;
		if (e.cold > 0.0f || e.heat > 0.0f) {
			exposure[unit->id] = e;
			present.insert(unit->id);
		}
		else if (it != exposure.end())
			exposure.erase(it);
		if (frac > 0.0f && hp >= 0) {
			const SrvGORef ref = unit;
			const bool wasAlive = unit->getItem(hp) > 0.0f;
			damage(server, unit, frac, cold ? "froze to death" : "died of thirst");
			if (ServerGameObject* u = ref.get(); wasAlive && (!u || u->getItem(hp) <= 0.0f)) {
				(cold ? stats.frozen : stats.thirst)++;
				countDeath(unit, cold ? 0 : 1);
				if (trace)
					printf("ENVIRONMENT t=%.0f %s %u died of %s (%.1f C)\n", state.time, unit->blueprint->name.c_str(), ref.objid, cold ? "the cold" : "thirst", T);
			}
		}
	}
	// the units gone
	for (auto it = exposure.begin(); it != exposure.end();)
		if (!present.count(it->first))
			it = exposure.erase(it);
		else
			++it;
}

void ServerEnvironment::prepareFloods(Server& server)
{
	floodPrepared = true;
	floodTiles.clear();
	deepTiles.clear();
	Terrain* t = server.terrain;
	if (!t)
		return;
	const Terrain::AsRead asRead(t);
	const auto [w, h] = t->getNumPlayableTiles();
	gridW = w;
	gridH = h;
	deepGrid.assign((size_t)w * h, 0);
	floodIndex.assign((size_t)w * h, -1);
	for (int z = 0; z < h; z++)
		for (int x = 0; x < w; x++) {
			const TerrainTile* tile = t->getPlayableTile(x, z);
			if (tile && tile->fullOfWater) {
				const float bed = std::min({ t->getVertex(t->edge + x, t->edge + z), t->getVertex(t->edge + x + 1, t->edge + z),
					t->getVertex(t->edge + x, t->edge + z + 1), t->getVertex(t->edge + x + 1, t->edge + z + 1) });
				if ((tile->slopedWater ? t->waterDepthAt(t->edge + x, t->edge + z) : tile->waterLevel - bed) > 1.5f) {
					deepTiles.push_back(z * w + x);
					deepGrid[z * w + x] = 1;
				}
			}
		}
	{
		const std::vector<float> all = FloodRiseScale(t);
		riseScale.assign((size_t)w * h, 1.0f);
		for (int z = 0; z < h; z++)
			for (int x = 0; x < w; x++)
				riseScale[(size_t)z * w + x] = all[(size_t)(z + (int)t->edge) * t->width + x + (int)t->edge];
	}
	for (const FloodLand& f : FindFloodLand(t)) {
		floodIndex[f.z * w + f.x] = (int)floodTiles.size();
		floodTiles.push_back({ f.z * w + f.x, f.water, f.ground, f.riseScale });
	}
}

void ServerEnvironment::applyFloods(Server& server)
{
	if (!floodPrepared)
		prepareFloods(server);
	stats.floodTiles = floodTiles.size();
	stats.floodedTiles = 0;
	if (!server.tiles)
		return;
	const int hp = server.gameSet->items.names.getIndex("Hit Points");
	std::set<uint32_t> buildingsDone;
	struct FloodHit { SrvGORef obj; float frac; const char* cause; };
	std::vector<FloodHit> hits; // applied after the walk
	// the ice: walked on from ICE_WALKABLE; who is still out on deep water once it is thinner than
	// ICE_BREAKS goes through it (a fifth of their health a second)
	iceToTerrain(server);
	if (server.terrain->waterFrozen) {
		int onIce = 0;
		for (int ti : deepTiles)
			for (const auto& ref : server.tiles[ti].objList)
				if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !o->blueprint->canWalkOnWater())
					onIce++;
		stats.onIceMost = std::max(stats.onIceMost, onIce);
		stats.onIceSeconds += onIce;
	}
	if (state.ice > 0.0f && state.ice < ICE_BREAKS)
		for (int ti : deepTiles)
			for (const auto& ref : server.tiles[ti].objList)
				if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER
					&& !o->blueprint->canWalkOnWater() && waterHardiness(o->blueprint) != WATER_UNHARMED
					&& (kindOf(o->blueprint) == K_LIVING || kindOf(o->blueprint) == K_MACHINE || kindOf(o->blueprint) == K_UNDEAD))
					hits.push_back({ o, kindOf(o->blueprint) == K_UNDEAD ? 0.4f : 0.2f, "went through the ice" });
	if (state.waterRise < 0.1f && hits.empty())
		return;
	static const std::vector<FloodTile> none;
	for (const FloodTile& ft : state.waterRise < 0.1f ? none : floodTiles) {
		const float depth = ft.water + state.waterRise * ft.scale - ft.ground;
		if (depth <= 0.1f)
			continue;
		stats.floodedTiles++;
		// (the annual flood leaves its silt: the farmland it covered yields more for a year)
		if (climate.annualRiseM > 0.0f && ClimateAnnualRise(climate, state.yearFraction) > 0.3f) {
			if (fertileUntil.size() != (size_t)gridW * gridH)
				fertileUntil.assign((size_t)gridW * gridH, -1.0f);
			if (fertileUntil[ft.tile] < state.time)
				stats.fertileTiles++;
			fertileUntil[ft.tile] = state.time + 4.0f * settings.seasonLengthS();
		}
		auto& tile = server.tiles[ft.tile];
		if (ServerGameObject* b = tile.building.getFrom<Server>(); b && !b->deleted && buildingsDone.insert(b->id).second)
			hits.push_back({ b, 0.0015f * std::min(depth, 2.0f), nullptr });
		// drowning: in more than 1 m of water, the undead in more than 0.5 m and twice as fast
		// (the depth where each stands: at the tile's middle, a unit gone ashore up the dry side
		// of a shore tile had drowned on, the user's flood play test of 17.9, 2026-12-02: "lose
		// health even after they are back on shore walking")
		if (depth > 0.5f && state.ice < 0.6f)
			for (const auto& ref : tile.objList)
				if (ServerGameObject* o = ref.getFrom<Server>(); o && !o->deleted && o->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER
					&& !o->blueprint->canWalkOnWater() && waterHardiness(o->blueprint) != WATER_UNHARMED) {
					const float here = ft.water + state.waterRise * ft.scale - server.terrain->getHeight(o->position.x, o->position.z);
					const uint8_t k = kindOf(o->blueprint);
					if (k == K_UNDEAD && here > 0.5f)
						hits.push_back({ o, 0.1f, "drowned" });
					else if (here > 1.0f && (k == K_LIVING || k == K_MACHINE))
						hits.push_back({ o, 0.05f, "drowned" });
				}
	}
	if (trace && simTraceCountdown-- <= 0) {
		simTraceCountdown = 30;
		size_t withBuilding = 0, withObjects = 0;
		for (const FloodTile& ft : floodTiles)
			if (ft.water + state.waterRise * ft.scale - ft.ground > 0.1f) {
				withBuilding += server.tiles[ft.tile].building.objid != 0;
				withObjects += !server.tiles[ft.tile].objList.empty();
			}
		printf("ENVIRONMENT t=%.0f flood: %zu tiles under water, %zu with a building, %zu with objects; %zu hits\n", state.time, stats.floodedTiles, withBuilding, withObjects, hits.size());
	}
	for (auto& [ref, frac, cause] : hits)
		if (ServerGameObject* o = ref.get()) {
			const bool building = o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING;
			const bool wasAlive = building || (hp >= 0 && o->getItem(hp) > 0.0f);
			damage(server, o, frac, cause);
			if (building) {
				stats.floodedBuildings++;
				stats.floodDamage += frac;
			}
			else if (ServerGameObject* u = ref.get(); wasAlive && (!u || u->getItem(hp) <= 0.0f)) {
				stats.drowned++;
				countDeath(o, 2);
			}
		}
}

void ServerEnvironment::startClock(float now)
{
	// a new game starts at the start hour and in the start season, whatever the clock the map was
	// saved with (some levels' game time is far from 0: a winter night instead of a spring morning)
	if (clockStarted)
		return;
	clockStarted = true;
	if (now > 0.0f) {
		auto frac = [](float x) { return x - std::floor(x); };
		// (a hair past: the floor of the seasons elapsed must not round to the season before)
		settings.dayShift = frac(settings.dayShift - now / settings.dayLengthS() + 1e-5f);
		settings.yearShift = frac(settings.yearShift - now / (4.0f * settings.seasonLengthS()) + 1e-5f);
	}
	printf("ENVIRONMENT clock starts at game time %.2f: %05.2f h (start hour %d)\n", now, EnvDayFraction(settings, now) * 24.0f, settings.startHour);
}

void ServerEnvironment::update(Server& server)
{
	if (!server.getLevel() || !server.gameSet || !server.terrain)
		return;
	updateWind(server);
	updateTides(server);
	// without day and night and the seasons: only the game's sky, once, for the clients to draw
	if (!enabled()) {
		if (!skySent) {
			skySent = true;
			send(server);
		}
		return;
	}
	const float now = server.timeManager.currentTime;
	if (started && now < nextUpdate)
		return;
	const float dt = started ? 1.0f : 0.0f;
	nextUpdate = now + 1.0f;
	if (!started)
		startClock(now);
	if (!climateKnown)
		resolveClimate(server);
	state.time = now;
	state.dayFraction = EnvDayFraction(settings, now);
	state.yearFraction = EnvYearFraction(settings, now);

	if (settings.seasons) {
		int year;
		if (settings.unevenSeasons()) {
			// (the climate's calendar: its seasons by their shares; a new year at the year fraction's 0)
			year = (int)std::floor(settings.startSeasonFraction() + settings.yearShift + now / (4.0f * settings.seasonLengthS()));
			state.season = settings.seasonAt(state.yearFraction);
		}
		else {
			const int absSeason = (int)std::floor(settings.seasonsElapsed(now)) + settings.startSeason;
			state.season = absSeason % 4;
			year = absSeason / 4;
		}
		if (year != resolvedYear) {
			resolvedYear = year;
			for (int s = 0; s < 4; s++)
				resolvedSeverity[s] = settings.severity[s] == 3 ? SimRand() % 3 : settings.severity[s];
		}
		state.severity = resolvedSeverity[state.season];
	}
	else {
		state.season = 0;
		state.severity = 1;
	}

	// the season turned before the spell ended: the weather after it drawn again, from the new season's
	// chain (else a season's first spell is the old season's; with the monsoon's long spells that was
	// half the wet season dry)
	if (nextWeatherSeason == -2)
		nextWeatherSeason = state.season;
	if (started && settings.seasons && climate.active() && !legacyWeather && nextWeather >= 0 && nextWeatherSeason != state.season) {
		float weights[WEATHER_COUNT];
		float P[WEATHER_COUNT][WEATHER_COUNT];
		const float total = climateChain(state.season, weights, P);
		nextWeather = total <= 0.0f ? -1 : ClimateDrawWeather(P[ClimateChainState(state.weather)], Rand01());
		nextWeatherSeason = state.season;
		if (trace)
			printf("ENVIRONMENT t=%.0f the season turned (%s): then %s\n", now, SeasonName(state.season), nextWeather >= 0 ? WeatherName(nextWeather) : "-");
	}
	// with a set stability (not random), a weather the new season doesn't have (snow into summer)
	// gives way at once
	float lo, hi;
	const bool outOfSeason = started && settings.seasons && settings.changeRange(lo, hi) && forceWeather < 0 && !weatherScripted(now)
		&& state.weather >= 0 && state.weather < WEATHER_COUNT && seasonWeight(state.season, state.weather) <= 0.0f;
	if (outOfSeason && trace)
		printf("ENVIRONMENT t=%.0f %s ends with the season (%s)\n", now, WeatherName(state.weather), SeasonName(state.season));
	// (a script's weather ended: forgotten, the weather goes on from it)
	if (scriptWeatherUntil >= 0.0f && now >= scriptWeatherUntil)
		scriptWeatherUntil = -1.0f, scriptWeatherKind = -1;
	if (scriptWindUntil >= 0.0f && now >= scriptWindUntil)
		scriptWindUntil = scriptWindFrom = scriptWindSpeed = -1.0f;
	if (scriptCloudsAboveUntil >= 0.0f && now >= scriptCloudsAboveUntil)
		scriptCloudsAboveUntil = -1.0f, scriptCloudsAbove = -1;
	if ((!started || now >= weatherEnds || outOfSeason) && !weatherScripted(now)) {
		if (settings.seasons)
			pickWeather(server, now);
		else {
			// (without seasons: clear, or the debug panel's weather)
			state.weather = forceWeather >= 0 && forceWeather < WEATHER_COUNT ? forceWeather : WEATHER_CLEAR;
			weatherEnds = 1e30f;
		}
	}

	// the temperature: the season's mean (a smooth curve through the seasons' middles) and the
	// weather's pull, eased towards (the day's mean); then the day's swing on it, straight from
	// the clock (DiurnalShape: coldest just before sunrise, warmest at 14:30), not eased: the
	// easing (up to 90 s) had damped and delayed it, with short days to almost nothing
	// (the moon by the game's own month, as the tides and the client's sky: the night's sight by it)
	const SunState sun = ComputeSun(state.dayFraction, state.yearFraction, settings.seasons, state.cloudCover, settings.moonAge(now), settings.latitude);
	{
		static const float means[4] = { 12.0f, 24.0f, 11.0f, -3.0f };
		const float scale = SEVERITY_SCALE[std::clamp(state.severity, 0, 2)];
		float target;
		if (climate.active()) {
			// the climate's season means through its seasons' middles, spread by the severity
			// around its year's mean
			float yearMean = 0.0f, total = 0.0f;
			for (int s = 0; s < 4; s++) {
				yearMean += climate.meanC[s] * climate.share[s];
				total += climate.share[s];
			}
			yearMean = total > 0.0f ? yearMean / total : 11.0f;
			target = ClimateCurve(climate.share, climate.anchor, state.yearFraction, climate.meanC);
			target = yearMean + (target - yearMean) * scale;
			target += WEATHER_TEMPERATURE[state.weather] * (WEATHER_TEMPERATURE[state.weather] > 0 ? scale : 1.0f);
			target += airMassOffset();
			target = std::min(target, climate.maxC);
		}
		else {
			const float x = state.yearFraction * 4.0f - 0.5f;
			const int i = (int)std::floor(x);
			const float f = x - i;
			const float a = means[(i % 4 + 4) % 4], b = means[((i + 1) % 4 + 4) % 4];
			target = a + (b - a) * (1.0f - dm::cos(PI * f)) * 0.5f;
			target = 11.0f + (target - 11.0f) * scale;
			target += WEATHER_TEMPERATURE[state.weather] * (WEATHER_TEMPERATURE[state.weather] > 0 ? scale : 1.0f);
			// no hotter than 40 degrees (a harsh summer's heatwave in the afternoon would reach 48):
			// the game's lands are temperate
			target = std::min(target, 40.0f);
		}
		temperatureTarget = target;
		// the day's swing (none without day and night: the season's temperature all day); its
		// size follows the clouds and the fog, which change gradually
		// in a heatwave the nights stay warm (the warm air mass and the heat stored in the ground
		// and the walls): the night's side of the swing cut to 40%, the day's kept; eased in and
		// out over two minutes, as the heatwave comes and goes
		{
			const float heat = state.weather == WEATHER_HEATWAVE ? 1.0f : 0.0f;
			heatNights = !started || snapTemperature ? heat : Approach(heatNights, heat, dt / 120.0f, dt / 120.0f);
		}
		float shape = DiurnalShape(state.dayFraction * 24.0f, sun.sunrise);
		if (shape < 0.0f)
			shape *= 1.0f - 0.6f * heatNights;
		const float swing = settings.dayNight
			? DiurnalAmplitude(state.yearFraction, settings.seasons, state.cloudCover, state.fog) * shape
			: 0.0f;
		// (at once also after the debug panel moved the clock or held a weather: a jump from
		// summer to winter was 29 degrees and its blizzard rain for a minute and a half)
		if (!started || snapTemperature)
			temperatureBase = target;
		else {
			// (a save from before the day's mean: its temperature had the swing in it)
			if (!baseKnown)
				temperatureBase = state.temperatureC - swing;
			// (quicker with short seasons: a twentieth of a season, 10 to 90 s)
			temperatureBase += (target - temperatureBase) * (1.0f - dm::exp(-dt / std::clamp(settings.seasonLengthS() / 20.0f, 10.0f, 90.0f)));
		}
		baseKnown = true;
		state.temperatureC = std::min(temperatureBase + swing, climate.active() ? climate.maxC : 40.0f);
	}
	snapTemperature = false;
	const float T = state.temperatureC;
	// with a climate, what falls follows the temperature through the spell (rain turning to sleet
	// and snow in the evening's cold, back to rain in the thaw), not a held or a script's weather
	if (climate.active() && settings.seasons && forceWeather < 0 && !weatherScripted(now) && !legacyWeather) {
		const int w = ClimatePrecipitation(state.weather, T, state.weather);
		if (w != state.weather) {
			if (trace)
				printf("ENVIRONMENT t=%.0f %s turns to %s (%.1f C)\n", now, WeatherName(state.weather), WeatherName(w), T);
			state.weather = w;
		}
	}

	// what is drawn: clouds, rain or snow (by the temperature), fog
	{
		const WeatherLook& look = WEATHER_LOOK[state.weather];
		// (snow and blizzards fall as snow whatever the temperature: a held weather may come
		// before the cold; sleet half and half)
		const float snowShare = state.weather == WEATHER_SNOW || state.weather == WEATHER_BLIZZARD ? 1.0f
			: state.weather == WEATHER_SLEET ? 0.5f
			: T < 0.5f ? 1.0f : T > 2.5f ? 0.0f : (2.5f - T) / 2.0f;
		const float step = started ? 0.05f : 1.0f;
		float cloud = look.cloud, precip = look.precip;
		if (state.weather == WEATHER_SHOWERS) {
			// the showers come and go: a shower every minute or two, sunny intervals between
			const uint32_t seed = (uint32_t)(int64_t)std::min(weatherEnds, 1e9f) * 2654435761u ^ 0x5407u;
			const float shower = std::clamp((WindNoise(now / 75.0f, seed) - 0.45f) / 0.2f, 0.0f, 1.0f);
			precip *= shower;
			cloud = 0.35f + 0.55f * shower;
		}
		state.cloudCover = Approach(state.cloudCover, cloud, step, step);
		state.rain = Approach(state.rain, precip * (1.0f - snowShare), step, step);
		state.snowfall = Approach(state.snowfall, precip * snowShare, step, step);
		const bool ownStrength = settings.kindsOfFog() && state.weather == WEATHER_FOG;
		state.fogKinds = settings.kindsOfFog();
		if (state.fogKinds)
			updateFogKinds(server, sun, dt);
		else
			state.clearFogKinds();
		state.fog = Approach(state.fog, ownStrength ? fogWeather() : look.fog, step * 0.5f, step * 0.5f);
	}

	// the ground and the water
	if (settings.seasons && dt > 0.0f) {
		float dry = std::max(0.0f, T + 5.0f) / 3000.0f * (0.5f + sun.daylight);
		if (state.weather == WEATHER_HEATWAVE || state.weather == WEATHER_DROUGHT)
			dry *= 3.0f;
		state.wetness += state.rain / 90.0f - dry;
		if (state.snowfall > 0.05f && T < 1.0f)
			state.snowCover += state.snowfall / 200.0f * (state.weather == WEATHER_BLIZZARD ? 2.0f : 1.0f);
		// (the thaw and the ice by the slower ground's and water's temperatures: the day's mean
		// with part of the swing; the snow still lies where it falls in the night's frost)
		const float Tm = meltTemperature(), Ti = iceTemperature();
		if (Tm > 1.0f) {
			const float melt = std::min(state.snowCover, (Tm - 1.0f) / 400.0f + state.rain / 150.0f);
			state.snowCover -= melt;
			state.wetness += melt * 0.5f;
		}
		state.ice += Ti < 0.0f ? -Ti / 500.0f : -(Ti / 250.0f + 0.002f);
		state.wetness = std::clamp(state.wetness, 0.0f, 1.0f);
		state.snowCover = std::clamp(state.snowCover, 0.0f, 1.0f);
		state.ice = std::clamp(state.ice, 0.0f, 1.0f);
		if (climate.active()) {
			// (the forest's floods rise and fall more slowly; the winter's snow for the melt)
			// (and the annual flood as fast as its curve goes, however short the year)
			const float rate = 0.5f + 0.5f * climate.floodDamp;
			const float annualStep = climate.annualRiseM > 0.0f
				? 1.2f * std::fabs(ClimateAnnualRise(climate, state.yearFraction + dt / (4.0f * settings.seasonLengthS())) - ClimateAnnualRise(climate, state.yearFraction))
				: 0.0f;
			state.waterRise = Approach(state.waterRise, waterTarget(), std::max(0.008f * rate, annualStep), std::max(0.004f * rate, annualStep));
			if (state.season == 3)
				winterSnow = std::max(winterSnow, state.snowCover);
			else if (state.season == 1)
				winterSnow = 0.0f;
		}
		else
			state.waterRise = Approach(state.waterRise, waterTarget(), 0.008f, 0.004f);
		// (test runs: held as forced, a flood's level at once)
		if (forceSnowCover >= 0.0f)
			state.snowCover = forceSnowCover;
		if (forceIce >= 0.0f)
			state.ice = forceIce;
		if (forceWaterRise > -999.0f && forceWaterRiseNow) {
			state.waterRise = forceWaterRise;
			forceWaterRiseNow = false;
		}
	}

	// sight and speed, in steps (each change restarts the moving units' walks)
	{
		// the night's sight by the moon: its lit part, how high it stands (none while it is down)
		// and how much of it the clouds let through; a moonless or overcast night 0.40 of the day's,
		// a clear full moon high up 0.70 (it had been 0.45 whatever the moon, the user's play test
		// 18 of 17.9, 2026-12-13: "Can we bind this to the moon phase and whether the moon is
		// visible in the sky?"). Fog, rain and snow below cut it further, as by day.
		const float moonSeen = sun.moonLight * (1.0f - 0.85f * state.cloudCover);
		const float night = settings.dayNight ? sun.daylight + (1.0f - sun.daylight) * (0.40f + 0.30f * moonSeen) : 1.0f;
		const float weather = (1.0f - (state.fogKinds ? FOG_KINDS_SIGHT : 0.5f) * state.fog) * (1.0f - 0.2f * state.rain) * (1.0f - 0.35f * state.snowfall);
		if (state.fogKinds)
			state.sightClear = night * (1.0f - 0.2f * state.rain) * (1.0f - 0.35f * state.snowfall);
		state.sightFactor = std::clamp(Quantize(night * weather, 0.05f), LeastSight(state.fogKinds, state.fog), 1.0f);
		state.speedFactor = std::clamp(Quantize(1.0f - 0.25f * state.wetness - 0.35f * state.snowCover, 0.05f), 0.55f, 1.0f);
	}

	started = true;
	if (settings.seasons && dt > 0.0f) {
		if (state.weather == WEATHER_THUNDERSTORM && now >= nextLightning)
			strikeLightning(server);
		applyExposure(server);
		applyFloods(server);
		// (after the floods' ice: frozen or thawed now)
		if (settings.breakingIce || !holes.empty() || !iceSwimmers.empty())
			updateIceHoles(server);
		applyCurrents(server);
		if (forceFireAt >= 0.0f && now >= forceFireAt) {
			forceFireAt = -1.0f;
			fireLanded(server, Vector3(forceFireX, 0, forceFireZ), true);
		}
		if (forceLightningAt >= 0.0f && now >= forceLightningAt) {
			forceLightningAt = -1.0f;
			const Vector3 near(forceLightningX, 0, forceLightningZ);
			strikeLightning(server, &near);
		}
		updateFires(server);
		updateBuildingFires(server);
	}
	// the peasants' lodging at night and in winter
	if (dt > 0.0f) {
		static const bool traceLodging = getenv("WKB_TRACE_LODGING") != nullptr;
		lodging.trace = trace || traceLodging;
		lodging.update(server, settings, state, sun.daylight);
	}

	server.nightSight.factor = state.sightFactor;
	FogToSight(server.nightSight, state, server.terrain);
	if (server.nightSight.active())
		server.nightSight.rebuild(&server);
	else
		server.nightSight.lit.clear(), server.nightSight.width = server.nightSight.height = 0;
	send(server);
}

void ServerEnvironment::send(Server& server, NetLink* only)
{
	NetPacketWriter msg(NETCLIMSG_ENVIRONMENT);
	// (4: the kinds of fog, their values at the end; without them the message is as it was)
	msg.writeUint8((uint8_t)((settings.dayNight ? 1 : 0) | (settings.seasons ? 2 : 0) | (settings.kindsOfFog() ? 4 : 0)));
	msg.writeUint16((uint16_t)settings.dayLengthMin);
	msg.writeUint8((uint8_t)settings.startHour);
	msg.writeUint16((uint16_t)settings.seasonLengthMin);
	msg.writeUint8((uint8_t)settings.startSeason);
	msg.writeUint8((uint8_t)settings.tempScale);
	// the debug panel's (F9): the clock's shifts, the weather held (255: none), the severities
	msg.writeFloat(settings.dayShift);
	msg.writeFloat(settings.yearShift);
	msg.writeUint8(forceWeather >= 0 ? (uint8_t)forceWeather : 255);
	for (int s = 0; s < 4; s++)
		msg.writeUint8((uint8_t)settings.severity[s]);
	msg.writeUint8((uint8_t)settings.skyWeather);
	msg.writeUint8((uint8_t)settings.skyCover);
	// how often the weather changes, and when it does next (the debug panel's)
	msg.writeUint8((uint8_t)settings.weatherStability);
	msg.writeUint8((uint8_t)settings.weatherMinChange);
	msg.writeUint8((uint8_t)settings.weatherMaxChange);
	msg.writeUint16((uint16_t)settings.weatherTypes);
	msg.writeFloat(weatherEnds);
	// the moon's phase (every client draws the same one)
	msg.writeUint8((uint8_t)settings.moonPhase);
	msg.writeFloat(settings.moonStart);
	msg.writeFloat(settings.latitude);
	// the lobby's Clear Fog Of War (on: the clients show everything, no fog of war)
	msg.writeUint8(Server::clearFogOfWar ? 1 : 0);
	msg.writeUint8(settings.weatherCover < 0 ? 255 : (uint8_t)settings.weatherCover);
	msg.writeUint8(settings.weatherBanks < 0 ? 255 : (uint8_t)settings.weatherBanks);
	msg.writeUint16(settings.weatherBase < 0 ? 65535 : (uint16_t)settings.weatherBase);
	msg.writeUint8(settings.weatherGrowth < 0 ? 255 : (uint8_t)settings.weatherGrowth);
	// the weather after this spell (255: not known; a held weather comes again), for the veils ahead of
	// it, and how much of them the debug panel holds (255: by the weather)
	msg.writeUint8(forceWeather >= 0 && forceWeather < WEATHER_COUNT ? (uint8_t)forceWeather : weatherScripted(server.timeManager.currentTime) || nextWeather < 0 ? 255 : (uint8_t)nextWeather);
	msg.writeUint8(settings.weatherVeils < 0 ? 255 : (uint8_t)settings.weatherVeils);
	msg.writeUint8(scriptCloudsAbove < 0 ? 255 : (uint8_t)scriptCloudsAbove); // (a script's clouds from above)
	// the climate's calendar (classic: 0 and the even year)
	msg.writeUint8((uint8_t)settings.climateClass);
	for (int s = 0; s < 4; s++)
		msg.writeFloat(settings.seasonShare[s]);
	msg.writeFloat(settings.seasonAnchor);
	state.write(msg);
	if (settings.kindsOfFog())
		state.writeFogKinds(msg, settings);
	if (only)
		only->send(msg);
	else
		for (NetLink* link : server.clientLinks)
			link->send(msg);
	sendCharred(server, only);
	sendFireShares(server, only);
	sendWind(server, only);
	sendSheltered(server, only);
	if (only && tidesOn())
		sendTide(server, only);
	// (a client joining: the holes in the ice; the others get them as they change)
	if (only && !holes.empty())
		sendIceHoles(server, only);
}

// the shelters' sleepers (NETCLIMSG_SHELTERED): all of them when they changed, in parts of 40
void ServerEnvironment::sendSheltered(Server& server, NetLink* only)
{
	const std::map<uint32_t, uint16_t> now = lodging.sheltered();
	const uint8_t why = now.empty() ? 0 : lodging.why();
	if (!only) {
		if (now == shelteredSent && why == shelteredWhySent)
			return;
		shelteredSent = now;
		shelteredWhySent = why;
	}
	auto it = now.begin();
	// (until a part of fewer than 40: the clients take the list then)
	bool first = true;
	size_t n = 40;
	while (n == 40) {
		NetPacketWriter msg(NETCLIMSG_SHELTERED);
		msg.writeUint8((uint8_t)(why | (first ? 128 : 0)));
		n = std::min<size_t>(std::distance(it, now.end()), 40);
		msg.writeUint8((uint8_t)n);
		for (size_t i = 0; i < n; i++, ++it) {
			msg.writeUint32(it->first);
			msg.writeUint16(it->second);
		}
		if (only)
			only->send(msg);
		else
			for (NetLink* link : server.clientLinks)
				link->send(msg);
		first = false;
	}
}

// the charred trees (NETCLIMSG_CHARRED_TREES): the new ones, or all of them to a client joining,
// 60 to a packet
void ServerEnvironment::sendCharred(Server& server, NetLink* only)
{
	size_t from = only ? 0 : charredSent;
	if (!only)
		charredSent = charredOrder.size();
	bool reset = only != nullptr;
	if (from >= charredOrder.size() && !reset)
		return;
	// (the packet's first byte: 1 all of them anew, 2 more of those or a saved game's, burned
	// before; 0 new ones, burning now: the clients draw those burning, Client::treeBurnStart)
	do {
		size_t n = std::min<size_t>(charredOrder.size() - from, 60);
		const bool old = only || from < charredOld;
		if (!only && from < charredOld)
			n = std::min(n, charredOld - from);
		NetPacketWriter msg(NETCLIMSG_CHARRED_TREES);
		msg.writeUint8(reset ? 1 : old ? 2 : 0);
		msg.writeUint8((uint8_t)n);
		for (size_t i = 0; i < n; i++)
			msg.writeUint32(charredOrder[from + i]);
		if (only)
			only->send(msg);
		else
			for (NetLink* link : server.clientLinks)
				link->send(msg);
		from += n;
		reset = false;
	} while (from < charredOrder.size());
}

std::string ServerEnvironment::saveText() const
{
	std::ostringstream o;
	o.precision(9);
	o << settings.text();
	o << "state " << state.time << ' ' << state.season << ' ' << state.severity << ' ' << state.weather << ' ' << state.temperatureC << ' '
		<< state.cloudCover << ' ' << state.rain << ' ' << state.snowfall << ' ' << state.fog << ' ' << state.wetness << ' ' << state.snowCover << ' '
		<< state.ice << ' ' << state.waterRise << ' ' << state.sightFactor << ' ' << state.speedFactor << ' ' << state.lightningCount << '\n';
	for (const Wildfire& f : fires)
		o << "fire " << f.pos.x << ' ' << f.pos.y << ' ' << f.pos.z << ' ' << f.born << ' ' << f.life << ' ' << f.visual.objid << ' ' << f.gen << ' ' << f.trees << '\n';
	if (!burnt.empty()) {
		o << "burnt";
		for (int t : burnt)
			o << ' ' << t;
		o << '\n';
	}
	if (!charred.empty()) {
		o << "charred";
		for (uint32_t id : charredOrder)
			o << ' ' << id;
		o << '\n';
	}
	o << "temperature " << temperatureBase << ' ' << heatNights << '\n';
	if (windOn())
		o << "wind " << wind.dirX << ' ' << wind.dirZ << ' ' << wind.speed << ' ' << wind.gustiness << ' ' << nextWindUpdate << '\n';
	o << "timers " << nextUpdate << ' ' << weatherEnds << ' ' << nextLightning << ' ' << resolvedYear << ' ' << resolvedSeverity[0] << ' '
		<< resolvedSeverity[1] << ' ' << resolvedSeverity[2] << ' ' << resolvedSeverity[3] << ' ' << (int)started << '\n';
	if (nextWeather >= 0)
		o << "nextweather " << nextWeather << ' ' << nextWeatherSeason << '\n';
	for (const auto& [id, e] : exposure)
		o << "exposure " << id << ' ' << e.cold << ' ' << e.heat << '\n';
	// the shelters as the last update found them, in its order, and the day and the year it was for:
	// the AI (AIWeather.cpp, on a timer of its own) asks for them between the updates. Without them a
	// loaded game's AI sent nobody out of the heat and foresaw no flood until its first update, up to
	// a second on (test_monsoon, now and then). A save from before them: as it was then
	for (const ShelterSpot& s : shelters)
		o << "shelter " << s.player << ' ' << s.pos.x << ' ' << s.pos.y << ' ' << s.pos.z << '\n';
	if (started)
		o << "fractions " << state.dayFraction << ' ' << state.yearFraction << '\n';
	// the weather on burning buildings (a save from before it: none, burning as the game set has it)
	for (const auto& [id, r] : roofs)
		o << "roof " << id << ' ' << r.peak << ' ' << r.melt << ' ' << r.share << '\n';
	if (snowProofed)
		o << "snowproofed 1\n";
	// the kinds of fog (a save from before them, or a game without: none)
	if (settings.kindsOfFog()) {
		o << "fogkinds " << state.morningFog << ' ' << state.seaFog << ' ' << state.seaReach << ' ' << state.hillFog << ' ' << state.cloudBase << ' '
			<< state.fogDepth << ' ' << state.sightClear << ' ' << fogSpellEnds;
		for (float d : fogSpellDraw)
			o << ' ' << d;
		o << ' ' << fogMorningDay << ' ' << fogMorningDraw << '\n';
	}
	// the units the river currents carry (a save from before them: none)
	for (const auto& [id, s] : swimmers)
		o << "swim " << id << ' ' << (int)s.pathing << ' ' << s.node.x << ' ' << s.node.y << ' ' << s.node.z << ' '
			<< s.leg.x << ' ' << s.leg.y << ' ' << s.leg.z << '\n';
	// the holes artillery broke in the ice and who swims in them (a save from before them: none)
	for (const IceHole& h : holes)
		o << "icehole " << h.x << ' ' << h.z << ' ' << h.radius << ' ' << h.widest << ' ' << h.shooter << ' ' << h.born << '\n';
	if (!iceSwimmers.empty()) {
		o << "iceswim";
		for (uint32_t id : iceSwimmers)
			o << ' ' << id;
		o << '\n';
	}
	// the climate worked out when the game started (a save from before it, or a classic game: none)
	if (climateKnown && climate.active()) {
		o << "climate " << climate.toText() << '\n';
		o << "climatestate " << winterSnow << '\n';
		if (!fertileUntil.empty() && gridW > 0) {
			o << "fertile " << gridW << ' ' << gridH;
			for (size_t i = 0; i < fertileUntil.size(); i++)
				if (fertileUntil[i] > state.time)
					o << ' ' << i << ' ' << fertileUntil[i];
			o << '\n';
		}
	}
	// a front's turn of the wind, the scripts' weather and wind (a save from before them: none)
	if (frontAt >= 0.0f)
		o << "front " << frontAt << ' ' << frontVeer << ' ' << frontGust << ' ' << frontGusty << '\n';
	if (spellFrom >= 0.0f)
		o << "spellwind " << spellFrom << '\n';
	if (scriptWeatherUntil >= 0.0f || scriptWindUntil >= 0.0f)
		o << "scripted " << scriptWeatherKind << ' ' << scriptWeatherUntil << ' ' << scriptWindFrom << ' ' << scriptWindSpeed << ' ' << scriptWindUntil << '\n';
	if (scriptCloudsAboveUntil >= 0.0f)
		o << "scriptedview " << scriptCloudsAbove << ' ' << scriptCloudsAboveUntil << '\n';
	// the tide's swimmers and the boats aground (a save from before the tides: none)
	if (!tideSwimmers.empty()) {
		o << "tideswim";
		for (uint32_t id : tideSwimmers)
			o << ' ' << id;
		o << '\n';
	}
	if (!aground.empty()) {
		o << "aground";
		for (uint32_t id : aground)
			o << ' ' << id;
		o << '\n';
	}
	// what is on the terrain and with the path finding (restoreOnTerrain)
	// (one just read and not on a terrain yet: as it was read)
	if (started || tidesPrepared || restore.there)
		o << "onterrain " << (int)(floodPrepared || restore.floods) << ' ' << (int)(currentsPrepared || restore.currents) << ' ' << nextTideUpdate << ' '
			<< (tidesPrepared ? tideAt : restore.tideAt) << ' ' << pathCostAt << '\n';
	if (Server::instance)
		o << lodging.saveText(*Server::instance);
	return o.str();
}

void ServerEnvironment::loadText(const std::string& text)
{
	reset();
	baseKnown = false; // (until a "temperature" line: a save from before the day's mean)
	std::istringstream in(text);
	std::string line;
	while (std::getline(in, line)) {
		std::istringstream l(line);
		const size_t eq = line.find('=');
		if (eq != std::string::npos) {
			settings.apply(line.substr(0, eq), (float)atof(line.c_str() + eq + 1));
			continue;
		}
		std::string tag;
		l >> tag;
		if (tag == "state")
			l >> state.time >> state.season >> state.severity >> state.weather >> state.temperatureC >> state.cloudCover >> state.rain >> state.snowfall
				>> state.fog >> state.wetness >> state.snowCover >> state.ice >> state.waterRise >> state.sightFactor >> state.speedFactor >> state.lightningCount;
		else if (tag == "temperature") {
			l >> temperatureBase;
			if (!(l >> heatNights)) // (none before the warm nights)
				heatNights = state.weather == WEATHER_HEATWAVE ? 1.0f : 0.0f;
			baseKnown = true;
		}
		else if (tag == "timers") {
			int s = 0;
			l >> nextUpdate >> weatherEnds >> nextLightning >> resolvedYear >> resolvedSeverity[0] >> resolvedSeverity[1] >> resolvedSeverity[2] >> resolvedSeverity[3] >> s;
			started = s != 0;
		}
		else if (tag == "nextweather") {
			if (!(l >> nextWeather) || nextWeather >= WEATHER_COUNT)
				nextWeather = -1;
			// (the season it was drawn for; a save without it, from before 2026-12-31: taken as drawn
			// for the season the game is loaded in, -2 until the first update knows that one, so the
			// loaded game draws no number the saved one would not have drawn)
			if (!(l >> nextWeatherSeason))
				nextWeatherSeason = -2;
		}
		else if (tag == "wind")
			l >> wind.dirX >> wind.dirZ >> wind.speed >> wind.gustiness >> nextWindUpdate;
		else if (tag == "fire") {
			Wildfire f;
			uint32_t id = 0;
			l >> f.pos.x >> f.pos.y >> f.pos.z >> f.born >> f.life >> id >> f.gen;
			f.visual = id;
			if (!(l >> f.trees)) // (a save from before it)
				f.trees = 0.0f;
			fires.push_back(f);
		}
		else if (tag == "burnt") {
			int t;
			while (l >> t)
				burnt.insert(t);
		}
		else if (tag == "charred") {
			uint32_t id;
			while (l >> id)
				if (charred.insert(id).second)
					charredOrder.push_back(id);
			charredOld = charredOrder.size();
		}
		else if (tag == "exposure") {
			uint32_t id = 0;
			Exposure e;
			l >> id >> e.cold >> e.heat;
			exposure[id] = e;
		}
		else if (tag == "shelter") {
			ShelterSpot s{};
			if (l >> s.player >> s.pos.x >> s.pos.y >> s.pos.z)
				shelters.push_back(s);
		}
		else if (tag == "fractions")
			l >> state.dayFraction >> state.yearFraction;
		else if (tag == "roof") {
			uint32_t id = 0;
			Roof r;
			l >> id >> r.peak >> r.melt >> r.share;
			roofs[id] = r;
		}
		else if (tag == "snowproofed")
			snowProofed = true;
		else if (tag == "fogkinds") {
			l >> state.morningFog >> state.seaFog >> state.seaReach >> state.hillFog >> state.cloudBase >> state.fogDepth >> state.sightClear >> fogSpellEnds;
			for (float& d : fogSpellDraw)
				l >> d;
			l >> fogMorningDay >> fogMorningDraw;
			state.fogKinds = true;
		}
		else if (tag == "swim") {
			uint32_t id = 0;
			int pathing = 0;
			Swimmer s;
			l >> id >> pathing >> s.node.x >> s.node.y >> s.node.z >> s.leg.x >> s.leg.y >> s.leg.z;
			s.pathing = pathing != 0;
			swimmers[id] = s;
		}
		else if (tag == "icehole") {
			IceHole h;
			l >> h.x >> h.z >> h.radius >> h.widest >> h.shooter >> h.born;
			holes.push_back(h);
			holesOnTerrain = holesSent = false; // (restoreOnTerrain, or the next update)
		}
		else if (tag == "iceswim") {
			uint32_t id;
			while (l >> id)
				iceSwimmers.insert(id);
		}
		else if (tag == "tideswim" || tag == "aground") {
			uint32_t id;
			while (l >> id)
				(tag == "aground" ? aground : tideSwimmers).insert(id);
		}
		else if (tag == "lodging" || tag == "lodger" || tag == "farmers")
			lodging.loadLine(tag, line);
		else if (tag == "climate") {
			std::string rest;
			std::getline(l, rest);
			if (climate.fromText(rest)) {
				climateKnown = true;
				settings.climateClass = climate.cls;
				for (int s = 0; s < 4; s++)
					settings.seasonShare[s] = climate.share[s];
				settings.seasonAnchor = climate.anchor;
			}
		}
		else if (tag == "climatestate")
			l >> winterSnow;
		else if (tag == "front")
			l >> frontAt >> frontVeer >> frontGust >> frontGusty;
		else if (tag == "spellwind")
			l >> spellFrom;
		else if (tag == "onterrain") {
			int floods = 0, currents = 0;
			if (l >> floods >> currents >> nextTideUpdate >> restore.tideAt >> pathCostAt) {
				restore.there = true;
				restore.floods = floods != 0;
				restore.currents = currents != 0;
			}
		}
		else if (tag == "scriptedview")
			l >> scriptCloudsAbove >> scriptCloudsAboveUntil;
		else if (tag == "scripted")
			l >> scriptWeatherKind >> scriptWeatherUntil >> scriptWindFrom >> scriptWindSpeed >> scriptWindUntil;

		else if (tag == "fertile") {
			int w = 0, h = 0;
			l >> w >> h;
			if (w > 0 && h > 0 && w * h < (1 << 26)) {
				fertileUntil.assign((size_t)w * h, -1.0f);
				size_t i;
				float until;
				while (l >> i >> until)
					if (i < fertileUntil.size())
						fertileUntil[i] = until;
			}
		}
	}
	// (a game that had started without a climate line: classic, as it was saved)
	if (started)
		climateKnown = true;
}

void ServerEnvironment::debugAt(Server& server, const std::string& name, const Vector3& at)
{
	if (!server.terrain)
		return;
	const float now = server.timeManager.currentTime;
	if (name == "fire" || name == "bigFire") {
		// rings of patches round the place (igniteAt keeps them 4 m apart and off what can't burn)
		int lit = igniteAt(server, at, 60.0f) ? 1 : 0;
		const int rings = name == "bigFire" ? 3 : 1;
		for (int r = 1; r <= rings; r++) {
			const int n = 4 + 5 * (r - 1);
			for (int i = 0; i < n; i++) {
				const float a = 6.2831853f * (i + 0.5f * (r & 1)) / n, d = 6.0f * r;
				lit += igniteAt(server, at + Vector3(dm::cos(a) * d, 0, dm::sin(a) * d), 50.0f + 10.0f * r) ? 1 : 0;
			}
		}
		if (lit)
			stats.wildfires++;
		printf("ENVIRONMENT debug t=%.0f: %s at (%.0f, %.0f): %d patches alight%s\n", now, name.c_str(), at.x, at.z, lit,
			lit ? "" : fires.size() >= MAX_FIRE_PATCHES ? " (100 patches burn already: the most there can be)" : " (nothing there burns, or burnt already)");
	}
	else if (name == "lightning") {
		// the strike seen there (the clients flash and hear it when the count changes), nothing hit
		state.lightningCount++;
		state.lightningPos = Vector3(at.x, server.terrain->getHeight(at.x, at.z), at.z);
		stats.lightningGround++;
		printf("ENVIRONMENT debug t=%.0f: lightning at (%.0f, %.0f)\n", now, at.x, at.z);
		send(server);
	}
}

void ServerEnvironment::debugSet(Server& server, const std::string& name, float value)
{
	const float now = server.timeManager.currentTime;
	auto frac = [](float x) { return x - std::floor(x); };
	// a jump of the clock before the game's first update (a save without day and night or the
	// seasons, switched on in the same batch): the clock put at its start first, as that update
	// would, so the jump is measured from the clock the game goes on with, not moved again after
	if (!started && (name == "sunrise" || name == "sunset" || name == "hour" || name == "season"))
		startClock(now);
	if (name == "sunrise" || name == "sunset") {
		// hours after this season's sunrise or sunset (before it when negative): test runs reach
		// dawn and dusk on any day of the year, where a fixed hour can land in the night
		const SunState sun = ComputeSun(EnvDayFraction(settings, now), EnvYearFraction(settings, now), settings.seasons, state.cloudCover, 0.5f, settings.latitude);
		const float h = (name == "sunrise" ? sun.sunrise : sun.sunset) + value;
		printf("ENVIRONMENT debug t=%.0f: %s %+g h (sunrise %.2f, sunset %.2f)\n", now, name.c_str(), value, sun.sunrise, sun.sunset);
		debugSet(server, "hour", h - 24.0f * std::floor(h / 24.0f));
		return;
	}
	if (name == "hour") {
		// the shift that puts the clock at that hour now
		const float current = frac(settings.startHour / 24.0f + settings.dayShift + now / settings.dayLengthS());
		settings.dayShift = frac(settings.dayShift + std::clamp(value, 0.0f, 24.0f) / 24.0f - current);
	}
	else if (name == "season" && settings.unevenSeasons()) {
		// (the climate's calendar: the season's start, and on into it by the fraction)
		const int s = std::clamp((int)value, 0, 3);
		const float target = ClimateSeasonStart(settings.seasonShare, settings.seasonAnchor, s) + (value - s) * settings.seasonShare[s];
		settings.yearShift = frac(settings.yearShift + target - EnvYearFraction(settings, now));
	}
	else if (name == "season") {
		const float current = frac(settings.startSeason * 0.25f + settings.yearShift + now / (4.0f * settings.seasonLengthS()));
		settings.yearShift = frac(settings.yearShift + std::clamp(value, 0.0f, 4.0f) / 4.0f - current);
	}
	else if (name == "weather") {
		forceWeather = value >= 0.0f && value < WEATHER_COUNT ? (int)value : -1;
		weatherEnds = 0.0f; // chosen again at the next update: the held one, or a new one
	}
	else if (name == "weatherNext") // (the debug panel's: the weather after this spell; below 0 drawn when it ends)
		nextWeather = value >= 0.0f && value < WEATHER_COUNT ? ClimateChainState((int)value) : -1, nextWeatherSeason = state.season;
	else if (name == "waterRise") { // (shots and tests: the rivers' level set at once, metres; below -999 back to the weather's)
		forceWaterRise = value;
		forceWaterRiseNow = value > -999.0f;
	}
	else if (name == "ice") // (shots and tests: the ice held, 0 to 1; below 0 back to the weather's)
		forceIce = value;
	else if (name == "snowCover") // (and the snow on the ground)
		forceSnowCover = value;
	else if (!settings.apply(name, value))
		return;
	// a season's severity set (the F9 panel): this year's too, not only from the next year on.
	// The year's severities are resolved once when it begins (update), so the winter set harsh
	// stayed gentle until the next year (the user's play test of 3 Player Fallen City, item 14:
	// "I set winter harsh in the F9 panel - it says gentle in the status display"). Random keeps
	// this year's draw (no SimRand here).
	static const char* SEVERITY_NAMES[4] = { "weatherSpring", "weatherSummer", "weatherAutumn", "weatherWinter" };
	for (int s = 0; s < 4; s++)
		if (name == SEVERITY_NAMES[s] && settings.severity[s] != 3)
			resolvedSeverity[s] = settings.severity[s];
	printf("ENVIRONMENT debug t=%.0f: %s = %g\n", now, name.c_str(), value);
	// the tides: their map again for a new range and the settings to the clients at once (also
	// while paused: the debug panel's switch and range show what the server has); any other
	// change: their clock and moon to the clients
	nextTideUpdate = -1.0f;
	if (name.compare(0, 4, "tide") == 0) {
		tidesPrepared = false;
		tideSent = false;
		if (tidesOn())
			updateTides(server);
		else {
			if (server.terrain && server.terrain->tide) {
				server.terrain->tide.reset();
				server.terrain->revision++;
			}
			sendTideOff(server);
		}
	}
	else if (tidesOn())
		sendTide(server);
	if (!enabled()) {
		// all off: the map's own look, open water, full sight
		if (server.terrain && server.terrain->waterFrozen) {
			server.terrain->waterFrozen = false;
			server.terrain->revision++;
		}
		server.nightSight = NightSight();
		send(server);
		return;
	}
	nextUpdate = now; // worked out at the next step, and sent
	if (name == "hour" || name == "season" || name == "weather")
		snapTemperature = true;
	if (name == "hour" || name == "season" || name.compare(0, 3, "fog") == 0)
		snapFog = true; // (the kinds of fog at once as the clock or the panel has them)
	send(server);
}
