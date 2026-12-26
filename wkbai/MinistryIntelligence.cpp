// wkbai - the ministry AI's Intelligence: the picture of the others, from what was seen, and the
// threat map (Ministries.h, the RE repo's docs/engine/ministry-intelligence.md)
//
// - Seen: an enemy object within the sight of one of the player's characters or buildings (their
//   Actual Sight Range, in 5 m tiles as the fog of war's), on a grid of 10 m cells. "aiVision": 1
//   sees everything (a difficulty setting); 0, the default, only what was seen.
// - Remembered: buildings until their place is seen again without them; characters for 3 minutes.
// - The threat map from the sightings as they were at the last think, worked out on a worker
//   thread meanwhile and taken at this think: the same map whatever the threads' speed.

#include "MinistryDepartments.h"
#include "Naval.h"
#include "util/DetMath.h"
#include "AIUtil.h"
#include "server.h"
#include "terrain.h"
#include "gameset/gameset.h"
#include "settings.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <future>
#include <set>

namespace Ministry {

float Picture::threatAt(float x, float z) const
{
	if (threat.empty())
		return 0.0f;
	const int cx = (int)std::floor(x / CELL), cz = (int)std::floor(z / CELL);
	if (cx < 0 || cz < 0 || cx >= width || cz >= height)
		return 0.0f;
	return threat[cz * width + cx];
}

float Picture::threatNear(float x, float z, float radius) const
{
	if (threat.empty())
		return 0.0f;
	const int r = (int)std::ceil(radius / CELL);
	const int cx = (int)std::floor(x / CELL), cz = (int)std::floor(z / CELL);
	float best = 0.0f;
	for (int dz = -r; dz <= r; dz++)
		for (int dx = -r; dx <= r; dx++) {
			const int ux = cx + dx, uz = cz + dz;
			if (ux >= 0 && uz >= 0 && ux < width && uz < height)
				best = std::max(best, threat[uz * width + ux]);
		}
	return best;
}

std::vector<const Sighting*> Picture::of(uint32_t player) const
{
	std::vector<const Sighting*> list;
	for (const auto& [id, s] : sightings)
		if (s.player == player)
			list.push_back(&s);
	return list;
}

namespace Seen {
	bool Knows(ServerGameObject* me, const ServerGameObject* o)
	{
		if (Tune("fog", 1.0f) <= 0.0f)
			return true;
		const auto& governments = Server::instance->ministries.governments;
		const auto it = governments.find(me->id);
		if (it == governments.end())
			return true;
		const Picture& pic = it->second->picture;
		const auto s = pic.sightings.find(o->id);
		return s != pic.sightings.end() && (s->second.building || s->second.seen >= pic.looked);
	}
	static std::vector<ServerGameObject*> Known(ServerGameObject* me, std::vector<ServerGameObject*> found)
	{
		found.erase(std::remove_if(found.begin(), found.end(), [me](ServerGameObject* o) { return !Knows(me, o); }), found.end());
		return found;
	}
	std::vector<ServerGameObject*> EnemiesNear(ServerGameObject* me, const Vector3& centre, float radius, bool towers) { return Known(me, AIUtil::EnemiesNear(me, centre, radius, towers)); }
	std::vector<ServerGameObject*> EnemyBuildingsNear(ServerGameObject* me, const Vector3& centre, float radius) { return Known(me, AIUtil::EnemyBuildingsNear(me, centre, radius)); }
	std::vector<ServerGameObject*> EnemyPeasantsNear(ServerGameObject* me, const Vector3& centre, float radius) { return Known(me, AIUtil::EnemyPeasantsNear(me, centre, radius)); }
}

Heading Predict(const Sighting& s, float now, const std::vector<std::pair<float, float>>& ours, float weight, float predictMax)
{
	Heading h{ s.x, s.z, 1.0f };
	const float speed = dm::hypot(s.avx, s.avz);
	if (s.building || speed < 0.3f)
		return h;
	const float t = std::min(std::max(0.0f, now - s.seen), predictMax);
	h.x = s.x + s.avx * t;
	h.z = s.z + s.avz * t;
	if (weight <= 0.0f || ours.empty())
		return h;
	float best = -1.0f, tx = 0.0f, tz = 0.0f;
	for (const auto& [x, z] : ours) {
		const float d = (x - h.x) * (x - h.x) + (z - h.z) * (z - h.z);
		if (best < 0.0f || d < best) {
			best = d;
			tx = x - h.x;
			tz = z - h.z;
		}
	}
	const float len = dm::hypot(tx, tz);
	if (len < 1.0f)
		return h;
	const float cosine = (s.avx * tx + s.avz * tz) / (speed * len);
	h.factor = 1.0f + weight * cosine;
	return h;
}

Decay Decay::Tuned()
{
	Decay d;
	d.army = std::max(1.0f, Tune("decayArmy", d.army));
	d.unit = std::max(1.0f, Tune("decayUnit", d.unit));
	d.building = std::max(1.0f, Tune("decayBuilding", d.building));
	return d;
}

float Certainty(const Sighting& s, float now, const Decay& d)
{
	const float age = std::max(0.0f, now - s.seen);
	const float tau = s.building ? d.building : dm::hypot(s.avx, s.avz) >= 0.3f ? d.army : d.unit;
	return dm::exp(-age / tau);
}

namespace {
	constexpr float SEEN_CELL = 10.0f;
	constexpr float FORGET_CHARACTERS = 180.0f;

	// how much an army's heading counts (WKB_MINTUNE headingWeight, 0: off; with predictMax=0 too,
	// the picture as before step 1)
	float headingWeight() { return Tune("headingWeight", 0.5f); }

	// our buildings' places (the headings' targets), in the order of the object tree
	std::vector<std::pair<float, float>> Ours(ServerGameObject* me)
	{
		std::vector<std::pair<float, float>> out;
		std::vector<ServerGameObject*> todo{ me };
		while (!todo.empty()) {
			ServerGameObject* o = todo.back();
			todo.pop_back();
			for (const auto& [type, children] : o->children)
				for (CommonGameObject* c : children) {
					auto* u = (ServerGameObject*)c;
					if (u->deleted)
						continue;
					if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
						out.emplace_back(u->position.x, u->position.z);
					else if (u->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
						todo.push_back(u);
				}
		}
		return out;
	}

	struct ThreatInput {
		std::vector<Sighting> sightings;
		float now = 0.0f;
		int width = 0, height = 0;
		std::vector<std::pair<float, float>> ours; // our buildings (the headings' targets)
		float weight = 0.0f, predictMax = 0.0f;
		Decay decay;
		float spreadRate = 0.0f, spreadMax = 0.0f;
	};
	void FillSteps(ThreatInput& in)
	{
		in.weight = headingWeight();
		in.predictMax = Tune("predictMax", 60.0f);
		in.decay = Decay::Tuned();
		in.spreadRate = Tune("spreadRate", 1.0f);
		in.spreadMax = Tune("spreadMax", 200.0f);
	}

	std::vector<float> ThreatMap(const ThreatInput& in)
	{
		std::vector<float> raw((size_t)in.width * in.height, 0.0f), out(raw.size(), 0.0f);
		for (const Sighting& s : in.sightings) {
			if (!s.fighter && !s.tower)
				continue;
			const Heading h = Predict(s, in.now, in.ours, in.weight, in.predictMax);
			const int cx = (int)std::floor(h.x / Picture::CELL), cz = (int)std::floor(h.z / Picture::CELL);
			if (cx < 0 || cz < 0 || cx >= in.width || cz >= in.height)
				continue;
			const float v = s.power * h.factor * Certainty(s, in.now, in.decay);
			// (step 2: where it may be by now, a circle growing with the sighting's age, spreadRate m/s
			// up to spreadMax; each cell in it gets the power thinned by the circle's radius in cells,
			// not its area: an old sighting still darkens the way to us, less the older it is)
			const float r = s.building ? 0.0f : std::min(in.spreadMax, in.spreadRate * std::max(0.0f, in.now - s.seen));
			const int rc = (int)(r / Picture::CELL);
			if (rc <= 0) {
				raw[cz * in.width + cx] += v;
				continue;
			}
			const float share = v / (float)(rc + 1);
			for (int dz = -rc; dz <= rc; dz++)
				for (int dx = -rc; dx <= rc; dx++)
					if (dx * dx + dz * dz <= rc * rc && cx + dx >= 0 && cz + dz >= 0 && cx + dx < in.width && cz + dz < in.height)
						raw[(cz + dz) * in.width + cx + dx] += share;
		}
		// each cell with half of its neighbours' (an army reaches a cell further in a few seconds)
		for (int z = 0; z < in.height; z++)
			for (int x = 0; x < in.width; x++) {
				float v = raw[z * in.width + x];
				for (int dz = -1; dz <= 1; dz++)
					for (int dx = -1; dx <= 1; dx++)
						if ((dx || dz) && x + dx >= 0 && z + dz >= 0 && x + dx < in.width && z + dz < in.height)
							v += 0.5f * raw[(z + dz) * in.width + x + dx];
				out[z * in.width + x] = v;
			}
		return out;
	}

	struct Intelligence : Department {
		uint8_t id() const override { return INTELLIGENCE; }
		float period() const override { return 2.0f; }
		std::future<std::vector<float>> pending;
		int pendingWidth = 0, pendingHeight = 0;

		void think(Government& g) override {
			Server& srv = g.server;
			ServerGameObject* me = g.player();
			if (!me || !srv.terrain || !srv.getLevel())
				return;
			const float now = g.now();
			Picture& pic = g.picture;
			const auto [areaW, areaH] = srv.terrain->getPlayableArea();
			// the threat map from the last think's sightings (or, the first think after loading, from
			// them as loaded: the same)
			{
				const int w = std::max(1, (int)std::ceil(areaW / Picture::CELL)), h = std::max(1, (int)std::ceil(areaH / Picture::CELL));
				if (pending.valid()) {
					pic.threat = pending.get();
					pic.width = pendingWidth;
					pic.height = pendingHeight;
				}
				else if (!pic.sightings.empty()) {
					ThreatInput in{ {}, lastThink, w, h };
					for (const auto& [id, s] : pic.sightings)
						in.sightings.push_back(s);
					in.ours = Ours(me);
					FillSteps(in);
					pic.threat = ThreatMap(in);
					pic.width = w;
					pic.height = h;
				}
			}

			// what the player's characters and buildings see now
			const bool all = srv.aiVision == 1;
			const int gw = std::max(1, (int)std::ceil(areaW / SEEN_CELL)), gh = std::max(1, (int)std::ceil(areaH / SEEN_CELL));
			std::vector<uint8_t> seen;
			if (!all) {
				seen.assign((size_t)gw * gh, 0);
				auto stamp = [&](const ServerGameObject* o) {
					const float r = std::floor(o->getItem(Tags::PDITEM_ACTUAL_SIGHT_RANGE) + 0.5f) * 5.0f;
					if (r <= 0.0f)
						return;
					const int x0 = std::max(0, (int)std::floor((o->position.x - r) / SEEN_CELL)), x1 = std::min(gw - 1, (int)std::floor((o->position.x + r) / SEEN_CELL));
					const int z0 = std::max(0, (int)std::floor((o->position.z - r) / SEEN_CELL)), z1 = std::min(gh - 1, (int)std::floor((o->position.z + r) / SEEN_CELL));
					for (int z = z0; z <= z1; z++)
						for (int x = x0; x <= x1; x++) {
							const float dx = (x + 0.5f) * SEEN_CELL - o->position.x, dz = (z + 0.5f) * SEEN_CELL - o->position.z;
							if (dx * dx + dz * dz <= r * r)
								seen[z * gw + x] = 1;
						}
				};
				std::vector<ServerGameObject*> todo{ me };
				while (!todo.empty()) {
					ServerGameObject* o = todo.back();
					todo.pop_back();
					for (const auto& [type, children] : o->children)
						for (CommonGameObject* c : children) {
							auto* u = (ServerGameObject*)c;
							if (u->deleted)
								continue;
							if (u->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER || u->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING)
								stamp(u);
							todo.push_back(u);
						}
				}
			}
			auto isSeen = [&](float x, float z) {
				if (all)
					return true;
				const int cx = (int)std::floor(x / SEEN_CELL), cz = (int)std::floor(z / SEEN_CELL);
				return cx >= 0 && cz >= 0 && cx < gw && cz < gh && seen[cz * gw + cx] != 0;
			};

			// the enemy players' objects in sight
			ServerGameObject* level = (ServerGameObject*)srv.getLevel();
			std::vector<ServerGameObject*> enemies;
			for (const auto& [type, children] : level->children)
				for (CommonGameObject* c : children) {
					auto* p = (ServerGameObject*)c;
					if (p != me && !p->deleted && p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && p->blueprint->name != "Neutral Player" && AIUtil::IsEnemy(me, p))
						enemies.push_back(p);
				}
			std::sort(enemies.begin(), enemies.end(), [](auto* a, auto* b) { return a->id < b->id; });
			ServerGameObject* myPalace = AIUtil::Palace(me);
			std::map<uint32_t, ServerGameObject*> live; // the enemies' objects in sight now
			for (ServerGameObject* p : enemies) {
				ServerGameObject* palace = AIUtil::Palace(p);
				std::vector<ServerGameObject*> todo{ p };
				while (!todo.empty()) {
					ServerGameObject* o = todo.back();
					todo.pop_back();
					for (const auto& [type, children] : o->children)
						for (CommonGameObject* c : children) {
							auto* u = (ServerGameObject*)c;
							if (u->deleted)
								continue;
							todo.push_back(u);
							const bool building = u->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING;
							if ((!building && u->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER) || !isSeen(u->position.x, u->position.z))
								continue;
							live[u->id] = u;
							Sighting& s = pic.sightings[u->id];
							// (the unit's velocity from its last sighting, if that was at most 10 s ago)
							if (!building && s.id == u->id && now > s.seen && now - s.seen <= 10.0f) {
								const float dt = now - s.seen;
								s.vx = 0.5f * s.vx + 0.5f * (u->position.x - s.x) / dt;
								s.vz = 0.5f * s.vz + 0.5f * (u->position.z - s.z) / dt;
							}
							else if (s.id != u->id || now - s.seen > 10.0f)
								s.vx = s.vz = 0.0f;
							s.id = u->id;
							s.player = p->id;
							s.building = building;
							s.peasant = !building && AIUtil::IsPeasant(u);
							s.fighter = !building && AIUtil::IsFighter(u);
							s.tower = building && AIUtil::UnitPower(u) > 0.0f;
							s.palace = u == palace;
							s.cls = (uint8_t)AIUtil::ClassOf(u);
							s.power = (s.fighter || s.tower) ? AIUtil::UnitPower(u) : 0.0f;
							s.x = u->position.x;
							s.z = u->position.z;
							s.seen = now;
							s.unwatched = false;
							s.type = u->blueprint->name;
						}
				}
			}
			// forgotten: what is in sight but gone, characters seen no more for 3 minutes, players no
			// longer enemies
			std::set<uint32_t> enemyIds;
			for (ServerGameObject* p : enemies)
				enemyIds.insert(p->id);
			for (auto it = pic.sightings.begin(); it != pic.sightings.end();) {
				Sighting& s = it->second;
				// (a character walked out of sight is not gone: its last spot is still in sight, at the edge, and
				// it was forgotten at once, the picture all or nothing (a Lakes trace, 2026-12-21: its fighters
				// "known 100% sure" or none). Gone when where it probably is now and 40 m around are all in sight,
				// and (2026-12-25: one viewer alone never sees that far round, and the dead stayed in the picture for
				// 3 minutes) when it died in our sight, or when its last place was out of our sight and is seen
				// again without it, where it probably is now too (WKB_MINTUNE keepOutOfSight=0: all forgotten
				// at once, 2: the 40 m only); else its certainty fades by its kind, step 2)
				const bool placeSeen = isSeen(s.x, s.z);
				bool gone = !live.count(s.id) && placeSeen;
				if (gone && !s.building && Tune("keepOutOfSight", 1.0f) > 0.0f) {
					const Heading h = Predict(s, now, {}, 0.0f, Tune("predictMax", 60.0f));
					gone = isSeen(h.x, h.z) && isSeen(h.x + 40.0f, h.z) && isSeen(h.x - 40.0f, h.z) && isSeen(h.x, h.z + 40.0f) && isSeen(h.x, h.z - 40.0f);
					if (!gone && Tune("keepOutOfSight", 1.0f) < 2.0f) {
						const ServerGameObject* u = srv.findObject(s.id);
						const bool died = (!u || u->deleted) && !s.unwatched && now - s.seen <= 10.0f;
						gone = died || (s.unwatched && isSeen(h.x, h.z));
					}
				}
				if (!placeSeen)
					s.unwatched = true;
				const bool old = !s.building && now - s.seen > FORGET_CHARACTERS;
				if (gone || old || !enemyIds.count(s.player))
					it = pic.sightings.erase(it);
				else
					++it;
			}

			// the longer memory of their people, for the posture's estimate: those seen now; without those that
			// died where we saw it (the object gone, or a corpse, within 10 s of the last look at it), those too
			// long unseen, and those of players no longer enemies
			for (const auto& [id, s] : pic.sightings)
				if (s.seen == now && ((s.fighter && s.power > 0.0f) || s.peasant))
					pic.known[id] = { s.player, s.peasant, s.power, now };
			for (auto it = pic.known.begin(); it != pic.known.end();) {
				const Picture::Known& k = it->second;
				const float age = now - k.seen;
				bool dead = false;
				if (age > 0.0f && age <= 10.0f) {
					const ServerGameObject* u = srv.findObject(it->first);
					dead = !u || u->deleted || !(k.peasant ? AIUtil::IsPeasant(u) : AIUtil::IsFighter(u));
				}
				if (dead || age > (k.peasant ? 1200.0f : 600.0f) || !enemyIds.count(k.player))
					it = pic.known.erase(it);
				else
					++it;
			}

			// the armies' velocities: the fighters seen now, per player, in groups within 60 m of each
			// other (by id: deterministic), each with the mean velocity of its group
			{
				const bool on = headingWeight() > 0.0f || Tune("predictMax", 60.0f) > 0.0f;
				std::vector<Sighting*> now_;
				for (auto& [id, s] : pic.sightings)
					if (s.fighter && s.seen == now)
						now_.push_back(&s);
				std::vector<int> group(now_.size(), -1);
				int groups = 0;
				for (size_t i = 0; i < now_.size(); i++) {
					if (group[i] >= 0)
						continue;
					group[i] = groups;
					std::vector<size_t> todo{ i };
					while (!todo.empty()) {
						const size_t a = todo.back();
						todo.pop_back();
						for (size_t j = 0; j < now_.size(); j++)
							if (group[j] < 0 && now_[j]->player == now_[a]->player
								&& (now_[j]->x - now_[a]->x) * (now_[j]->x - now_[a]->x) + (now_[j]->z - now_[a]->z) * (now_[j]->z - now_[a]->z) < 60.0f * 60.0f) {
								group[j] = groups;
								todo.push_back(j);
							}
					}
					groups++;
				}
				std::vector<float> sx(groups, 0.0f), sz(groups, 0.0f), cx(groups, 0.0f), cz(groups, 0.0f);
				std::vector<int> count(groups, 0);
				for (size_t i = 0; i < now_.size(); i++) {
					sx[group[i]] += now_[i]->vx;
					sz[group[i]] += now_[i]->vz;
					cx[group[i]] += now_[i]->x;
					cz[group[i]] += now_[i]->z;
					count[group[i]]++;
				}
				for (size_t i = 0; i < now_.size(); i++) {
					now_[i]->avx = on ? sx[group[i]] / (float)count[group[i]] : 0.0f;
					now_[i]->avz = on ? sz[group[i]] / (float)count[group[i]] : 0.0f;
				}
				if (on && thinks % 15 == 0 && myPalace)
					for (int k = 0; k < groups; k++)
						if (count[k] >= 5) {
							const float vx = sx[k] / count[k], vz = sz[k] / count[k], x = cx[k] / count[k], z = cz[k] / count[k];
							const float tx = myPalace->position.x - x, tz = myPalace->position.z - z;
							const float d = dm::hypot(tx, tz), speed = dm::hypot(vx, vz);
							g.log(INTELLIGENCE, "an army of %d at (%.0f, %.0f), %.0f m from the palace, %.1f m/s%s", count[k], x, z, d, speed,
								speed < 0.3f ? " (standing)" : (vx * tx + vz * tz) / (speed * std::max(d, 1.0f)) > 0.5f ? " towards us"
								: (vx * tx + vz * tz) / (speed * std::max(d, 1.0f)) < -0.5f ? " away" : " alongside");
						}
			}

			// the reports: per enemy player, what is known of it
			int total = 0;
			for (ServerGameObject* p : enemies) {
				int fighters = 0, buildings = 0, peasants = 0, towers = 0;
				float power = 0.0f, nearest = -1.0f;
				bool palaceKnown = false;
				for (const Sighting* s : pic.of(p->id)) {
					total++;
					fighters += s->fighter;
					buildings += s->building;
					peasants += s->peasant;
					towers += s->tower;
					if (s->fighter)
						power += s->power;
					palaceKnown |= s->palace;
					if (s->building && myPalace) {
						const float d = dm::hypot(s->x - myPalace->position.x, s->z - myPalace->position.z);
						if (nearest < 0.0f || d < nearest)
							nearest = d;
					}
				}
				const std::string k = "intel." + std::to_string(p->id) + ".";
				g.board.report(k + "fighters", fighters);
				g.board.report(k + "power", power);
				g.board.report(k + "buildings", buildings);
				g.board.report(k + "peasants", peasants);
				g.board.report(k + "towers", towers);
				g.board.report(k + "palace", palaceKnown ? 1 : 0);
				g.board.report(k + "distance", nearest);
			}
			g.board.report("intel.sightings", total);
			g.board.report("intel.enemies", (double)enemies.size());
			// (those whose palace stands: War defends against one alone, MinistryWar.cpp)
			g.board.report("intel.rivals", (double)std::count_if(enemies.begin(), enemies.end(), [](ServerGameObject* p) { return AIUtil::Palace(p) != nullptr; }));
			if (myPalace) {
				// (held as a fading peak, WKB_MINTUNE threatHold = the factor per report (every 2 s), 0: off:
				// on Lakes the Elite's militia at the doorstep read 405, 0, 649, 52, 0, 1850 in a minute, the
				// cell they stood in going dark between two reports; 72 games: off 50 won, 0.5 52, 0.7 51,
				// 0.85 52, 0.93 51, 0.97 50, the gain on Heavy Forest, army at minute 40 +5%)
				float threat = std::max(pic.threatNear(myPalace->position.x, myPalace->position.z, 250.0f),
					Tune("threatHold", 0.85f) * (float)g.board.get("intel.threat.home"));
				// (it ends: 0.85 times the smallest float rounds to itself, so it never came back to 0, and War,
				// which asks for a threat over 0, kept half of the soldiers at home as guard for the rest of the
				// game once an enemy had been near; WKB_MINTUNE threatEnd=0: as before)
				if (threat < Tune("threatEnd", 1.0f))
					threat = 0.0f;
				g.board.report("intel.threat.home", threat);
			}
			// the map (improvement 6): how far the nearest enemy starts from the palace (their start
			// cameras, known from the start as in a skirmish's lobby), and each enemy's
			if (myPalace && !(MinOff() & 16384)) {
				float nearest = -1.0f;
				for (ServerGameObject* p : enemies) {
					const Vector3 at = p->playerStartCameraPosition;
					if (at.x == 0.0f && at.z == 0.0f)
						continue;
					const float d = dm::hypot(at.x - myPalace->position.x, at.z - myPalace->position.z);
					g.board.report("map." + std::to_string(p->id) + ".start", d);
					if (nearest < 0.0f || d < nearest)
						nearest = d;
				}
				g.board.report("map.nearestEnemy", nearest);
			}
			// the warning (improvement 2): enemy fighters seen within 500 m of the palace in the last
			// minute, before they are at it (four players, plain WKB, seed 7: the threat map's 250 m saw the
			// wave of minute 16 when it was in the town, and it killed all 27 peasants)
			// (step 1 of the observations: where they probably are now, and their power by their heading;
			// an army marching away (factor under 0.6) is no warning)
			const std::vector<std::pair<float, float>> ours = Ours(me);
			{
				int n = 0;
				float power = 0.0f, cx = 0.0f, cz = 0.0f;
				if (myPalace && !(MinOff() & 2048))
					for (const auto& [id, s] : pic.sightings) {
						if (!s.fighter || now - s.seen >= 60.0f)
							continue;
						const Heading h = Predict(s, now, ours, headingWeight(), Tune("predictMax", 60.0f));
						if (dm::hypot(h.x - myPalace->position.x, h.z - myPalace->position.z) < Tune("warnRadius", 500.0f) && (h.factor >= 0.6f || headingWeight() <= 0.0f)) {
							n++;
							power += s.power * h.factor;
							cx += h.x;
							cz += h.z;
						}
					}
				// (where they are, the middle of those seen: the defence's sally goes there, MinistryWar.cpp)
				if (n > 0) {
					g.board.report("intel.approachX", cx / (float)n);
					g.board.report("intel.approachZ", cz / (float)n);
				}
				if (n > 0 && g.board.get("intel.approach") == 0.0)
					g.log(INTELLIGENCE, "warning: %d enemy fighters within 500 m (power %.0f)", n, power);
				g.board.report("intel.approach", n);
				g.board.report("intel.approachPower", power);
			}
			// the landings: enemy fighters seen in the last minute anywhere on the home's land, where no
			// rival's palace stands on it (an island: they came by sea). The warning's 500 m missed them
			// (3 Isles seed 7: the aggressive AI's 37 landed at the villages and the Stockade, the missions
			// stayed out, and about 120 of the ministry's peasants died)
			{
				int n = 0;
				float power = 0.0f;
				int cls = -1;
				const int region = myPalace && !(MinOff() & 2097152) ? Naval::HomeLandRegion(me, &cls) : -1;
				bool shared = region < 0;
				for (ServerGameObject* p : enemies)
					if (ServerGameObject* palace = AIUtil::Palace(p); palace && !shared)
						shared = Naval::LandRegionAt(cls, palace->position) == region;
				if (!shared)
					for (const auto& [id, s] : pic.sightings)
						if (s.fighter && now - s.seen < 60.0f && Naval::LandRegionAt(cls, Vector3(s.x, 0.0f, s.z)) == region) {
							n++;
							power += s.power;
						}
				if (n >= 3 && g.board.get("intel.landed") < 3.0)
					g.log(INTELLIGENCE, "a landing: %d enemy fighters on the home's island (power %.0f)", n, power);
				g.board.report("intel.landed", n);
				g.board.report("intel.landedPower", power);
			}
			if (thinks % 15 == 0) {
				// (how sure the picture of their fighters is: the mean certainty, step 2)
				const Decay decay = Decay::Tuned();
				float sure = 0.0f;
				int fighters = 0;
				for (const auto& [id, s] : pic.sightings)
					if (s.fighter) {
						sure += Certainty(s, now, decay);
						fighters++;
					}
				g.log(INTELLIGENCE, "%d sightings of %zu enemies; the threat at home %.0f; their %d fighters known %.0f%% sure", total, enemies.size(),
					myPalace ? pic.threatNear(myPalace->position.x, myPalace->position.z, 250.0f) : 0.0f, fighters, fighters ? 100.0f * sure / fighters : 0.0f);
			}

			// the next threat map, from these sightings, meanwhile on a worker thread
			ThreatInput in;
			in.now = now;
			in.width = std::max(1, (int)std::ceil(areaW / Picture::CELL));
			in.height = std::max(1, (int)std::ceil(areaH / Picture::CELL));
			for (const auto& [id, s] : pic.sightings)
				in.sightings.push_back(s);
			in.ours = ours;
			FillSteps(in);
			pendingWidth = in.width;
			pendingHeight = in.height;
			pending = std::async(std::launch::async, [in = std::move(in)]() { return ThreatMap(in); });
			lastThink = pic.looked = now;
		}
		float lastThink = 0.0f;

		void save(const Government& g, std::vector<std::string>& lines) const override {
			// (the pending map isn't saved: loading works it out from the sightings, which it was made of)
			for (const auto& [id, s] : g.picture.sightings) {
				char buf[200];
				snprintf(buf, sizeof(buf), "s %u %u %d %d %d %d %d %d %.9g %.9g %.9g %.9g ", s.id, s.player, (int)s.building, (int)s.peasant,
					(int)s.fighter, (int)s.palace, (int)s.tower, (int)s.cls, s.power, s.x, s.z, s.seen);
				lines.push_back(buf + s.type);
				// (the movement on a line of its own: saves without it load with none)
				if (s.vx != 0.0f || s.vz != 0.0f || s.avx != 0.0f || s.avz != 0.0f) {
					snprintf(buf, sizeof(buf), "v %u %.9g %.9g %.9g %.9g", s.id, s.vx, s.vz, s.avx, s.avz);
					lines.push_back(buf);
				}
				if (s.unwatched) // (the same)
					lines.push_back("o " + std::to_string(s.id));
			}
			for (const auto& [id, k] : g.picture.known) {
				char known[96];
				snprintf(known, sizeof(known), "k %u %u %d %.9g %.9g", id, k.player, (int)k.peasant, k.power, k.seen);
				lines.push_back(known);
			}
			char buf[40];
			snprintf(buf, sizeof(buf), "last %.9g", lastThink);
			lines.push_back(buf);
		}
		void load(Government& g, const std::string& line) override {
			if (line.rfind("last ", 0) == 0) {
				lastThink = g.picture.looked = (float)atof(line.c_str() + 5);
				return;
			}
			if (line.rfind("k ", 0) == 0) {
				uint32_t id = 0;
				int peasant = 0;
				Picture::Known k;
				if (sscanf(line.c_str(), "k %u %u %d %f %f", &id, &k.player, &peasant, &k.power, &k.seen) == 5) {
					k.peasant = peasant != 0;
					g.picture.known[id] = k;
				}
				return;
			}
			if (line.rfind("v ", 0) == 0) {
				uint32_t id = 0;
				float vx, vz, avx, avz;
				if (sscanf(line.c_str(), "v %u %f %f %f %f", &id, &vx, &vz, &avx, &avz) == 5)
					if (auto it = g.picture.sightings.find(id); it != g.picture.sightings.end()) {
						it->second.vx = vx; it->second.vz = vz; it->second.avx = avx; it->second.avz = avz;
					}
				return;
			}
			if (line.rfind("o ", 0) == 0) {
				if (auto it = g.picture.sightings.find((uint32_t)strtoul(line.c_str() + 2, nullptr, 10)); it != g.picture.sightings.end())
					it->second.unwatched = true;
				return;
			}
			Sighting s;
			int b, pe, f, pa, t, c, n = 0;
			if (sscanf(line.c_str(), "s %u %u %d %d %d %d %d %d %f %f %f %f %n", &s.id, &s.player, &b, &pe, &f, &pa, &t, &c, &s.power, &s.x, &s.z, &s.seen, &n) >= 12 && n > 0) {
				s.building = b; s.peasant = pe; s.fighter = f; s.palace = pa; s.tower = t; s.cls = (uint8_t)c;
				s.type = line.substr(n);
				g.picture.sightings[s.id] = s;
			}
		}
	};
}

std::unique_ptr<Department> MakeIntelligence() { return std::make_unique<Intelligence>(); }

}
