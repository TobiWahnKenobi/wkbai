// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "NNSearch.h"
#include <algorithm>
#include <cmath>
#include "server.h"
#include "client.h"
#include "terrain.h"
#include <cassert>

// tiles and objects the searches went through (the simulation profile, "profileSim")
uint64_t g_nnTiles = 0, g_nnObjects = 0;

void NNSearch::start(CommonGameState* server, const Vector3 &center, float radius)
{
	this->gameState = server;
	auto area = gameState->terrain->getNumPlayableTiles();
	tx = tz = it = 0;
	// a NaN place or radius (a script's, a mod's Lua AI): nothing found. Else clamped to a million
	// metres first: NaN or a huge number cast to int differs between x86 and ARM, and the sums
	// below overflowed, then read tiles outside the map (ai.enemiesNear(0/0, 0, 100) crashed)
	if (std::isnan(center.x) || std::isnan(center.z) || std::isnan(radius) || area.first <= 0 || area.second <= 0) {
		minX = maxX = minZ = 0;
		maxZ = -1;
		return;
	}
	auto big = [](float v) { return std::clamp(v, -1e6f, 1e6f); };
	int tileradius = static_cast<int>(big(radius) / 5.0f + 1.5f);
	int ctx = static_cast<int>(big(center.x) / 5.0f), ctz = static_cast<int>(big(center.z) / 5.0f);
	minX = ctx - tileradius; minZ = ctz - tileradius;
	maxX = ctx + tileradius; maxZ = ctz + tileradius;
	auto clamp = [](int &x, int lim) {if (x < 0) x = 0; else if (x >= lim) x = lim - 1; };
	clamp(minX, area.first); clamp(maxX, area.first); clamp(minZ, area.second), clamp(maxZ, area.second);
	tx = minX; tz = minZ; it = 0;
}

CommonGameObject* NNSearch::next()
{
	while (true) {
		if (tz > maxZ) // (an empty search)
			return nullptr;
		const auto& vec = gameState->tiles[tz * gameState->terrain->getNumPlayableTiles().first + tx].objList;
		if ((size_t)it < vec.size()) {
			g_nnObjects++;
			CommonGameObject* obj = vec[it++].getFrom(gameState);
			if (obj)
				return obj;
			else
				continue;
		}

		g_nnTiles++;
		tx += 1;
		if (tx > maxX) { tz += 1; tx = minX; }
		if (tz > maxZ) return nullptr;
		it = 0;
	}
}
