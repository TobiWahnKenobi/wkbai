// wkbai - a region of the map in playable metres (x east, z north from the south-west corner), as
// map authoring names one (the live author.* ops, the scatter rules' "area"):
//   "circle": { "at": [x, z], "radius": r }      "rect": [x0, z0, x1, z1]
//   "polygon": [[x, z], ...]                     "line": [[x, z], ...] with "width"
// with "falloff" (metres of soft edge inside it).
// Licensed under the GNU General Public License 3
#pragma once

#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

// a region of the map: how far inside it a point is (metres; negative: outside)
struct MapRegion {
	enum Kind { NONE, CIRCLE, RECT, POLYGON, LINE } kind = NONE;
	float cx = 0, cz = 0, r = 0;
	float x0 = 0, z0 = 0, x1 = 0, z1 = 0;
	std::vector<std::pair<float, float>> pts;
	float width = 10;
	float falloff = 0;
	bool read(const nlohmann::json& req, std::string& error)
	{
		auto pt = [](const nlohmann::json& p, float& x, float& z) {
			if (!p.is_array() || p.size() != 2 || !p[0].is_number() || !p[1].is_number()) return false;
			x = p[0].get<float>(), z = p[1].get<float>();
			return true;
		};
		if (req.contains("circle")) {
			const nlohmann::json& c = req["circle"];
			if (!c.is_object() || !pt(c.value("at", nlohmann::json()), cx, cz) || !c.value("radius", nlohmann::json()).is_number()) { error = "circle: { \"at\": [x, z], \"radius\": r }"; return false; }
			r = c["radius"].get<float>();
			kind = CIRCLE;
		}
		else if (req.contains("rect")) {
			const nlohmann::json& c = req["rect"];
			if (!c.is_array() || c.size() != 4) { error = "rect: [x0, z0, x1, z1]"; return false; }
			x0 = std::min(c[0].get<float>(), c[2].get<float>()), x1 = std::max(c[0].get<float>(), c[2].get<float>());
			z0 = std::min(c[1].get<float>(), c[3].get<float>()), z1 = std::max(c[1].get<float>(), c[3].get<float>());
			kind = RECT;
		}
		else if (req.contains("polygon") || req.contains("line")) {
			const bool line = req.contains("line");
			const nlohmann::json& c = req[line ? "line" : "polygon"];
			if (!c.is_array() || c.size() < (line ? 2u : 3u)) { error = line ? "line: [[x, z], [x, z], ...]" : "polygon: three points or more"; return false; }
			for (const nlohmann::json& p : c) {
				float x, z;
				if (!pt(p, x, z)) { error = "a point is [x, z]"; return false; }
				pts.push_back({ x, z });
			}
			width = req.value("width", 10.0f);
			kind = line ? LINE : POLYGON;
		}
		else { error = "a region: circle, rect, polygon or line"; return false; }
		falloff = req.value("falloff", -1.0f);
		if (falloff < 0)
			falloff = kind == CIRCLE ? r * 0.35f : kind == LINE ? width * 0.4f : 5.0f;
		return true;
	}
	static float segDist(float px, float pz, float ax, float az, float bx, float bz, float* tOut = nullptr)
	{
		const float dx = bx - ax, dz = bz - az, l2 = dx * dx + dz * dz;
		const float t = l2 > 0 ? std::clamp(((px - ax) * dx + (pz - az) * dz) / l2, 0.0f, 1.0f) : 0.0f;
		if (tOut) *tOut = t;
		return std::hypot(px - ax - t * dx, pz - az - t * dz);
	}
	float inside(float x, float z) const
	{
		switch (kind) {
		case CIRCLE: return r - std::hypot(x - cx, z - cz);
		case RECT: return std::min({ x - x0, x1 - x, z - z0, z1 - z });
		case LINE: {
			float d = 1e30f;
			for (size_t i = 1; i < pts.size(); i++) d = std::min(d, segDist(x, z, pts[i - 1].first, pts[i - 1].second, pts[i].first, pts[i].second));
			return width / 2 - d;
		}
		case POLYGON: {
			bool in = false;
			float d = 1e30f;
			for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
				const auto& a = pts[i]; const auto& b = pts[j];
				if ((a.second > z) != (b.second > z) && x < (b.first - a.first) * (z - a.second) / (b.second - a.second) + a.first) in = !in;
				d = std::min(d, segDist(x, z, a.first, a.second, b.first, b.second));
			}
			return in ? d : -d;
		}
		default: return -1;
		}
	}
	// 0 outside, 1 deeper inside than the falloff, smooth between
	float weight(float x, float z) const
	{
		const float d = inside(x, z);
		if (d <= 0) return 0;
		if (falloff <= 0 || d >= falloff) return 1;
		const float t = d / falloff;
		return t * t * (3 - 2 * t);
	}
	void bounds(float& bx0, float& bz0, float& bx1, float& bz1) const
	{
		switch (kind) {
		case CIRCLE: bx0 = cx - r, bz0 = cz - r, bx1 = cx + r, bz1 = cz + r; break;
		case RECT: bx0 = x0, bz0 = z0, bx1 = x1, bz1 = z1; break;
		default: {
			bx0 = bz0 = 1e30f, bx1 = bz1 = -1e30f;
			for (auto& [x, z] : pts) bx0 = std::min(bx0, x), bz0 = std::min(bz0, z), bx1 = std::max(bx1, x), bz1 = std::max(bz1, z);
			const float m = kind == LINE ? width / 2 : 0;
			bx0 -= m, bz0 -= m, bx1 += m, bz1 += m;
		}
		}
	}
};
