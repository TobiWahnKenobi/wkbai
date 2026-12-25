#include "FormationController.h"
#include "util/DetMath.h"
#include "gameset/gameset.h"

#define _USE_MATH_DEFINES
#include <cmath>
#include <utility>
#include <vector>
#include <algorithm>
#include <map>

#include "server.h"
#include "gameset/GameObjBlueprint.h"
#include <nlohmann/json.hpp>
#include "terrain.h"
#include "gameset/gameset.h"
#include "GameObjectRef.h"
#include "MovementController.h"
#include "Order.h"
#include "settings.h"
#include "util/NetJson.h"
#include <nlohmann/json.hpp>

// The member places of the original's formations (WKB.exe: Line 0x64a7a0, Column 0x64a900,
// Wedge 0x64aa70, Orb 0x64ad50), chosen by the formation type at 0x550c60. x is across, z
// backwards from the front row at 0; sepX between neighbours, sepY between rows (rings).
static std::vector<std::pair<float, float>> formationPlaces(FormationType type, int numMembers, float sepX, float sepY)
{
	std::vector<std::pair<float, float>> places;
	if (numMembers <= 0)
		return places;
	places.reserve(numMembers);
	// centred rows of `perRow` (or row k of k for the wedge)
	auto rows = [&](int perRow, bool wedge) {
		int remaining = numMembers;
		for (int row = 0; remaining > 0; row++) {
			const int count = std::min(remaining, wedge ? row + 1 : perRow);
			for (int i = 0; i < count; i++)
				places.emplace_back(i * sepX - (count - 1) * sepX * 0.5f, row * sepY);
			remaining -= count;
		}
	};
	if (type == FormationType::Line) {
		const int numRows = std::max(2, (numMembers + 11) / 12);
		rows((numRows - 1 + numMembers) / numRows, false);
	}
	else if (type == FormationType::Column) {
		const int a = std::max(2, numMembers / 10);
		const int b = std::max(1, (numMembers + 1) / a);
		rows((b - 1 + numMembers) / b, false);
	}
	else if (type == FormationType::Wedge)
		rows(0, true);
	else if (type == FormationType::Orb) {
		// rings from the outside in, sepY apart; the outer ring starts at 12 m and grows by sepX
		// until everyone fits. The front of the outer ring is at 0.
		const float TWO_PI = 6.2831855f;
		for (float outer = 12.0f; places.size() < (size_t)numMembers; outer += sepX) {
			places.clear();
			int remaining = numMembers;
			float offset = 0.0f;
			for (float r = outer; r >= 0.0f && remaining > 0; r -= sepY) {
				r = std::min(r, remaining * sepX / TWO_PI);
				if (offset == 0.0f)
					offset = r;
				const int count = std::min(remaining, (int)(r * TWO_PI / sepX));
				for (int i = 0; i < count; i++) {
					const float angle = (float)(count - i) / count * TWO_PI;
					places.emplace_back(dm::sin(angle) * r, offset - dm::cos(angle) * r);
				}
				remaining -= count;
			}
			if (remaining > 0)
				places.clear();
			if (outer > 1000.0f)
				break; // not with sensible separations
		}
	}
	while (places.size() < (size_t)numMembers)
		places.emplace_back(0.0f, 0.0f);
	return places;
}

static FormationType formationTypeOf(const ServerGameObject* formation)
{
	FormationType type = FormationType::Line;
	if (formation->blueprint->name == "Line")
		type = FormationType::Line;
	else if (formation->blueprint->name == "Column")
		type = FormationType::Column;
	else if (formation->blueprint->name == "Wedge")
		type = FormationType::Wedge;
	else if (formation->blueprint->name == "Orb")
		type = FormationType::Orb;
	return type;
}

namespace {
	constexpr float PI_F = 3.14159265f;
	constexpr float TWO_PI_F = 6.2831855f;
	constexpr int MIN_MEMBERS = 8; // WKB.exe 0x54f0d0: a formation needs more than 7

	float wrapAngle(float a)
	{
		a = std::fmod(a, TWO_PI_F);
		if (a > PI_F) a -= TWO_PI_F;
		if (a < -PI_F) a += TWO_PI_F;
		return a;
	}

	// the formation's items (Formations.cpp), with WKB.exe's defaults when a formation has none
	struct FormationItems { int lead = -1, maxRel = -1, minRel = -1; };
	const FormationItems& formationItems()
	{
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static FormationItems items;
		if (Server::instance && of != Server::instance->gameSet->serial) {
			of = Server::instance->gameSet->serial;
			items.lead = Server::instance->gameSet->items.names.getIndex("Lead Unit Relative Speed");
			items.maxRel = Server::instance->gameSet->items.names.getIndex("Movement Maximum Relative Speed");
			items.minRel = Server::instance->gameSet->items.names.getIndex("Movement Minimum Relative Speed");
		}
		return items;
	}
	float itemOr(const ServerGameObject* obj, int item, float fallback)
	{
		if (item < 0)
			return fallback;
		const float v = const_cast<ServerGameObject*>(obj)->getItem(item);
		return v > 0.0f ? v : fallback;
	}

	// the living members, in id order (the same on every machine)
	std::vector<ServerGameObject*> liveMembers(ServerGameObject* formation)
	{
		std::vector<ServerGameObject*> members;
		for (auto& [childType, childList] : formation->children)
			if (childType.bpClass() == Tags::GAMEOBJCLASS_CHARACTER)
				for (CommonGameObject* c : childList)
					if (!(c->flags & CommonGameObject::fTerminated) && !c->dyncast<ServerGameObject>()->deleted)
						members.push_back(c->dyncast<ServerGameObject>());
		std::sort(members.begin(), members.end(), [](auto* a, auto* b) { return a->id < b->id; });
		return members;
	}

	// a place in the world: the layout turned to the formation's heading at its position, kept 1 m
	// inside the map (WKB.exe clamps form-up places so) and on the ground
	Vector3 worldPlace(const ServerGameObject* formation, const std::pair<float, float>& place, const ServerGameObject* member)
	{
		Vector3 v = Vector3(place.first, 0, place.second).transform(const_cast<ServerGameObject*>(formation)->getWorldMatrix());
		if (Server* server = Server::instance; server && server->terrain) {
			const auto [w, h] = server->terrain->getPlayableArea();
			v.x = std::clamp(v.x, 1.0f, std::max(1.0f, w - 1.0f));
			v.z = std::clamp(v.z, 1.0f, std::max(1.0f, h - 1.0f));
			v.y = server->terrain->getHeightEx(v.x, v.z, member && member->blueprint->canWalkOnWater());
		}
		return v;
	}

	std::vector<SrvGORef> pendingDisbands;
	std::vector<SrvGORef> pendingHalts; // marches stopped by a fight (distortion)
}

// wkbai's improved mixed formations ("improvedFormations", on by default; off: as WKB.exe, see the
// RE repo's docs/re/mixed-formations.md): the places spaced for the widest member, members placed
// by role (cavalry on the wings, melee in front, ranged behind), the reach of a formation judged
// for each kind of member, a formation's archers shooting when it is sent to fight. Read once a
// game (a change in the options counts from the next game).
bool ImprovedFormations()
{
	static uint64_t readFor = ~0ull;
	static bool on = true;
	const uint64_t serial = Server::instance && Server::instance->gameSet ? Server::instance->gameSet->serial : 0;
	if (readFor != serial) {
		readFor = serial;
		on = g_settings.value("improvedFormations", true);
	}
	return on;
}

// a unit whose own attack is a missile's (its DEFAULT_ATTACK_COMMAND not the melee "Attack": Fire
// Arrow, Fire Bullet, a mounted archer's)
bool IsRangedUnit(const ServerGameObject* unit)
{
	const Server* server = Server::instance;
	if (!server || !server->gameSet || unit->blueprint->bpClass != Tags::GAMEOBJCLASS_CHARACTER)
		return false;
	const int cmd = unit->blueprint->defaultAttackCommand;
	if (cmd < 0 || cmd >= (int)server->gameSet->commands.names.size())
		return false;
	return server->gameSet->commands.names.getString(cmd) != "Attack";
}

namespace {
	// a member's role in an improved formation: 0 melee on foot, 1 ranged on foot, 2 mounted (the
	// "I'm a military unit" classes 3 and 4, HC and LC)
	int RoleOf(const ServerGameObject* member)
	{
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int military = -1;
		if (Server::instance && of != Server::instance->gameSet->serial) {
			of = Server::instance->gameSet->serial;
			military = Server::instance->gameSet->items.names.getIndex("I'm A Military Unit");
		}
		const float c = military >= 0 ? const_cast<ServerGameObject*>(member)->getItem(military) : 0.0f;
		if (c >= 2.5f && c <= 4.5f)
			return 2;
		return IsRangedUnit(member) ? 1 : 0;
	}
}

static std::vector<std::pair<float, float>> placesOf(const ServerGameObject* formation, int count)
{
	// as the original, the separations of one member's type (the first one's); improved, the
	// widest member's (a knight's 4 x 6 among spearmen, not the spearmen squeezed or the knights
	// spaced as spearmen)
	const GameObjBlueprint* first = nullptr;
	float sepX = 0.0f, sepY = 0.0f, minX = 1e9f, minY = 1e9f;
	const bool improved = ImprovedFormations();
	for (auto& [childType, childList] : formation->children)
		if (childType.bpClass() == Tags::GAMEOBJCLASS_CHARACTER && !childList.empty()) {
			if (!first)
				first = childList.front()->blueprint;
			if (!improved)
				break;
			const GameObjBlueprint* bp = childList.front()->blueprint;
			sepX = std::max(sepX, bp->formationSeparationX);
			sepY = std::max(sepY, bp->formationSeparationY);
			minX = std::min(minX, bp->formationSeparationX);
			minY = std::min(minY, bp->formationSeparationY);
		}
	if (!first)
		return {};
	const FormationType type = formationTypeOf(formation);
	if (!improved)
		return formationPlaces(type, count, first->formationSeparationX, first->formationSeparationY);
	auto places = formationPlaces(type, count, sepX, sepY);
	// a big formation spaced for its widest member is kept within 25 m of its centre (its army's
	// position): the scripts' "Army Formation Attack" hands every member more than 30 m from it
	// back to the player (AI\Formation Army.cpp), and a Line of 27 with knights' spacing lost its
	// ends that way. The spacing shrinks towards the narrowest member's, no further.
	float reach = 0.0f;
	for (const auto& p : places)
		reach = std::max(reach, dm::hypot(p.first, p.second));
	constexpr float KEEP_WITHIN = 25.0f;
	if (reach > KEEP_WITHIN && (sepX > minX || sepY > minY)) {
		const float f = KEEP_WITHIN / reach;
		places = formationPlaces(type, count, std::max(minX, sepX * f), std::max(minY, sepY * f));
	}
	return places;
}

float FormationController::maxDimension() const
{
	const auto places = placesOf(formation, slotCount > 0 ? slotCount : (int)formation->countChildren());
	if (places.empty())
		return 0.0f;
	float x0 = places[0].first, x1 = x0, z0 = places[0].second, z1 = z0;
	for (const auto& p : places) {
		x0 = std::min(x0, p.first);
		x1 = std::max(x1, p.first);
		z0 = std::min(z0, p.second);
		z1 = std::max(z1, p.second);
	}
	return std::max(x1 - x0, z1 - z0);
}

bool FormationController::isFormedUp() const
{
	// (a form-up still to come, a new type or one asked for, is not formed: its members are about to walk)
	if (!formed || reformWanted || layoutOf != formation->blueprint)
		return false;
	for (const auto& [childType, childList] : formation->children)
		for (auto* member : childList)
			if (static_cast<ServerGameObject*>(member)->movementController.isMoving())
				return false;
	return true;
}

// when each formation last turned to its attackers (faceAttackers), by its id: this game's only
static constexpr float TURN_APART = 4.0f;
static std::map<uint32_t, float>& LastTurns()
{
	static std::map<uint32_t, float> lastTurn;
	static uint64_t of = 0;
	if (of != Server::instance->gameSet->serial) {
		of = Server::instance->gameSet->serial;
		lastTurn.clear();
	}
	return lastTurn;
}

std::string FormationController::saveText() const
{
	const Server* server = Server::instance;
	float turned = -1.0f;
	if (server && server->gameSet)
		if (auto it = LastTurns().find(formation->id); it != LastTurns().end() && server->timeManager.currentTime - it->second < TURN_APART)
			turned = it->second;
	if (slotOf.empty() && !formed && !wasMarching && !reformWanted && trail.empty() && turned < 0.0f)
		return std::string();
	nlohmann::json j;
	if (turned >= 0.0f)
		j["lt"] = turned;
	nlohmann::json slots = nlohmann::json::array();
	for (const auto& [id, slot] : slotOf)
		slots.push_back({ id, slot });
	j["s"] = slots;
	j["n"] = slotCount;
	j["h"] = slotHeading;
	j["off"] = headingOffSince;
	// the layout's blueprint is only ever compared with the formation's own
	j["f"] = { formed, holding, wasMarching, released, layoutOf == formation->blueprint, trailActive, reformWanted, distorted, wheelingIn };
	j["hu"] = holdUntil;
	j["wh"] = wheelHeading;
	nlohmann::json tr = nlohmann::json::array();
	for (const Vector3& p : trail)
		tr.push_back({ p.x, p.y, p.z });
	j["tr"] = tr;
	return j.dump();
}

void FormationController::loadText(const std::string& text)
{
	const nlohmann::json j = NetJson::Parse(text, NetJson::MAX_FILE_DEPTH);
	if (!j.is_object())
		return;
	slotOf.clear();
	for (const auto& e : j.value("s", nlohmann::json::array()))
		if (e.is_array() && e.size() == 2)
			slotOf[e[0].get<uint32_t>()] = e[1].get<int>();
	if (const float turned = j.value("lt", -1.0f); turned >= 0.0f && Server::instance && Server::instance->gameSet)
		LastTurns()[formation->id] = turned;
	slotCount = j.value("n", 0);
	slotHeading = j.value("h", 0.0f);
	headingOffSince = j.value("off", -1.0f);
	if (auto f = j.find("f"); f != j.end() && f->is_array() && f->size() == 9) {
		formed = (*f)[0].get<bool>();
		holding = (*f)[1].get<bool>();
		wasMarching = (*f)[2].get<bool>();
		released = (*f)[3].get<bool>();
		layoutOf = (*f)[4].get<bool>() ? formation->blueprint : nullptr;
		trailActive = (*f)[5].get<bool>();
		reformWanted = (*f)[6].get<bool>();
		distorted = (*f)[7].get<bool>();
		wheelingIn = (*f)[8].get<bool>();
	}
	holdUntil = j.value("hu", 0.0f);
	wheelHeading = j.value("wh", 0.0f);
	trail.clear();
	for (const auto& p : j.value("tr", nlohmann::json::array()))
		if (p.is_array() && p.size() == 3)
			trail.push_back(Vector3(p[0].get<float>(), p[1].get<float>(), p[2].get<float>()));
}

bool FormationController::memberPlace(const ServerGameObject* formation, const ServerGameObject* member, Vector3& place)
{
	const FormationController& fc = formation->formationController;
	auto it = fc.slotOf.find(member->id);
	if (it == fc.slotOf.end() || member->getParent() != formation)
		return false;
	const auto places = placesOf(formation, fc.slotCount);
	if (it->second < 0 || it->second >= (int)places.size())
		return false;
	place = worldPlace(formation, places[it->second], member);
	return true;
}

float FormationController::marchSpeed(float slowestMember) const
{
	// WKB.exe 0x5503d0: the leader walks at "Lead Unit Relative Speed" (0.75) of its own speed; the
	// others catch up (update)
	return slowestMember * itemOr(formation, formationItems().lead, 0.75f);
}

// WKB.exe 0x551710: the places of the layout at the formation's position and heading; each member
// takes the nearest free one, the member whose nearest free place is farthest choosing first (as
// the original's assignment 0x6ee110 looks); then the members' speeds are set so that all arrive at
// once (the slowest needed time, everyone else slower)
uint64_t g_formationWalks = 0; // the members' walks asked for (test 46's profile)

void FormationController::formUp()
{
	std::vector<ServerGameObject*> members = liveMembers(formation);
	slotOf.clear();
	slotCount = (int)members.size();
	slotHeading = formation->orientation.y;
	if (members.empty())
		return;
	const auto places = placesOf(formation, slotCount);
	// WKB.exe 0x551710 / 0x55f430: a place on ground the members can't stand on (a palisade, a
	// building, water) makes the formation look for another spot nearby, up to 25 m away, where
	// every place is free; not while it marches (it stays on its path)
	auto allFree = [&]() {
		for (const auto& p : places) {
			const Vector3 v = worldPlace(formation, p, members[0]);
			if (MovementController::isTileBlocked(members[0]->blueprint, (int)(v.x / 5.0f), (int)(v.z / 5.0f)))
				return false;
		}
		return true;
	};
	if (!(formation->movement.isMoving() && !holding) && !allFree()) {
		const Vector3 from = formation->position;
		Vector3 to = from;
		bool found = false;
		for (float r = 2.5f; r <= 25.0f && !found; r += 2.5f)
			for (int k = 0; k < 16 && !found; k++) {
				const float a = k * TWO_PI_F / 16.0f;
				formation->position = from + Vector3(dm::sin(a) * r, 0.0f, dm::cos(a) * r);
				if (allFree()) {
					to = formation->position;
					found = true;
				}
			}
		formation->position = from;
		if (found)
			formation->setPosition(to);
	}
	std::vector<Vector3> world(places.size());
	for (size_t i = 0; i < places.size(); i++)
		world[i] = worldPlace(formation, places[i], members[0]);
	std::vector<bool> taken(places.size(), false), placed(members.size(), false);
	std::vector<float> dist(members.size(), 0.0f);
	// Improved, a mixed formation (members of more than one role; not an Orb, which faces every
	// way): each role its own places, the mounted the outermost files (the wings), then the front
	// rows for melee and the rear rows for the ranged; a member takes only a place of its role.
	// The places' order fully decided (|x|, row, index), the same on every machine.
	std::vector<int> memberRole(members.size(), 0), slotRole(places.size(), 0);
	bool byRole = false;
	if (ImprovedFormations() && formationTypeOf(formation) != FormationType::Orb && places.size() == members.size()) {
		int counts[3] = { 0, 0, 0 };
		for (size_t m = 0; m < members.size(); m++)
			counts[memberRole[m] = RoleOf(members[m])]++;
		byRole = (counts[0] > 0) + (counts[1] > 0) + (counts[2] > 0) > 1;
		if (byRole) {
			std::vector<int> idx(places.size());
			for (size_t s = 0; s < idx.size(); s++)
				idx[s] = (int)s;
			std::sort(idx.begin(), idx.end(), [&](int a, int b) {
				const float ax = std::abs(places[a].first), bx = std::abs(places[b].first);
				if (ax != bx) return ax > bx;
				if (places[a].second != places[b].second) return places[a].second < places[b].second;
				return a < b;
			});
			std::vector<bool> wing(places.size(), false);
			for (int i = 0; i < counts[2]; i++) {
				wing[idx[i]] = true;
				slotRole[idx[i]] = 2;
			}
			std::vector<int> rest;
			for (size_t s = 0; s < places.size(); s++)
				if (!wing[s])
					rest.push_back((int)s);
			std::sort(rest.begin(), rest.end(), [&](int a, int b) {
				if (places[a].second != places[b].second) return places[a].second < places[b].second;
				const float ax = std::abs(places[a].first), bx = std::abs(places[b].first);
				if (ax != bx) return ax < bx;
				return a < b;
			});
			for (size_t i = 0; i < rest.size(); i++)
				slotRole[rest[i]] = (int)i < counts[0] ? 0 : 1;
		}
	}
	for (size_t round = 0; round < members.size(); round++) {
		int bestMember = -1, bestSlot = -1;
		float bestNear = -1.0f;
		for (size_t m = 0; m < members.size(); m++) {
			if (placed[m])
				continue;
			int nearSlot = -1;
			float near2 = 0.0f;
			for (size_t s = 0; s < world.size(); s++) {
				if (taken[s] || (byRole && slotRole[s] != memberRole[m]))
					continue;
				const float d2 = (members[m]->position - world[s]).sqlen2xz();
				if (nearSlot < 0 || d2 < near2) {
					nearSlot = (int)s;
					near2 = d2;
				}
			}
			if (nearSlot >= 0 && near2 > bestNear) {
				bestNear = near2;
				bestMember = (int)m;
				bestSlot = nearSlot;
			}
		}
		if (bestMember < 0)
			break;
		placed[bestMember] = true;
		taken[bestSlot] = true;
		slotOf[members[bestMember]->id] = bestSlot;
		dist[bestMember] = std::sqrt(bestNear);
	}
	// then pairs swapped while that shortens their squared walks together: with the least sum of
	// squares no two walks cross (the greedy pick alone sent members across the block, through
	// each other: the play test's flickering form-ups)
	{
		std::vector<int> slotIdx(members.size(), -1);
		for (size_t m = 0; m < members.size(); m++)
			if (auto it = slotOf.find(members[m]->id); it != slotOf.end())
				slotIdx[m] = it->second;
		auto cost = [&](size_t m, int s) { return (members[m]->position - world[s]).sqlen2xz(); };
		for (int pass = 0; pass < 8; pass++) {
			bool swapped = false;
			for (size_t a = 0; a < members.size(); a++)
				for (size_t b = a + 1; b < members.size(); b++) {
					if (slotIdx[a] < 0 || slotIdx[b] < 0 || (byRole && memberRole[a] != memberRole[b]))
						continue;
					if (cost(a, slotIdx[b]) + cost(b, slotIdx[a]) + 0.01f < cost(a, slotIdx[a]) + cost(b, slotIdx[b])) {
						std::swap(slotIdx[a], slotIdx[b]);
						swapped = true;
					}
				}
			if (!swapped)
				break;
		}
		for (size_t m = 0; m < members.size(); m++)
			if (slotIdx[m] >= 0) {
				slotOf[members[m]->id] = slotIdx[m];
				dist[m] = std::sqrt(cost(m, slotIdx[m]));
			}
	}
	// arriving together: T = the longest walk's time; each member at dist / T (not below 30 % of
	// its speed, so that nobody crawls)
	float longest = 0.0f;
	for (size_t m = 0; m < members.size(); m++) {
		const float v = members[m]->baseSpeed();
		if (v > 0.0f)
			longest = std::max(longest, dist[m] / v);
	}
	for (size_t m = 0; m < members.size(); m++) {
		const float v = members[m]->baseSpeed();
		float pace = (longest > 0.0f && v > 0.0f) ? dist[m] / (longest * v) : 1.0f;
		members[m]->formationPace = std::clamp(std::round(pace * 20.0f) / 20.0f, 0.3f, 1.0f);
	}
	formed = true;
	layoutOf = formation->blueprint;
	if (Server::instance && Server::instance->gameSet) {
		static uint64_t of = 0; // (the serial: another game set can be made at the same address)
		static int formUpEvent = -1;
		if (of != Server::instance->gameSet->serial) {
			of = Server::instance->gameSet->serial;
			formUpEvent = Server::instance->gameSet->events.names.getIndex("On Formation Form Up");
		}
		if (formUpEvent >= 0)
			formation->sendEvent(formUpEvent);
	}
}

bool FormationController::steer(const Vector3& dir, float dt)
{
	if (dir.sqlen2xz() < 1e-6f)
		return holding;
	const float want = dm::atan2(dir.x, -dir.z);
	const float off = wrapAngle(want - formation->orientation.y);
	const float now = Server::instance ? Server::instance->timeManager.currentTime : 0.0f;
	if (!wasMarching) {
		wasMarching = true;
		// setting off (WKB.exe 0x54fb90): more than 45° from the path's way, the formation first
		// forms up where it is, facing along the path, then marches
		if (std::abs(off) > PI_F / 4.0f) {
			formation->orientation.y = want;
			formUp();
			holding = true;
			holdUntil = now + 10.0f;
			return true;
		}
	}
	if (holding) {
		// held until every member is near its place (or 10 s at most)
		bool ready = true;
		for (ServerGameObject* m : liveMembers(formation)) {
			Vector3 place;
			if (!m->orderConfig.getCurrentOrder() && memberPlace(formation, m, place) && (m->position - place).sqlen2xz() > 2.0f * 2.0f) {
				ready = false;
				break;
			}
		}
		if (!ready && now < holdUntil)
			return true;
		holding = false;
		released = true;
	}
	// wheeling: the outer file walks at most the formation's speed again, so the block turns at
	// speed / half its width (at least 2 m) radians a second
	float halfWidth = 2.0f;
	for (const auto& p : placesOf(formation, slotCount))
		halfWidth = std::max(halfWidth, std::abs(p.first));
	const float rate = std::max(formation->currentSpeed, 0.5f) / halfWidth;
	const float step = rate * dt;
	// on the last stretch the block turns into the order's end facing instead (update)
	const float aim = wheelingIn ? wheelHeading : want;
	const float aimOff = wrapAngle(aim - formation->orientation.y);
	formation->orientation.y = std::abs(aimOff) <= step ? aim : wrapAngle(formation->orientation.y + (aimOff > 0 ? step : -step));
	slotHeading = formation->orientation.y;
	return false;
}

void FormationController::disband(ServerGameObject* formation)
{
	if (!formation || formation->blueprint->bpClass != Tags::GAMEOBJCLASS_FORMATION)
		return;
	ServerGameObject* parent = formation->getParent();
	for (auto& [_, subType] : formation->children) {
		auto subTypeCopy = subType;
		for (auto* sub : subTypeCopy) {
			ServerGameObject* s = (ServerGameObject*)sub;
			s->formationPace = 1.0f;
			s->setParent(parent);
		}
	}
	formation->sendEvent(Tags::PDEVENT_ON_FORMATION_DISBAND);
}

void FormationController::faceMembersWay(ServerGameObject* formation)
{
	// (headings: 0 faces -z, dm::atan2(x, -z): the mean of the members' unit vectors)
	float sx = 0.0f, cz = 0.0f;
	for (auto& [unitType, units] : formation->children)
		for (CommonGameObject* unit : units) {
			sx += dm::sin(unit->orientation.y);
			cz += dm::cos(unit->orientation.y);
		}
	if (sx * sx + cz * cz > 1e-6f)
		formation->setOrientation(Vector3(0.0f, dm::atan2(sx, cz), 0.0f));
}

bool FormationController::shareDamage(ServerGameObject* member, float drop)
{
	static bool sharing = false;
	ServerGameObject* formation = member->getParent();
	if (sharing || drop <= 4.0f || !formation || formation->blueprint->bpClass != Tags::GAMEOBJCLASS_FORMATION
		|| (member->flags & CommonGameObject::fTerminated))
		return false;
	const GameObjBlueprint* bp = formation->blueprint;
	const int n = bp->damageSharers;
	// (the original loses the hit when the formation hasn't formed up yet, 0x551f50; here the member
	// takes it)
	if (bp->damageSharePercentage <= 0.0f || n <= 0 || !formation->formationController.formed)
		return false;
	std::vector<ServerGameObject*> members = liveMembers(formation);
	const float per = bp->damageSharePercentage * drop / (float)n;
	if (n < (int)members.size() - 1) {
		// the n nearest the one hit (itself at 0)
		std::stable_sort(members.begin(), members.end(), [&](ServerGameObject* a, ServerGameObject* b) {
			return (a->position - member->position).sqlen2xz() < (b->position - member->position).sqlen2xz();
		});
		members.resize(n);
	}
	sharing = true;
	for (ServerGameObject* m : members) {
		const float hp = m->getItem(Tags::PDITEM_HIT_POINTS);
		m->setItem(Tags::PDITEM_HIT_POINTS, std::max(0.0f, hp - per));
	}
	sharing = false;
	return true;
}

void FormationController::flushDisbands()
{
	auto list = std::move(pendingDisbands);
	pendingDisbands.clear();
	for (const SrvGORef& ref : list)
		if (ServerGameObject* f = ref.get(); f && !f->deleted)
			disband(f);
	// a march stopped by a fight (WKB.exe 0x552640 cancels the formation's movement)
	auto halts = std::move(pendingHalts);
	pendingHalts.clear();
	for (const SrvGORef& ref : halts)
		if (ServerGameObject* f = ref.get(); f && !f->deleted) {
			f->orderConfig.cancelAllOrders();
			if (f->movement.isMoving())
				f->stopMovement();
			f->movementController.stopMovement();
		}
}

// A formation standing without an order turns to face an attack from its flank or rear (WK1's
// manual: "a formation will turn to face an attack"): the members hit in the last 2 s, by enemies
// within 80 m, give the attackers' middle; more than 50° off its front, the formation turns there
// (at most every 4 s, so that it doesn't swing between two attacks). The members then walk to
// their places on the new front; those already fighting keep fighting.
void FormationController::faceAttackers()
{
	Server* server = Server::instance;
	if (!server || formation->movement.isMoving() || formation->orderConfig.getCurrentOrder())
		return;
	const float now = server->timeManager.currentTime;
	std::map<uint32_t, float>& lastTurn = LastTurns();
	if (auto it = lastTurn.find(formation->id); it != lastTurn.end() && now >= it->second && now - it->second < TURN_APART)
		return;
	ServerGameObject* own = formation->getPlayer();
	Vector3 sum;
	int count = 0;
	for (auto& [childType, childList] : formation->children) {
		if (childType.bpClass() != Tags::GAMEOBJCLASS_CHARACTER)
			continue;
		for (CommonGameObject* c : childList) {
			ServerGameObject* member = c->dyncast<ServerGameObject>();
			if ((member->flags & CommonGameObject::fTerminated) || !member->lastHitBy || member->lastHitTime < 0.0f
				|| now - member->lastHitTime > 2.0f || now < member->lastHitTime)
				continue;
			ServerGameObject* attacker = server->findObject(member->lastHitBy);
			if (!attacker || (attacker->flags & CommonGameObject::fTerminated) || attacker->getPlayer() == own)
				continue;
			if ((attacker->position - formation->position).sqlen2xz() > 80.0f * 80.0f)
				continue;
			sum += attacker->position;
			count++;
		}
	}
	if (!count)
		return;
	const Vector3 dir = sum / (float)count - formation->position;
	if (dir.sqlen2xz() < 1.0f)
		return;
	const float want = dm::atan2(dir.x, -dir.z);
	float off = std::fmod(want - formation->orientation.y, 6.2831855f);
	if (off > 3.14159265f) off -= 6.2831855f;
	if (off < -3.14159265f) off += 6.2831855f;
	if (std::abs(off) < 50.0f * 3.14159265f / 180.0f)
		return;
	formation->setOrientation(Vector3(0.0f, want, 0.0f));
	lastTurn[formation->id] = now;
}

Vector3 FormationController::trackPoint(float s) const
{
	const float h = formation->orientation.y;
	const Vector3 forward(dm::sin(h), 0.0f, -dm::cos(h));
	Vector3 from = formation->position;
	from.y = 0.0f;
	auto flat = [](Vector3 v) { v.y = 0.0f; return v; };
	if (s >= 0.0f) {
		// ahead: the path's nodes still to reach (the last is the destination), then on the same way
		Vector3 dir = forward;
		const MovementController& mc = formation->movementController;
		std::vector<Vector3> ahead;
		if (!mc.isPending())
			for (int i = (int)mc.m_pathNodes.size() - 2; i >= 0; i--)
				ahead.push_back(flat(mc.m_pathNodes[i]));
		if (ahead.empty() && formation->movement.isMoving())
			ahead.push_back(flat(formation->movement.getDestination()));
		for (const Vector3& to : ahead) {
			const float len = (to - from).len2xz();
			if (len < 1e-3f)
				continue;
			dir = (to - from) / len;
			if (s <= len)
				return from + dir * s;
			s -= len;
			from = to;
		}
		return from + dir * s;
	}
	float back = -s;
	Vector3 dir = forward * -1.0f;
	for (int i = (int)trail.size() - 1; i >= 0; i--) {
		const Vector3 to = flat(trail[i]);
		const float len = (to - from).len2xz();
		if (len < 1e-3f)
			continue;
		dir = (to - from) / len;
		if (back <= len)
			return from + dir * back;
		back -= len;
		from = to;
	}
	return from + dir * back;
}

void FormationController::seedTrail(float length)
{
	const float h = formation->orientation.y;
	const Vector3 forward(dm::sin(h), 0.0f, -dm::cos(h));
	trail.clear();
	for (int k = (int)std::ceil(length); k >= 1; k--)
		trail.push_back(formation->position - forward * (float)k);
}

void FormationController::recordTrail(float length)
{
	const Vector3 here = formation->position;
	if (!trail.empty() && (here - trail.back()).sqlen2xz() < 1.0f)
		return;
	trail.push_back(here);
	// keep `length` metres (from the newest point back)
	float total = (here - trail.back()).len2xz();
	size_t keepFrom = 0;
	for (size_t i = trail.size() - 1; i > 0; i--) {
		total += (trail[i] - trail[i - 1]).len2xz();
		if (total > length) {
			keepFrom = i - 1;
			break;
		}
	}
	if (keepFrom > 0)
		trail.erase(trail.begin(), trail.begin() + keepFrom);
}

void FormationController::update()
{
	const FormationType type = formationTypeOf(formation);
	Server* server = Server::instance;
	std::vector<ServerGameObject*> members = liveMembers(formation);
	if (members.empty())
		return;

	// standing where its members can't get (a formation moved by its own type's ground, which has
	// no slope limit, before 2026-11-17: the play test's saves have six on a summit plateau, a
	// terrain region of its own ringed by slopes no spearman climbs, their spearmen climbing for
	// good): to the nearest tile of its first member's region, at once. Not while it walks (its
	// walk keeps to its members' ground now, MovementController::startMovement).
	if (server && server->terrain && !formation->movementController.isMoving()) {
		const GameObjBlueprint* climbsLeast = nullptr;
		for (ServerGameObject* m : members)
			if (!climbsLeast || m->blueprint->maxGradient < climbsLeast->maxGradient)
				climbsLeast = m->blueprint;
		const int cls = MovementController::movementClass(climbsLeast);
		const int theirs = MovementController::terrainRegion(cls, (int)(members[0]->position.x / 5.0f), (int)(members[0]->position.z / 5.0f));
		const int tx = (int)(formation->position.x / 5.0f), tz = (int)(formation->position.z / 5.0f);
		if (theirs >= 0 && MovementController::terrainRegion(cls, tx, tz) != theirs) {
			// rings of tiles outwards, the nearest tile centre of the members' region
			float best = -1.0f;
			Vector3 at;
			for (int r = 1; r <= 40 && best < 0.0f; r++)
				for (int dz = -r; dz <= r; dz++)
					for (int dx = -r; dx <= r; dx++) {
						if (std::abs(dx) != r && std::abs(dz) != r)
							continue;
						if (MovementController::terrainRegion(cls, tx + dx, tz + dz) != theirs)
							continue;
						const Vector3 c((tx + dx) * 5.0f + 2.5f, 0.0f, (tz + dz) * 5.0f + 2.5f);
						const float d = (c - formation->position).sqlen2xz();
						if (best < 0.0f || d < best) {
							best = d;
							at = c;
						}
					}
			if (best >= 0.0f) {
				at.y = server->terrain->getHeightEx(at.x, at.z, climbsLeast->canWalkOnWater());
				formation->setPosition(at);
			}
		}
	}

	// members gone (dead, left): their places stay empty, but an Orb closes up; a formation that had
	// formed up and has fewer than 8 left disbands (WKB.exe 0x54f1d0)
	bool lost = false;
	for (auto it = slotOf.begin(); it != slotOf.end();) {
		const bool here = std::any_of(members.begin(), members.end(), [&](auto* m) { return m->id == it->first; });
		if (!here) {
			it = slotOf.erase(it);
			lost = true;
		}
		else
			++it;
	}
	if (lost && formed && (int)members.size() < MIN_MEMBERS) {
		pendingDisbands.emplace_back(formation);
		formed = false;
		return;
	}
	const bool marching = formation->movement.isMoving();
	if (!marching) {
		wasMarching = false;
		holding = false;
	}
	// wkbai's own: WKB.exe never turns a formation to face an attack (docs/re/combat.md), so only
	// with "formationsFaceAttacks"
	static const bool faceAttacks = g_settings.value<bool>("formationsFaceAttacks", false);
	if (faceAttacks)
		faceAttackers();
	// a form-up: the first time, a member without a place (joined), an Orb that lost one, or a turn
	// while standing (a facing order, an attack from the flank)
	const bool joined = std::any_of(members.begin(), members.end(), [&](auto* m) { return !slotOf.count(m->id); });
	const float nowTime = Server::instance ? Server::instance->timeManager.currentTime : 0.0f;
	bool turned = false;
	if (!marching && std::abs(wrapAngle(formation->orientation.y - slotHeading)) > 0.35f) {
		if (headingOffSince < 0.0f)
			headingOffSince = nowTime;
		turned = nowTime - headingOffSince >= 0.5f;
	}
	else
		headingOffSince = -1.0f;
	if (!formed || joined || (lost && type == FormationType::Orb) || layoutOf != formation->blueprint
		|| (reformWanted && !marching) || turned) {
		headingOffSince = -1.0f;
		reformWanted = false;
		distorted = false;
		formUp();
	}

	const auto places = placesOf(formation, slotCount);
	const FormationItems& items = formationItems();
	const float maxRel = itemOr(formation, items.maxRel, 1.0f), minRel = itemOr(formation, items.minRel, 0.0f);
	const float formSpeed = marching && !holding ? formation->currentSpeed : 0.0f;
	// Marching, every member travels the formation's one track at its row's distance behind the
	// front, shifted sideways by its file (WKB.exe 0x5503d0 with the path at F+0x300): the rear rows
	// turn where the front turned, not all at once round the formation's middle. The corners are
	// rounded (the original's arcs, 0x43a1d0: radius +- across): the sideways direction is the
	// track's over +- half the formation's width (at least 2 m), so the outer file swings wide and
	// the inner one doesn't walk backwards.
	float halfWidth = 2.0f, depth = 0.0f;
	for (const auto& p : places) {
		halfWidth = std::max(halfWidth, std::abs(p.first));
		depth = std::max(depth, p.second);
	}
	// the corners' radius: WKB.exe 0x54f710 smooths the formation's path with arcs of half its width
	// + 5.1 m; the sideways direction taken over a stretch of 0.8 of that before and after gives
	// about that radius on a right angle
	const float cornerHalf = 0.8f * (halfWidth + 5.1f);
	const float trackLength = depth + 2.0f * cornerHalf + 10.0f;
	if (formSpeed <= 0.0f)
		trailActive = false;
	else {
		if (!trailActive) {
			seedTrail(trackLength);
			trailActive = true;
		}
		recordTrail(trackLength);
	}
	// the layout's x axis in the world for a heading (the formation's matrix decides its sign)
	float rightSign = 1.0f;
	{
		const Matrix m = formation->getWorldMatrix();
		const Vector3 rx = Vector3(1, 0, 0).transform(m) - Vector3(0, 0, 0).transform(m);
		const float h = formation->orientation.y;
		if (rx.x * dm::cos(h) + rx.z * dm::sin(h) < 0.0f)
			rightSign = -1.0f;
	}
	auto trackPlace = [&](const std::pair<float, float>& p, float ahead, const ServerGameObject* member) {
		const float s = -p.second + ahead;
		const Vector3 c = trackPoint(s);
		Vector3 t = (trackPoint(s + cornerHalf) - trackPoint(s - cornerHalf)).normal2xz();
		if (t.sqlen2xz() < 0.5f)
			t = Vector3(dm::sin(formation->orientation.y), 0.0f, -dm::cos(formation->orientation.y));
		Vector3 v = c + Vector3(-t.z, 0.0f, t.x) * (p.first * rightSign);
		if (Server* srv = Server::instance; srv && srv->terrain) {
			const auto [w, h] = srv->terrain->getPlayableArea();
			v.x = std::clamp(v.x, 1.0f, std::max(1.0f, w - 1.0f));
			v.z = std::clamp(v.z, 1.0f, std::max(1.0f, h - 1.0f));
			v.y = srv->terrain->getHeightEx(v.x, v.z, member && member->blueprint->canWalkOnWater());
		}
		return v;
	};
	// the middle of the places (an Orb's members face away from it)
	Vector3 centre(0, 0, 0);
	for (const auto& p : places)
		centre += Vector3(p.first, 0, p.second);
	if (!places.empty())
		centre = (centre / (float)places.size()).transform(formation->getWorldMatrix());

	// The order's end facing (a right-drag): WKB.exe makes it the path's last pose (Task_Move
	// 0x50b4c0 -> 0x55e500), so the block wheels into it as it marches in instead of turning and
	// forming up again at the end. Here: on the last stretch (the corner radius, or as long as the
	// turn takes at the wheeling rate) the places are the layout's at the formation's heading, which
	// steer turns to the end facing.
	wheelingIn = false;
	if (formSpeed > 0.0f) {
		Vector3 face;
		bool hasFace = false;
		if (Order* order = formation->orderConfig.getCurrentOrder())
			for (int i = std::max(0, order->currentTask); i < (int)order->tasks.size(); i++)
				if (auto* ft = dynamic_cast<FaceTowardsTask*>(order->tasks[i].get()); ft && ft->hasFaceTo && !ft->target) {
					face = ft->faceTo;
					hasFace = true;
					break;
				}
		const MovementController& mc = formation->movementController;
		if (hasFace && !mc.isPending() && !mc.m_pathNodes.empty()) {
			const Vector3 end = mc.m_pathNodes.front();
			float remaining = 0.0f;
			Vector3 from = formation->position;
			for (int i = (int)mc.m_pathNodes.size() - 2; i >= 0; i--) {
				remaining += (mc.m_pathNodes[i] - from).len2xz();
				from = mc.m_pathNodes[i];
			}
			const Vector3 dir = face - end;
			if (dir.sqlen2xz() > 0.01f) {
				const float heading = dm::atan2(dir.x, -dir.z);
				const float turn = std::abs(wrapAngle(heading - formation->orientation.y));
				if (remaining < std::max(halfWidth + 5.1f, turn * halfWidth + 1.0f)) {
					wheelingIn = true;
					wheelHeading = heading;
				}
			}
		}
	}

	// Distortion (WKB.exe 0x547b70, 0x552640, 0x552700): a member on an order of its own (a fight)
	// is out of its place; the first one stops the formation's march; the others (not in an Orb) shift
	// by the displaced members' displacements, each weighted by 1 / its squared distance between
	// their places (sum w * (pos - place) / (sum w + 0.01)); with none left out of place everyone
	// walks back to their places.
	std::vector<std::pair<Vector3, Vector3>> displaced; // (place, where it is)
	if (type != FormationType::Orb)
		for (ServerGameObject* member : members) {
			if (!member->orderConfig.getCurrentOrder())
				continue;
			auto it = slotOf.find(member->id);
			if (it != slotOf.end() && it->second < (int)places.size())
				displaced.emplace_back(worldPlace(formation, places[it->second], member), member->position);
		}
	if (!displaced.empty() && !distorted) {
		distorted = true;
		if (marching && !holding) {
			const Order* order = formation->orderConfig.getCurrentOrder();
			static uint64_t of = 0; // (the serial: another game set can be made at the same address)
			static int moveOrder = -1;
			if (server && of != server->gameSet->serial) {
				of = server->gameSet->serial;
				moveOrder = server->gameSet->orders.names.getIndex("Move");
			}
			if (order && order->blueprint->bpid == moveOrder)
				pendingHalts.emplace_back(formation);
		}
	}
	else if (displaced.empty())
		distorted = false;

	for (ServerGameObject* member : members) {
		if (member->orderConfig.getCurrentOrder() != nullptr)
			continue;
		auto it = slotOf.find(member->id);
		if (it == slotOf.end() || it->second >= (int)places.size())
			continue;
		Vector3 slot = formSpeed > 0.0f && !wheelingIn ? trackPlace(places[it->second], 0.0f, member) : worldPlace(formation, places[it->second], member);
		if (distorted && formSpeed <= 0.0f && !displaced.empty()) {
			float sumW = 0.0f;
			Vector3 shift(0, 0, 0);
			for (const auto& [place, at] : displaced) {
				const float r2 = std::max((place - slot).sqlen2xz(), 0.25f);
				const float w = 1.0f / r2;
				sumW += w;
				shift += (at - place) * w;
			}
			shift = shift / (sumW + 0.01f);
			shift.y = 0.0f;
			slot += shift;
			if (server && server->terrain)
				slot.y = server->terrain->getHeightEx(slot.x, slot.z, member->blueprint->canWalkOnWater());
		}
		const float d = std::sqrt((member->position - slot).sqlen2xz());
		// marching, the member keeps pace with its place (WKB.exe 0x5503d0): a little faster the
		// farther behind, between the formation's minimum and maximum relative speeds, never above
		// its own speed; it aims a second ahead of its place so that it walks on rather than stop
		// and start at every step
		Vector3 target = slot;
		if (formSpeed > 0.0f) {
			// two seconds ahead on its own line of the track (round the corners); turning into the
			// end facing, two seconds ahead along the formation's way
			if (wheelingIn) {
				target = slot + formation->movement.getDirection() * (2.0f * formSpeed);
				target.y = slot.y;
			}
			else
				target = trackPlace(places[it->second], 2.0f * formSpeed, member);
			// how far the member is behind its place along the march (ahead of it: below 0): behind,
			// it walks faster, ahead slower, within the formation's relative speeds
			const Vector3 way = (target - slot).normal2xz();
			const float behind = (slot.x - member->position.x) * way.x + (slot.z - member->position.z) * way.z;
			const float v = member->baseSpeed();
			const float want = formSpeed * std::clamp(1.0f + behind / 3.0f, std::max(minRel, 0.5f), std::max(maxRel, 1.0f) + 0.5f);
			member->formationPace = v > 0.0f ? std::clamp(std::round(want / v * 20.0f) / 20.0f, 0.3f, 1.0f) : 1.0f;
		}
		// The members walk to their places (with their walking animation, around obstacles)
		// instead of being put there. A new walk starts only when the place has moved on from where
		// the member is heading, so that the paths aren't recomputed every tick.
		// Marching, the next walk starts before this one ends (a second's walk short of its end): a
		// member that reached its point stopped for a step, with the standing animation, and slid on
		// along with the formation in it.
		constexpr float ARRIVED = 0.6f, RETARGET = 1.5f;
		const bool moving = member->movementController.isMoving();
		if (d > ARRIVED || formSpeed > 0.0f) {
			const Vector3& asked = member->movementController.getRequestedDestination();
			// a member standing although it asked for this place already: its search found no way
			// there (a place up a slope it can't climb, in water, in a wall) or ended short. It
			// asks again once a second, by its id, not every step: 65 members of two formations
			// round a scout on a hilltop asked 20 times a second each, all game long (the AI play
			// test's PERFORMANCE save, 2026-11-16). From the saved request and the clock alone, so a
			// loaded game asks at the same steps.
			const bool askedHere = (asked - target).sqlen2xz() <= RETARGET * RETARGET;
			const bool retryDue = !server || ((uint32_t)(server->timeManager.currentTime * 20.0f + 0.5f) + member->id) % 20 == 0;
			if ((!moving && (!askedHere || retryDue)) || (moving && !askedHere)
				|| (formSpeed > 0.0f && (asked - member->position).sqlen2xz() < formSpeed * formSpeed)) {
				extern uint64_t g_formationWalks;
				g_formationWalks++;
				member->movementController.startMovement(target);
			}
		}
		else if (!marching || holding) {
			// in place, and the formation stands: stop, facing its way (an Orb's outwards)
			if (moving)
				member->movementController.stopMovement();
			member->formationPace = 1.0f;
			float face = formation->orientation.y;
			if (type == FormationType::Orb && (slot - centre).sqlen2xz() > 0.25f)
				face = dm::atan2(slot.x - centre.x, -(slot.z - centre.z));
			if (member->orientation.y != face)
				member->setOrientation(Vector3(0, face, 0));
		}
	}
}
