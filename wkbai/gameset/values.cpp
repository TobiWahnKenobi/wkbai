// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "../Model.h"
#include "../util/ScriptProfile.h"
#include "../util/DetMath.h"
#include "GameObjBlueprint.h"
#include "values.h"
#include "gameset.h"
#include "../util/GSFileParser.h"
#include "../tags.h"
#include "../util/util.h"
#include <string>
#include "finder.h"
#include <algorithm>
#include "../server.h"
#include "../client.h"
#include "CommonEval.h"
#include "position.h"
#include "ScriptContext.h"
#include "../terrain.h"
#include "../Pathfinding.h"
#include "KeywordStubs.h"
#include "Commission.h"
#include "../AIController.h"
#include "../MovementController.h"
#include <unordered_set>
#include <map>
#include <set>
#include <tuple>
#include "../util/SimRandom.h"
#include "../NNSearch.h"

namespace {
	float RandomFromZeroToOne(ScriptContext* ctx) { return (float)(ScriptRand(ctx) & 0xFFFF) / 32768.0f; }
}

//namespace Script
//{

float ValueDeterminer::fail(ScriptContext* ctx) {
	ferr("Invalid value determiner call from %s", ctx->gameState->getProgramName());
	return 0.0f;
}

struct ValueUnknown : ValueDeterminer {
	std::string name;
	virtual float eval(ScriptContext* ctx) override { ferr("Unknown value determiner %s called from the %s!", name.c_str(), ctx->gameState->getProgramName()); return 0.0f; }
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {}
	ValueUnknown(const std::string& name) : name(name) {}
};

// Known keyword without an implementation yet, see KeywordStubs.h
struct ValueStub : ValueDeterminer {
	KeywordStubArgs args;
	virtual float eval(ScriptContext* ctx) override { args.warnOnce(); return 0.0f; }
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override { args.parse(gsf, gs); }
	ValueStub(const std::string& name, const char* signature) : args(name, signature) {}
};

struct ValueConstant : ValueDeterminer {
	float value;
	virtual float eval(ScriptContext* ctx) override { return value; }
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override { value = gsf.nextFloat(); }
	ValueConstant() {}
	ValueConstant(float value) : value(value) {}
};

struct ValueItemValue : ValueDeterminer {
	int item;
	std::unique_ptr<ObjectFinder> finder;
	float eval(ScriptContext *ctx) override {
		if (CommonGameObject* obj = finder->getFirst(ctx))
			return obj->getItem(item);
		return 0.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		item = gs.items.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
	ValueItemValue() {}
	ValueItemValue(int item, ObjectFinder *finder) : item(item), finder(finder) {}
};

struct ValueObjectId_WKO : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder1, finder2;
	virtual float eval(ScriptContext* ctx) override {
		CommonGameObject* obj1 = finder1->getFirst(ctx);
		CommonGameObject* obj2 = finder2->getFirst(ctx);
		if (obj1 && obj2)
			return (obj1 == obj2) ? 1.0f : 0.0f;
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder1.reset(ReadFinder(gsf, gs));
		finder2.reset(ReadFinder(gsf, gs));
	}
};

struct ValueObjectId_Battles : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (CommonGameObject *obj = finder->getFirst(ctx))
			return (float)obj->id;
		return 0.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
	ValueObjectId_Battles() {}
	ValueObjectId_Battles(ObjectFinder *finder) : finder(finder) {}
};

struct ValueObjectClass : ValueDeterminer {
	int objclass;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		auto vec = finder->eval(ctx);
		return !vec.empty() && std::all_of(vec.begin(), vec.end(), [this](CommonGameObject *obj) {return obj->blueprint->bpClass == objclass; });
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		objclass = Tags::GAMEOBJCLASS_tagDict.getTagID(gsf.nextString().c_str());
		finder.reset(ReadFinder(gsf, gs));
	}
	ValueObjectClass() {}
	ValueObjectClass(int objclass, ObjectFinder *finder) : objclass(objclass), finder(finder) {}
};

struct ValueEquationResult : ValueDeterminer {
	int equation;
	std::unique_ptr<ObjectFinder> finder;
	// the farmers' harvest (Farming.cpp: each turn of the hoe adds this much "Food"): nothing
	// while the fields lie fallow (wkbai's seasons: winter); their food support (Economic
	// Manager.cpp "Support by Total Farmers"): cut in winter (ServerEnvironment::supportScale)
	bool farming = false, support = false;
	virtual float eval(ScriptContext* ctx) override {
		CommonGameObject *obj = finder->getFirst(ctx);
		if (!obj) return 0.0f;
		if (farming && ctx->gameState == Server::instance && Server::instance->environment.fieldsFallow()) {
			Server::instance->environment.stats.fallowHarvests++;
			return 0.0f;
		}
		auto _ = ctx->changeSelf(obj);
		ScriptMark mark(ScriptMarks::VALUE, ctx->gameState->gameSet->equations[equation]);
		const float v = ctx->gameState->gameSet->equations[equation]->eval(ctx);
		// (never quite 0: "Food, Less Penalty" divides the consumption by it, and a harsh winter's
		// 0 gave Food 0 x infinity = NaN; this small a support takes all the food delivered)
		if (support && ctx->gameState == Server::instance && Server::instance->environment.fieldsFallow())
			return std::max(v * Server::instance->environment.supportScale(), 0.001f);
		// the farmland the annual flood covered (Climate.h, river oasis): more for a year
		if (farming && ctx->gameState == Server::instance) {
			const float f = Server::instance->environment.harvestFactor(obj->position);
			if (f != 1.0f) {
				Server::instance->environment.stats.fertileHarvests++;
				return v * f;
			}
		}
		return v;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		equation = gs.equations.readIndex(gsf);
		farming = equation != -1 && equation == gs.equations.names.getIndex("My Farming ability on this type of Terrain");
		support = equation != -1 && (equation == gs.equations.names.getIndex("Support by Total Farmers by Player")
			|| equation == gs.equations.names.getIndex("Support by Total Farmers"));
		finder.reset(ReadFinder(gsf, gs));
	}
	//ValueEquationResult() {}
	//ValueEquationResult(int equation, ObjectFinder *finder) : equation(equation), finder(finder) {}
};

// MIN_EQUATION_RESULT, MAX_EQUATION_RESULT, TOTAL_EQUATION_RESULT <equation> <finder>: the
// equation with each found object as self, the least, greatest or sum (0 when none; mods)
struct ValueEquationResultOver : ValueDeterminer {
	enum Kind { MIN, MAX, TOTAL } kind;
	int equation;
	std::unique_ptr<ObjectFinder> finder;
	ValueEquationResultOver(Kind kind) : kind(kind) {}
	virtual float eval(ScriptContext* ctx) override {
		float result = 0.0f;
		bool first = true;
		for (CommonGameObject* obj : finder->eval(ctx)) {
			auto _ = ctx->changeSelf(obj);
			ScriptMark mark(ScriptMarks::VALUE, ctx->gameState->gameSet->equations[equation]);
			const float v = ctx->gameState->gameSet->equations[equation]->eval(ctx);
			if (kind == TOTAL) result += v;
			else if (first || (kind == MIN ? v < result : v > result)) result = v;
			first = false;
		}
		return result;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		equation = gs.equations.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueIsSubsetOf : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fnd_sub, fnd_super;
	virtual float eval(ScriptContext* ctx) override {
		auto sub = fnd_sub->eval(ctx);
		auto super = fnd_super->eval(ctx);
		if (sub.empty() || super.empty())
			return 0.0f;
		for (auto *obj : sub)
			if (std::find(super.begin(), super.end(), obj) == super.end())
				return 0.0f;
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		fnd_sub.reset(ReadFinder(gsf, gs));
		fnd_super.reset(ReadFinder(gsf, gs));
	}
};

struct ValueNumObjects : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		return (float)finder->eval(ctx).size();
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

// CAMPAIGN_FLAG "<name>" (wkbai, step 17.11): a named flag of the campaign (SET_CAMPAIGN_FLAG,
// carried from the missions won before), 0 when it was never set. The server's only.
struct ValueCampaignFlag : ValueDeterminer {
	std::string name;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		const auto& flags = ((SrvScriptContext*)ctx)->server->campaignFlags;
		auto it = flags.find(name);
		return it == flags.end() ? 0.0f : it->second;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { name = gsf.nextString(true); }
};

// UNITS_NEAR_POSITION <players> <position> <radius> (wkbai, step 17.11; mission.json's "near"):
// the characters of the players found that stand within radius metres of the position, measured
// on the ground (x and z). The server's only; the objects visited in the tree's order.
struct ValueUnitsNearPosition : ValueDeterminer {
	std::unique_ptr<ObjectFinder> players;
	std::unique_ptr<PositionDeterminer> position;
	std::unique_ptr<ValueDeterminer> radius;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		const Vector3 at = position->eval(ctx).position;
		const float r = radius->eval(ctx);
		const float r2 = r * r;
		int count = 0;
		auto walk = [&](CommonGameObject* obj, auto& self) -> void {
			for (const auto& [type, list] : obj->children)
				for (CommonGameObject* child : list) {
					if (child->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && !(child->flags & CommonGameObject::fTerminated)) {
						const float dx = child->position.x - at.x, dz = child->position.z - at.z;
						const float d2 = dx * dx + dz * dz;
						if (d2 <= r2)
							count++;
					}
					self(child, self);
				}
		};
		for (CommonGameObject* p : players->eval(ctx))
			if (CommonGameObject* player = p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? p : p->getPlayer())
				walk(player, walk);
		return (float)count;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		players.reset(ReadFinder(gsf, gs));
		position.reset(PositionDeterminer::createFrom(gsf, gs));
		radius.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ValueCanReach : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<PositionDeterminer> source;
	virtual float eval(ScriptContext* ctx) override {
		// everything is reachable from anywhere for now
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		finder.reset(ReadFinder(gsf, gs));
		source.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

struct ValueIsAccessible : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder1, finder2;
	virtual float eval(ScriptContext* ctx) override {
		// everything is reachable from anywhere for now
		return 1.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder1.reset(ReadFinder(gsf, gs));
		finder2.reset(ReadFinder(gsf, gs));
	}
};

struct ValueHasAppearance : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	int appear;
	virtual float eval(ScriptContext* ctx) override {
		for (CommonGameObject *obj : finder->eval(ctx))
			if (obj->appearance != appear)
				return 0.0f;
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		finder.reset(ReadFinder(gsf, gs));
		appear = gs.appearances.readIndex(gsf);
	}
};

struct ValueSamePlayer : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fnd1, fnd2;
	virtual float eval(ScriptContext* ctx) override {
		auto vec1 = fnd1->eval(ctx);
		auto vec2 = fnd2->eval(ctx);
		if (vec1.empty() || vec2.empty()) return 0.0f;
		for (CommonGameObject *b : vec2) {
			CommonGameObject *bp = b->getPlayer();
			if (std::find_if(vec1.begin(), vec1.end(), [&bp](CommonGameObject * a) {return a->getPlayer() == bp;}) == vec1.end())
				return 0.0f;
		}
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		fnd1.reset(ReadFinder(gsf, gs));
		fnd2.reset(ReadFinder(gsf, gs));
	}
};

struct ValueObjectType : ValueDeterminer {
	const GameObjBlueprint *type;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		auto vec = finder->eval(ctx);
		if (vec.empty()) return 0.0f;
		for (auto *obj : vec)
			if (obj->blueprint != type)
				return 0.0f;
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		type = gs.readObjBlueprintPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueDistanceBetween : ValueDeterminer {
	bool takeHorizontal, takeVertical;
	// DISTANCE_BETWEEN_INCLUDING_RADIUS: less both objects' sizes (BOUNDING_VOLUME), not below 0
	bool includeRadius = false;
	std::unique_ptr<ObjectFinder> fnd1, fnd2;
	Vector3 centre(const ObjectFinderResult& vec) {
		if (vec.empty()) return {};
		Vector3 sum;
		for (CommonGameObject* obj : vec)
			sum += obj->position;
		return sum / (float)vec.size();
	}
	virtual float eval(ScriptContext* ctx) override {
		const auto a = fnd1->eval(ctx), b = fnd2->eval(ctx);
		Vector3 v = centre(a) - centre(b);
		float dist = 0.0f;
		if (takeHorizontal) dist += v.x * v.x + v.z * v.z;
		if (takeVertical) dist += v.y * v.y;
		if (includeRadius) {
			auto radius = [](const ObjectFinderResult& vec) { return vec.empty() ? 0.0f : vec[0]->blueprint->boundingRadius; };
			return std::max(0.0f, std::sqrt(dist) - radius(a) - radius(b));
		}
		return std::sqrt(dist);
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		auto tag = gsf.nextString();
		if (tag == "HORIZONTAL")	{ takeHorizontal = true;  takeVertical = false; }
		else if (tag == "3D")		{ takeHorizontal = true;  takeVertical = true; }
		else if (tag == "VERTICAL")	{ takeHorizontal = false; takeVertical = true; }
		fnd1.reset(ReadFinder(gsf, gs));
		fnd2.reset(ReadFinder(gsf, gs));
	}
};

struct ValueValueTagInterpretation : ValueDeterminer {
	int valueTag;
	std::unique_ptr<ObjectFinder> fnd;
	virtual float eval(ScriptContext* ctx) override {
		CommonGameObject *obj = fnd->getFirst(ctx);
		if (!obj) return 0.0f;
		// TODO: Type specific interpretations
		ValueDeterminer* vd = nullptr;
		auto it = obj->blueprint->mappedValueTags.find(valueTag);
		if (it != obj->blueprint->mappedValueTags.end())
			vd = it->second;
		else
			vd = ctx->gameState->gameSet->valueTags[valueTag].get();
		if (!vd) return 0.0f;
		ScriptMark mark(ScriptMarks::VALUE, vd);
		auto _ = ctx->changeSelf(obj);
		return vd->eval(ctx);
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		valueTag = gs.valueTags.readIndex(gsf);
		fnd.reset(ReadFinder(gsf, gs));
	}
};

// DIPLOMATIC_STATUS_IS <status> <finder> <finder>: every pair of the two finders' players is at
// exactly that status (mods; DIPLOMATIC_STATUS_AT_LEAST below is at that status or friendlier)
struct ValueDiplomaticStatusIs : ValueDeterminer {
	int status;
	std::unique_ptr<ObjectFinder> a, b;
	virtual float eval(ScriptContext* ctx) override {
		auto objlist1 = a->eval(ctx);
		auto objlist2 = b->eval(ctx);
		if (objlist1.empty() || objlist2.empty())
			return 0.0f;
		for (auto* obj1 : objlist1)
			for (auto* obj2 : objlist2)
				if (ctx->gameState->getDiplomaticStatus(obj1->getPlayer(), obj2->getPlayer()) != status)
					return 0.0f;
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		status = gs.diplomaticStatuses.readIndex(gsf);
		a.reset(ReadFinder(gsf, gs));
		b.reset(ReadFinder(gsf, gs));
	}
};

struct ValueDiplomaticStatusAtLeast : ValueDeterminer {
	int status;
	std::unique_ptr<ObjectFinder> a, b;
	virtual float eval(ScriptContext* ctx) override {
		auto objlist1 = a->eval(ctx);
		auto objlist2 = b->eval(ctx);
		if (objlist1.empty() || objlist2.empty())
			return 0.0f; // TODO: WARNING
		for (auto* obj1 : objlist1) {
			for (auto* obj2 : objlist2) {
				if (ctx->gameState->getDiplomaticStatus(obj1->getPlayer(), obj2->getPlayer()) > status)
					return 0.0f;
			}
		}
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		status = gs.diplomaticStatuses.readIndex(gsf);
		a.reset(ReadFinder(gsf, gs));
		b.reset(ReadFinder(gsf, gs));
	}
};

// ARE_ASSOCIATED <a> <category> <b>: whether every a is an associate of every b in that category
// (b did REGISTER_ASSOCIATES b <category> a), as WKB.exe's VD_Are_Associated (0x454900): each a's
// associators must include each b; an a without any is 0, no a at all is 1. wkbre2 checked the
// other way round, so "Not the Village I Collect From" let carts deliver to their own village.
bool FinderFailsWhenEmpty(const ObjectFinder* finder); // finder.cpp

struct ValueAreAssociated : ValueDeterminer {
	int category;
	std::unique_ptr<ObjectFinder> a, b;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		const auto as = a->eval(ctx), bs = b->eval(ctx);
		// WKB.exe 0x454900: 0 when either finder fails, and FINDER_TARGET fails when there is no
		// target (0x450880); other finders that find nothing leave a vacuous 1. The Formation
		// Army's "I Am Not Already Attacking A Victim Of My Controller" (IS_ZERO ARE_ASSOCIATED
		// FINDER_TARGET "Victims" FINDER_CONTROLLER) gave an idle member "already attacking": only
		// the 3 primary attackers of a formation fought, the rest stood (the play test's wedge).
		if ((as.empty() && FinderFailsWhenEmpty(a.get())) || (bs.empty() && FinderFailsWhenEmpty(b.get())))
			return 0.0f;
		for (CommonGameObject* x : as) {
			auto& associators = ((ServerGameObject*)x)->associators;
			auto it = associators.find(category);
			if (it == associators.end())
				return 0.0f;
			for (CommonGameObject* y : bs)
				if (!it->second.count((ServerGameObject*)y))
					return 0.0f;
		}
		return 1.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		a.reset(ReadFinder(gsf, gs));
		category = gs.associations.readIndex(gsf);
		b.reset(ReadFinder(gsf, gs));
	}
};

struct ValueBlueprintItemValue : ValueDeterminer {
	int item;
	const GameObjBlueprint *type;
	virtual float eval(ScriptContext* ctx) override {
		if (!type)
			return 0.0f;
		auto it = type->startItemValues.find(item);
		if (it != type->startItemValues.end())
			return it->second;
		else return 0.0f;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		item = gs.items.readIndex(gsf);
		type = gs.readObjBlueprintPtr(gsf);
	}
};

struct ValueTotalItemValue : ValueDeterminer {
	int item;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		float sum = 0.0f;
		for (CommonGameObject* obj : finder->eval(ctx))
			sum += obj->getItem(item);
		return sum;
	}
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		item = gs.items.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueIsIdle : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		auto vec = finder->eval(ctx);
		return std::all_of(vec.begin(), vec.end(), [](CommonGameObject* obj) {return ((ServerGameObject*)obj)->orderConfig.orders.empty(); });
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueFinderResultsCount : ValueDeterminer {
	int ofd;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		CommonGameObject* obj = finder->getFirst(ctx);
		if (!obj) return 0.0f;
		auto _ = ctx->changeSelf(obj);
		ScriptMark mark(ScriptMarks::FINDER, Server::instance->gameSet->objectFinderDefinitions[ofd]);
		return (float)Server::instance->gameSet->objectFinderDefinitions[ofd]->eval(ctx).size();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		ofd = gs.objectFinderDefinitions.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueHasDirectLineOfSightTo : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder1;
	std::unique_ptr<PositionDeterminer> pos;
	std::unique_ptr<ObjectFinder> finder2;

	virtual float eval(ScriptContext* ctx) override {
		auto* sourceObj = finder1->getFirst(ctx);
		auto* targetObj = finder2->getFirst(ctx);
		if (!targetObj)
			return 0.0f;

		// As WKB.exe's VD_Has_Direct_Line_Of_Sight_To (0x460930): from the firing point to the
		// target's position raised by its full height (0x5c1ea0; here its model's), blocked by the
		// ground itself (sampled along the line every metre, 0x60f900's segment test) and by the
		// buildings on the tiles it crosses but those missiles pass (IGNORE_ALL_MISSILE_COLLISION),
		// the shooter's, the target and what the shooter stands in
		Vector3 startPos = pos->eval(ctx).position;
		float height = 2.0f;
		if (Model* model = targetObj->blueprint->getModel(targetObj->subtype, targetObj->appearance, targetObj->animationIndex, targetObj->animationVariant)) {
			const Vector3 centre = model->getSphereCenter().transform(targetObj->getWorldMatrix());
			height = std::max(1.0f, 2.0f * (centre.y - targetObj->position.y));
		}
		Vector3 endPos = targetObj->position + Vector3(0, height, 0);

		auto* terrain = ctx->gameState->terrain;
		auto [trnWidth, trnHeight] = terrain->getNumPlayableTiles();
		const CommonGameObject* container = sourceObj ? sourceObj->parent : nullptr;

		// the ground
		const Vector3 line = endPos - startPos;
		const float len = line.len3();
		const int samples = std::max(1, (int)std::ceil(len));
		for (int i = 1; i < samples; i++) {
			const Vector3 p = startPos + line * ((float)i / samples);
			if (p.y < terrain->getHeight(p.x, p.z))
				return 0.0f;
		}

		auto pred = [&](Pathfinding::PFPos pos) {
			if (!(pos.x >= 0 && pos.x < trnWidth && pos.z >= 0 && pos.z < trnHeight))
				return true;
			const auto& tile = ctx->gameState->tiles[pos.z * trnWidth + pos.x];
			const auto* owningBuilding = tile.building.getFrom(ctx->gameState);
			return owningBuilding && owningBuilding != sourceObj && owningBuilding != targetObj && owningBuilding != container
				&& !tile.buildingPassable && !owningBuilding->blueprint->ignoreAllMissileCollision;
		};

		auto intersectingTile = Pathfinding::SegmentTraversal(startPos.x / 5.0f, startPos.z / 5.0f, endPos.x / 5.0f, endPos.z / 5.0f, pred);
		return !intersectingTile.has_value();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder1.reset(ReadFinder(gsf, gs));
		pos.reset(PositionDeterminer::createFrom(gsf, gs));
		finder2.reset(ReadFinder(gsf, gs));
	}
};

struct ValueWaterBeneath : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		CommonGameObject* obj = finder->getFirst(ctx);
		int tx = (int)(obj->position.x / 5.0f), tz = (int)(obj->position.z / 5.0f);
		if (auto* tile = ctx->gameState->terrain->getPlayableTile(tx, tz)) {
			if (tile->fullOfWater)
				return 1.0f;
		}
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

// ANGLE_BETWEEN <HORIZONTAL|VERTICAL|3D> <a> <b>: the angle from a's facing to the direction
// from a to b, in half turns (-1..1), as WKB.exe's VD_Angle_Between (0x453dc0). HORIZONTAL: in
// the ground plane, signed by the side b is on; VERTICAL: a's facing's elevation less the
// direction's (each as sign(y) dm::acos(1 - |y|)), so it is above 0 when a is higher than b (the game
// set's height bonuses); 3D: the angle between the two in space. 0 when a and b are at one place.
struct ValueAngleBetween : ValueDeterminer {
	int mode = 0; // 0: HORIZONTAL, 1: VERTICAL, 2: 3D (the original's order)
	std::unique_ptr<ObjectFinder> a, b;
	virtual float eval(ScriptContext* ctx) override {
		CommonGameObject* oa = a->getFirst(ctx);
		CommonGameObject* ob = b->getFirst(ctx);
		if (!oa || !ob)
			return 0.0f;
		Vector3 diff = ob->position - oa->position;
		if (diff.x == 0.0f && diff.y == 0.0f && diff.z == 0.0f)
			return 0.0f;
		// a's facing: the yaw as setOrientation takes it (dm::atan2(x, -z)), the pitch from orientation.x
		const float yaw = oa->orientation.y, pitch = oa->orientation.x;
		Vector3 facing(dm::sin(yaw) * dm::cos(pitch), -dm::sin(pitch), -dm::cos(yaw) * dm::cos(pitch));
		if (mode == 1) {
			const Vector3 dir = diff.normal();
			auto elevation = [](float y) { return y > 0.0f ? dm::acos(1.0f - y) : -dm::acos(std::min(1.0f, 1.0f + y)); };
			return (elevation(facing.y) - elevation(dir.y)) / 3.14159265f;
		}
		if (mode == 0) {
			facing.y = 0.0f;
			diff.y = 0.0f;
			if (diff.x == 0.0f && diff.z == 0.0f)
				return 0.0f;
			facing = facing.normal();
		}
		const Vector3 dir = diff.normal();
		const float dot = std::clamp(facing.x * dir.x + facing.y * dir.y + facing.z * dir.z, -1.0f, 1.0f);
		const float angle = dm::acos(dot);
		// the side: the up part of facing x dir
		return ((facing.z * dir.x - facing.x * dir.z) < 0.0f ? -angle : angle) / 3.14159265f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		const std::string tag = gsf.nextString();
		mode = (tag == "VERTICAL") ? 1 : (tag == "3D") ? 2 : 0;
		a.reset(ReadFinder(gsf, gs));
		b.reset(ReadFinder(gsf, gs));
	}
};

struct ValueIsMusicPlaying : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		CommonGameObject* obj = finder->getFirst(ctx);
		if (!obj) return 0.0f;
		ServerGameObject* player = (ServerGameObject*)obj->getPlayer();
		return player->isMusicPlaying ? 1.0f : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueCurrentlyDoingOrder : ValueDeterminer {
	int category;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (ctx->isServer()) {
			SrvScriptContext* sctx = (SrvScriptContext*)ctx;
			auto vec = finder->eval(sctx);
			if (vec.empty()) return 0.0f;
			return std::all_of(vec.begin(), vec.end(), [this](ServerGameObject* obj) {
				auto* order = obj->orderConfig.getCurrentOrder();
				return order && (order->blueprint->category == category);
				});
		}
		else if (ctx->isClient()) {
			CliScriptContext* cctx = (CliScriptContext*)ctx;
			auto vec = finder->eval(cctx);
			if (vec.empty()) return 0.0f;
			return std::all_of(vec.begin(), vec.end(), [this,ctx](ClientGameObject* obj) {
				return obj->reportedCurrentOrder != -1 && ctx->gameState->gameSet->orders[obj->reportedCurrentOrder].category == category;
			});
		}
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		category = gs.orderCategories.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueCurrentlyDoingTask : ValueDeterminer {
	int category;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		SrvScriptContext* sctx = (SrvScriptContext*)ctx;
		auto vec = finder->eval(sctx);
		if (vec.empty()) return 0.0f;
		return std::all_of(vec.begin(), vec.end(), [this](ServerGameObject* obj) {
			auto order = obj->orderConfig.getCurrentOrder();
			return order && (order->getCurrentTask()->blueprint->category == category);
			});
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		category = gs.taskCategories.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueTileItem : ValueDeterminer {
	int item;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (auto* obj = finder->getFirst(ctx)) {
			int tx = (int)(obj->position.x / 5.0f), tz = (int)(obj->position.z / 5.0f);
			if (auto* tile = ctx->gameState->terrain->getPlayableTile(tx, tz)) {
				auto& attg = ctx->gameState->gameSet->associatedTileTexGroups;
				auto it = attg.find(tile->texture->grp->name);
				if (it != attg.end()) {
					auto& vals = it->second->itemValues;
					auto vt = vals.find(item);
					if (vt != vals.end())
						return vt->second;
				}
			}
		}
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		item = gs.items.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueNumAssociates : ValueDeterminer {
	int category;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		ServerGameObject* obj = (ServerGameObject*)finder->getFirst(ctx);
		if (!obj) return 0.0f;
		auto it = obj->associates.find(category);
		if (it == obj->associates.end())
			return 0.0f;
		return (float)it->second.size();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		category = gs.associations.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueNumAssociators : ValueDeterminer {
	int category;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		ServerGameObject* obj = (ServerGameObject*)finder->getFirst(ctx);
		if (!obj) return 0.0f;
		auto it = obj->associators.find(category);
		if (it == obj->associators.end())
			return 0.0f;
		return (float)it->second.size();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		category = gs.associations.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueBuildingType : ValueDeterminer {
	int type;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (auto* obj = finder->getFirst(ctx)) {
			return (obj->blueprint->buildingType == type) ? 1.0f : 0.0f;
		}
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		type = Tags::BUILDINGTYPE_tagDict.getTagID(gsf.nextString().c_str());
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueNumReferencers : ValueDeterminer {
	int taskCategory;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		ServerGameObject* obj = (ServerGameObject*)finder->getFirst(ctx);
		if (!obj) return 0.0f;
		int count = 0;
		// FIXME risk of duplicates!!!
		for (CommonGameObject* ref : obj->referencers) {
			if (ref) {
				Order* order = ((ServerGameObject*)ref)->orderConfig.getCurrentOrder();
				if (!order) continue;
				Task* task = order->getCurrentTask();
				if (!task) continue;
				if (task->blueprint->category == taskCategory)
					count++;
			}
		}
		return (float)count;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		taskCategory = gs.taskCategories.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueIndexedItemValue : ValueDeterminer {
	int item;
	std::unique_ptr<ValueDeterminer> index;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (CommonGameObject* obj = finder->getFirst(ctx))
			return obj->getIndexedItem(item, dm::toInt(index->eval(ctx)));
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		item = gs.items.readIndex(gsf);
		index.reset(ReadValueDeterminer(gsf, gs));
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ValueWithinForwardArc : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fCenter;
	std::unique_ptr<ObjectFinder> fTarget;
	std::unique_ptr<ValueDeterminer> vArcAngle;
	std::unique_ptr<ValueDeterminer> vArcRadius;
	virtual float eval(ScriptContext* ctx) override {
		auto* oCenter = fCenter->getFirst(ctx);
		auto* oTarget = fTarget->getFirst(ctx);
		if (!oCenter || !oTarget)
			return 0.0f;
		// as WKB.exe's VD_Within_Forward_Arc (0x46e8c0): the arc is its full width in degrees
		// (half of it either side of the facing), the radius a maximum distance, 0 for none
		const float halfArc = vArcAngle->eval(ctx) * 0.5f * 3.14159265f / 180.0f;
		const float arcRadius = vArcRadius->eval(ctx);
		Vector3 centerDir{ dm::sin(oCenter->orientation.y), 0.0f, -dm::cos(oCenter->orientation.y) };
		Vector3 centerToTarget = oTarget->position - oCenter->position;
		centerToTarget.y = 0.0f;
		float dist = centerToTarget.len2xz();
		if (arcRadius > 0.0f && dist > arcRadius)
			return 0.0f;
		if (dist <= 0.0f)
			return 1.0f;
		float alpha = dm::acos(std::clamp(centerDir.dot(centerToTarget / dist), -1.0f, 1.0f));
		return alpha <= halfArc ? 1.0f : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fCenter.reset(ReadFinder(gsf, gs));
		fTarget.reset(ReadFinder(gsf, gs));
		vArcAngle.reset(ReadValueDeterminer(gsf, gs));
		vArcRadius.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ValueMapWidth : ValueDeterminer {
	virtual float eval(ScriptContext* ctx) override {
		return ctx->gameState->terrain->getPlayableArea().first;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

struct ValueMapDepth : ValueDeterminer {
	virtual float eval(ScriptContext* ctx) override {
		return ctx->gameState->terrain->getPlayableArea().second;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

struct ValueIsDisabled : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		auto* obj = finder->getFirst(ctx);
		if (!obj) return 0.0f;
		return (obj->disableCount > 0) ? 1.0f : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

// Whether a player sees an object: one of its own or its allies' characters or buildings has the
// object within its sight range ("actual sight range", in tiles of 5 m). Both used to be stubs
// that saw everything: the Kingmaker's defence (its "Enemies Within 250m of My Manor" filters by
// "Candidate Is Visible") sent a counter army every 2 s at a human Scout none of its units could
// see, 298 m from them; WKB.exe's AI didn't (differential test 36).
static bool SeenByPlayer(ScriptContext* ctx, CommonGameObject* obj, CommonGameObject* player)
{
	if (!obj || !player)
		return false;
	if (obj->getPlayer() == player)
		return true;
	constexpr float MAX_SIGHT = 150.0f;
	NNSearch search;
	search.start(ctx->gameState, obj->position, MAX_SIGHT);
	while (CommonGameObject* viewer = search.next()) {
		const int cls = viewer->blueprint->bpClass;
		if (cls != Tags::GAMEOBJCLASS_CHARACTER && cls != Tags::GAMEOBJCLASS_BUILDING)
			continue;
		CommonGameObject* vp = viewer->getPlayer();
		if (vp != player && ctx->gameState->getDiplomaticStatus(vp, player) != 0)
			continue;
		// as WKB.exe's sighting (0x566D70): rounded to whole 5 m tiles, 3D distance
		// (at night, wkbai's day and night: shorter unless the object is lit)
		const float sight = ctx->gameState->nightSight.radiusFor(std::floor(viewer->getItem(Tags::PDITEM_ACTUAL_SIGHT_RANGE) + 0.5f) * 5.0f,
			ctx->gameState->nightSight.fogAt(viewer->position), obj->position);
		if ((viewer->position - obj->position).sqlen3() <= sight * sight)
			return true;
	}
	return false;
}

// (for the intensity maps)
bool ObjectSeenByPlayer(ScriptContext* ctx, CommonGameObject* obj, CommonGameObject* player)
{
	return SeenByPlayer(ctx, obj, player);
}

struct ValueIsDiscovered : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fObjects, fPlayer;
	// once seen, discovered for good (per player and object), for this game: by the game set's
	// serial (by the server's address before 2026-11-13: the next game's server could be at the
	// same address, and it began with everything the last game had discovered, the same ids:
	// a Kingmaker's defence then saw enemies at its manor from the first minute); saved
	static inline std::set<std::pair<uint32_t, uint32_t>> discovered;
	static inline uint64_t forGame = 0;
	static void sameGame() {
		const uint64_t serial = Server::instance && Server::instance->gameSet ? Server::instance->gameSet->serial : 0;
		if (forGame != serial) {
			discovered.clear();
			forGame = serial;
		}
	}
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer())
			return 1.0f;
		sameGame();
		CommonGameObject* obj = fObjects->getFirst(ctx);
		CommonGameObject* pl = fPlayer->getFirst(ctx);
		if (!obj || !pl)
			return 0.0f;
		pl = pl->getPlayer();
		const auto key = std::make_pair(pl->id, obj->id);
		if (discovered.count(key))
			return 1.0f;
		if (!SeenByPlayer(ctx, obj, pl))
			return 0.0f;
		discovered.insert(key);
		return 1.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fObjects.reset(ReadFinder(gsf, gs));
		fPlayer.reset(ReadFinder(gsf, gs));
	}
};
struct ValueIsVisible : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fObjects, fPlayer;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer())
			return 1.0f;
		CommonGameObject* obj = fObjects->getFirst(ctx);
		CommonGameObject* pl = fPlayer->getFirst(ctx);
		return (obj && pl && SeenByPlayer(ctx, obj, pl->getPlayer())) ? 1.0f : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fObjects.reset(ReadFinder(gsf, gs));
		fPlayer.reset(ReadFinder(gsf, gs));
	}
};
// COULD_REACH's flood fill, from tile (sx, sz) to within 4 tiles of (ex, ez); see ValueCouldReach
bool CouldReachTiles(const GameObjBlueprint* objtype, int sx, int sz, int ex, int ez) {
	constexpr int NEAR = 4, LIMIT = 40000;
	if (std::abs(sx - ex) <= NEAR && std::abs(sz - ez) <= NEAR)
		return true;
	// the tiles seen, in a grid over the map and the ring of tiles around it (off the map
	// every tile is blocked, so the fill never goes further): stamped with this search's
	// number, so the grid is cleared only when the map's size changes. A hash set of the
	// tiles took up to a second at a game's start, when every AI asks it for many units.
	if (!Server::instance || !Server::instance->terrain || !Server::instance->tiles)
		return true;	// no tile is blocked: the fill would reach its limit
	const auto [mw, mh] = Server::instance->terrain->getNumPlayableTiles();
	const int gw = mw + 2, gh = mh + 2;
	if (!(sx >= -1 && sx <= mw && sz >= -1 && sz <= mh))
		return false;	// further off the map: its neighbours are all off it, and blocked
	static std::vector<uint32_t> seenAt;
	static uint32_t search = 0;
	if (seenAt.size() != (size_t)gw * gh || ++search == 0) {
		seenAt.assign((size_t)gw * gh, 0);
		search = 1;
	}
	auto see = [&](int x, int z) {	// whether the tile is new to this search
		if (!(x >= -1 && x <= mw && z >= -1 && z <= mh))
			return true;	// a neighbour of a start off the map: seen once, as that start is
		uint32_t& s = seenAt[(size_t)(z + 1) * gw + (x + 1)];
		if (s == search)
			return false;
		s = search;
		return true;
	};
	int seen = 1;
	see(sx, sz);
	std::vector<std::pair<int, int>> open = { { sx, sz } };
	while (!open.empty()) {
		const auto [x, z] = open.back();
		open.pop_back();
		if (std::abs(x - ex) <= NEAR && std::abs(z - ez) <= NEAR)
			return true;
		if (seen > LIMIT)
			return true;
		for (int dz = -1; dz <= 1; dz++)
			for (int dx = -1; dx <= 1; dx++) {
				const int nx = x + dx, nz = z + dz;
				if ((dx == 0 && dz == 0) || !see(nx, nz))
					continue;
				seen++;
				if (!MovementController::isTileBlocked(objtype, nx, nz))
					open.push_back({ nx, nz });
			}
	}
	return false;
}

// COULD_REACH <character type> <from> <to>: whether that type could walk from one place to near
// the other (within 4 tiles, as the place is often a building's): a flood fill over the tiles it
// can stand on (MovementController::isTileBlocked). Up to 40000 tiles; beyond, reachable. The AI
// asks it before sending a battering ram at a palace behind walls.
struct ValueCouldReach : ValueDeterminer {
	const GameObjBlueprint* objtype;
	std::unique_ptr<PositionDeterminer> pStart, pEnd;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer() || !objtype)
			return 1.0f;
		// from the nearest tiles the type can stand on (the places are often a building's or a marker's)
		const Vector3 from = MovementController::nearestValidPosition(objtype, pStart->eval(ctx).position, 16);
		const Vector3 to = MovementController::nearestValidPosition(objtype, pEnd->eval(ctx).position, 16);
		const int sx = (int)(from.x / 5.0f), sz = (int)(from.z / 5.0f);
		const int ex = (int)(to.x / 5.0f), ez = (int)(to.z / 5.0f);
		return CouldReachTiles(objtype, sx, sz, ex, ez) ? 1.0f : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		objtype = gs.objBlueprints[Tags::GAMEOBJCLASS_CHARACTER].readPtr(gsf);
		pStart.reset(PositionDeterminer::createFrom(gsf, gs));
		pEnd.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

// AI_CONTROLLED <finder>: 1 when every object found belongs to a player run by an AI (WKB.exe's
// VD_AI_Controlled, server 0x4537c0: the player has an AI controller); on a client 0. The game set
// uses it to cancel an AI's spawning at the population limit, which would else block the building.
struct ValueAiControlled : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fPlayer;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer())
			return 0.0f;
		const auto objects = fPlayer->eval(ctx);
		if (objects.empty())
			return 0.0f;
		for (CommonGameObject* obj : objects) {
			const AIController& ai = ((ServerGameObject*)obj)->getPlayer()->aiController;
			if (!(ai.planBlueprint || !ai.commissionInstances.empty() || !ai.workOrderInstances.empty()))
				return 0.0f;
		}
		return 1.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fPlayer.reset(ReadFinder(gsf, gs));
	}
};

struct ValueGradientInFront : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fObject;
	virtual float eval(ScriptContext* ctx) override {
		// TODO
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fObject.reset(ReadFinder(gsf, gs));
	}
};

struct ValueAverageEquationResult : ValueDeterminer {
	int equation;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		auto vec = finder->eval(ctx);
		if (vec.empty())
			return 0.0f;
		float sum = 0.0f;
		for (auto* obj : vec) {
			auto _ = ctx->changeSelf(obj);
			ScriptMark mark(ScriptMarks::VALUE, ctx->gameState->gameSet->equations[equation]);
			sum += ctx->gameState->gameSet->equations[equation]->eval(ctx);
		}
		return sum / (float)vec.size();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		equation = gs.equations.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

// CAN_AFFORD_COMMISSION <commission> <handler finder> [FORCE_BALANCE] [BEST_QUALITY], as WKB.exe's
// VD_Can_Afford_Commission (server 0x457730, the check 0x4cb440): the handler's player's resources,
// less what each requirement still misses times its cost, must not go below zero. A character
// requirement takes the first entry of its ladder (best first) that has a building to spawn it
// and that it can pay for; with BEST_QUALITY only the first such entry. On a client: 0.
// Whether one of these buildings may spawn the type (WKB.exe 0x4c9af0: a building for it, and the
// type allowed): it has the "Spawn <type>" order, and the command of that name, if any, has no
// impossible condition (tech level, alignment; the wait conditions, such as the cost now, don't
// count). Counting locked rungs made every BEST_QUALITY army unaffordable: the AI never attacked.
// IS_DISCOVERED's memory in the save ("discovered" section): "<player> <object ids...>" a line each
std::string DiscoveredSaveText()
{
	ValueIsDiscovered::sameGame();
	std::string text;
	uint32_t player = 0;
	for (const auto& [p, o] : ValueIsDiscovered::discovered) {
		if (p != player || text.empty()) {
			if (!text.empty())
				text += "\n";
			text += std::to_string(p);
			player = p;
		}
		text += " " + std::to_string(o);
	}
	return text.empty() ? text : text + "\n";
}

void DiscoveredLoadText(const std::string& text)
{
	ValueIsDiscovered::sameGame(); // (this game's, cleared)
	ValueIsDiscovered::discovered.clear();
	size_t at = 0;
	while (at < text.size()) {
		size_t end = text.find('\n', at);
		if (end == std::string::npos)
			end = text.size();
		const char* c = text.c_str() + at;
		char* e = nullptr;
		const uint32_t player = (uint32_t)strtoul(c, &e, 10);
		for (c = e; ; c = e) {
			const uint32_t obj = (uint32_t)strtoul(c, &e, 10);
			if (e == c || e > text.c_str() + end)
				break;
			ValueIsDiscovered::discovered.insert({ player, obj });
		}
		at = end + 1;
	}
}

bool AIPeasantCapped(const GameObjBlueprint* type, const ServerGameObject* player)
{
	if (!type || !player || player->aiController.ministryPeasantCap < 0
		|| player->aiController.ministryPeasants < player->aiController.ministryPeasantCap)
		return false;
	const GameSet* gs = Server::instance->gameSet.get();
	static uint64_t of = 0;
	static int peasantItem = -1;
	if (of != gs->serial) { of = gs->serial; peasantItem = gs->items.names.getIndex("I Am A Peasant"); }
	auto it = peasantItem >= 0 ? type->startItemValues.find(peasantItem) : type->startItemValues.end();
	return it != type->startItemValues.end() && it->second > 0.0f;
}

bool AISpawnAllowed(const GameObjBlueprint* type, const SrvFinderResult& buildings)
{
	const GameSet* gs = Server::instance->gameSet.get();
	const std::string spawnName = "Spawn " + type->name;
	if (gs->orders.names.getIndex(spawnName) < 0)
		return false;
	const int cmdid = gs->commands.names.getIndex(spawnName);
	const Command* command = cmdid >= 0 ? &gs->commands[cmdid] : nullptr;
	// the ministry AI's Labour & Population: no more peasants than its cap (room for soldiers)
	for (ServerGameObject* building : buildings)
		if (AIPeasantCapped(type, building->getPlayer()))
			return false;
	for (ServerGameObject* building : buildings) {
		if (building->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
			continue;
		if (!command)
			return true;
		SrvScriptContext ctx(Server::instance, building);
		auto _ = ctx.selectedObject.change(building);
		if (std::all_of(command->conditionsImpossible.begin(), command->conditionsImpossible.end(),
			[&](GSCondition* cond) { ScriptMark mark(ScriptMarks::VALUE, cond->test); return cond->test->booleval(&ctx); }))
			return true;
	}
	return false;
}

// FORCE_BALANCE, my reading of the flag (not traced in WKB.exe): the Kingmaker's armies are
// combined arms, and cavalry needs Stables that an AI may not have built yet. Without the flag's
// balancing the cavalry requirements could never be met, so no army was ever affordable or
// complete and the AI never attacked; with it, their share goes to the infantry and archers.
std::vector<int> AICharacterNeeds(const GSCommission* commission, SrvScriptContext* hctx, bool forceBalance)
{
	const size_t n = commission->characterRequirements.size();
	std::vector<int> needed(n), having(n);
	std::vector<bool> spawnable(n, true);
	for (size_t i = 0; i < n; i++) {
		const auto& req = commission->characterRequirements[i];
		needed[i] = dm::toInt(std::ceil(req.vdCountNeeded->eval(hctx)));
		having[i] = (int)req.fdAlreadyHaving->eval(hctx).size();
	}
	if (!forceBalance)
		return needed;
	int moved = 0;
	std::vector<size_t> takers, givers, fighters;
	for (size_t i = 0; i < n; i++) {
		const auto& entries = commission->characterRequirements[i].ladder->entries;
		spawnable[i] = std::any_of(entries.begin(), entries.end(), [&](const auto& e) { return AISpawnAllowed(e.type, e.finder->eval(hctx)); });
		// the supply wagons' requirement takes no fighters' share
		const bool wagons = std::any_of(entries.begin(), entries.end(), [](const auto& e) { return e.type->name.find("Wagon") != std::string::npos; });
		if (spawnable[i] && !wagons)
			fighters.push_back(i);
		if (needed[i] > having[i])
			(spawnable[i] ? takers : givers).push_back(i);
	}
	// only cavalry short: the infantry and archers that can be spawned take its share
	if (takers.empty())
		takers = fighters;
	// nothing that can be spawned to give it to (no barracks yet): unchanged, so the army stays
	// unaffordable rather than becoming an empty one that is "complete" at once
	if (takers.empty())
		return needed;
	for (size_t i : givers) {
		moved += needed[i] - having[i];
		needed[i] = having[i];
	}
	for (size_t k = 0; moved > 0; k++, moved--)
		needed[takers[k % takers.size()]]++;

	// The aggressive AI: a requirement whose best type the player can't pay for now (short of
	// wood or gold) gives its share to the fighters that don't cost what is short, such as the
	// Spearman (60 food). The user: "there are enough troops types that do not require gold".
	// The armies had waited for archers' wood while hundreds of food stood unused.
	if (Server::instance && Server::instance->aggressiveAI) {
		static const int costItems[3] = { Tags::PDITEM_FOOD_COST, Tags::PDITEM_WOOD_COST, Tags::PDITEM_GOLD_COST };
		static const int stockItems[3] = { Tags::PDITEM_FOOD, Tags::PDITEM_WOOD, Tags::PDITEM_GOLD };
		ServerGameObject* player = ((ServerGameObject*)hctx->getSelf())->getPlayer();
		auto bestType = [&](size_t i) -> const GameObjBlueprint* {
			for (const auto& e : commission->characterRequirements[i].ladder->entries)
				if (AISpawnAllowed(e.type, e.finder->eval(hctx)))
					return e.type;
			return nullptr;
		};
		// paid in the requirements' order from what the player has, as CAN_AFFORD_COMMISSION does
		bool shortOf[3] = {};
		float left[3];
		for (int r = 0; r < 3; r++)
			left[r] = player->getItem(stockItems[r]);
		std::vector<size_t> unpaid;
		for (size_t i = 0; i < n; i++) {
			const GameObjBlueprint* type = spawnable[i] && needed[i] > having[i] ? bestType(i) : nullptr;
			if (!type)
				continue;
			bool fits = true;
			for (int r = 0; r < 3; r++)
				if ((needed[i] - having[i]) * type->getStartingItemValue(costItems[r]) > left[r]) {
					shortOf[r] = true;
					fits = false;
				}
			if (fits)
				for (int r = 0; r < 3; r++)
					left[r] -= (needed[i] - having[i]) * type->getStartingItemValue(costItems[r]);
			else
				unpaid.push_back(i);
		}
		std::vector<size_t> payers;
		for (size_t i : fighters) {
			const GameObjBlueprint* type = bestType(i);
			bool usesShort = false;
			for (int r = 0; r < 3; r++)
				usesShort |= shortOf[r] && type->getStartingItemValue(costItems[r]) > 0.0f;
			if (!usesShort)
				payers.push_back(i);
		}
		if (!unpaid.empty() && !payers.empty()) {
			int extra = 0;
			for (size_t i : unpaid)
				if (std::find(payers.begin(), payers.end(), i) == payers.end()) {
					extra += needed[i] - having[i];
					needed[i] = having[i];
				}
			for (size_t k = 0; extra > 0; k++, extra--)
				needed[payers[k % payers.size()]]++;
		}
	}
	return needed;
}

// The aggressive AI, on unless the skirmish setting turns it off (the user: the AI should be
// "vastly more aggressive"; not in WKB.exe). With the original Kingmaker scripts an AI wants
// 0.4 x its population limit of peasants before it builds anything else of note, 400 at the
// user's 1000, and takes ten minutes or more to raise its first army; then it launches one only
// on a roll against its Impatience (15-100) each minute. The aggressive AI wants at most the
// peasants of the original's default limit of 200 (80) and always launches an army it can
// afford. Both wrap the scripts' equations, so the scripts themselves are unchanged.
struct ValueAggressionOverride : ValueDeterminer {
	ValueDeterminer* original;
	float limit;
	bool asMinimum; // the result is at least limit (else at most)
	bool notAtWar; // left to the scripts with the war layer (aiWar)
	ValueAggressionOverride(ValueDeterminer* original, float limit, bool asMinimum, bool notAtWar = false) : original(original), limit(limit), asMinimum(asMinimum), notAtWar(notAtWar) {}
	~ValueAggressionOverride() { delete original; }
	virtual float eval(ScriptContext* ctx) override {
		const float value = original->eval(ctx);
		if (!ctx->isServer() || !Server::instance || !Server::instance->aggressiveAI || (notAtWar && Server::instance->aiWar))
			return value;
		return asMinimum ? std::max(value, limit) : std::min(value, limit);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// The aggressive AI's economic floor (not in WKB.exe): "Total Peasants Needed" is at least
// Server::aiMinPeasants. The Kingmaker scripts freeze the peasants at the count they have when they
// go to war ("War Peasants Needed" = all my peasants), which suits a grown economy. An AI that went
// to war at minute 5 with 14 peasants and no food kept 14 for the rest of the game: no food, so no
// army either (Amarak, 12-minute AI games).
struct ValuePeasantFloor : ValueDeterminer {
	ValueDeterminer* original;
	ValuePeasantFloor(ValueDeterminer* original) : original(original) {}
	~ValuePeasantFloor() { delete original; }
	virtual float eval(ScriptContext* ctx) override {
		const float value = original->eval(ctx);
		if (!ctx->isServer() || !Server::instance || !Server::instance->aggressiveAI)
			return value;
		return std::max(value, (float)Server::instance->aiMinPeasants);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// The aggressive AI's expansion to gold (not in WKB.exe). The Kingmaker scripts found resource
// villages only at clusters of trees (the gold clusters are commented out in "Find Me A New
// Resource Village Placement"), and a settlement takes the gold within 20 tiles of it, so an AI
// whose start has no gold in reach never gets any: its gold stays at the start's 150 and its
// armies, most of which need gold, are never raised. When none of an AI's settlements has gold
// left, this wraps "How Many Resource Villages I Want" (evaluated on the player by the economy
// loop): the player's only Resource Marker is put on the unclaimed gold deposit nearest to its
// palace, and one resource village is wanted. The scripts' village commission then builds it 25 m
// this side of the marker, and the village's own reaction claims the gold and sets miners. A
// deposit whose marker the commission removed (no room to build) isn't tried again.
struct ValueGoldExpansion : ValueDeterminer {
	ValueDeterminer* original;
	struct Attempt { SrvGORef marker; uint32_t deposit = 0; };
	std::map<uint32_t, Attempt> attempts; // by player
	std::map<uint32_t, std::set<uint32_t>> tried; // by player: deposits with no room
	const Server* server = nullptr;
	static constexpr float maxDistance = 400.0f; // from the palace
	explicit ValueGoldExpansion(ValueDeterminer* original) : original(original) {}
	~ValueGoldExpansion() { delete original; }
	virtual float eval(ScriptContext* ctx) override {
		const float value = original->eval(ctx);
		if (!ctx->isServer() || !Server::instance || !Server::instance->aggressiveAI || !Server::instance->aiGoldExpansion)
			return value;
		Server* srv = Server::instance;
		if (server != srv) {
			attempts.clear();
			tried.clear();
			server = srv;
		}
		SrvScriptContext* sctx = (SrvScriptContext*)ctx;
		ServerGameObject* player = sctx->getSelf();
		if (!player || player->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER)
			return value;
		const GameSet& gs = *srv->gameSet;
		const int goldCat = gs.associations.names.getIndex("My Settlement Gold Outcroppings");
		const int isGold = gs.items.names.getIndex("I am a gold deposit");
		const int palaceFinder = gs.objectFinderDefinitions.names.getIndex("Palace Building Of Player");
		const int neutralFinder = gs.objectFinderDefinitions.names.getIndex("The Neutral Player");
		const GameObjBlueprint* markerBp = gs.findBlueprint(Tags::GAMEOBJCLASS_MARKER, "Resource Marker");
		if (goldCat < 0 || isGold < 0 || palaceFinder < 0 || neutralFinder < 0 || !markerBp)
			return value;
		ServerGameObject* palace = gs.objectFinderDefinitions[palaceFinder]->getFirst(sctx);
		ServerGameObject* neutral = gs.objectFinderDefinitions[neutralFinder]->getFirst(sctx);
		if (!palace || !neutral)
			return value;
		// the gold deposits, and whether one of this player's settlements has gold
		std::vector<ServerGameObject*> unclaimed;
		bool hasGold = false;
		for (auto& [bpi, vec] : neutral->children) {
			if (bpi.bpClass() != Tags::GAMEOBJCLASS_CONTAINER)
				continue;
			for (CommonGameObject* c : vec) {
				ServerGameObject* deposit = (ServerGameObject*)c;
				if (deposit->deleted || deposit->getItem(isGold) <= 0.0f || deposit->getItem(Tags::PDITEM_GOLD) <= 0.0f)
					continue;
				bool claimed = false;
				auto it = deposit->associators.find(goldCat);
				if (it != deposit->associators.end())
					for (const SrvGORef& ref : it->second)
						if (ServerGameObject* settlement = ref.get()) {
							claimed = true;
							if (settlement->getPlayer() == player)
								hasGold = true;
						}
				if (!claimed)
					unclaimed.push_back(deposit);
			}
		}
		Attempt& attempt = attempts[player->id];
		if (hasGold) {
			attempt = {};
			return value;
		}
		// the last marker was removed without a village claiming the gold: no room there
		if (attempt.deposit && !attempt.marker.get()) {
			tried[player->id].insert(attempt.deposit);
			attempt = {};
		}
		const auto& skip = tried[player->id];
		ServerGameObject* best = nullptr;
		float bestDistance = maxDistance * maxDistance;
		for (ServerGameObject* deposit : unclaimed) {
			if (skip.count(deposit->id))
				continue;
			const float dx = deposit->position.x - palace->position.x, dz = deposit->position.z - palace->position.z;
			const float d = dx * dx + dz * dz;
			if (d < bestDistance) {
				bestDistance = d;
				best = deposit;
			}
		}
		if (!best)
			return value;
		if (attempt.deposit != best->id || !attempt.marker.get()) {
			// the gold's marker the only one, so "Nearest Resource Marker To My Manor" finds it
			auto mit = player->children.find(GameObjBlueprintIndex(markerBp));
			if (mit != player->children.end())
				for (CommonGameObject* m : std::vector<CommonGameObject*>(mit->second)) {
					((ServerGameObject*)m)->terminate();
					((ServerGameObject*)m)->destroy();
				}
			ServerGameObject* marker = srv->spawnObject(markerBp, player, best->position, Vector3(0.0f, 0.0f, 0.0f));
			attempt.marker = marker;
			attempt.deposit = best->id;
		}
		return std::max(value, 1.0f);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// The aggressive AI's focused attacks (not in WKB.exe). The Kingmaker's siege armies attack the
// palaces of the "main enemy", which only the diplomacy loop sets (not in skirmishes without
// diplomacy), else those of "All Random Enemy Palaces": a random enemy player for each army
// each time its targets are worked out. In an 8-player game the armies of one AI spread over
// seven enemies and nobody falls. This wraps "All Random Enemy Palaces": the palaces of the
// enemy player whose nearest palace is closest to the asking army's player's palace, so all of
// an AI's armies go for the same neighbour until it has no palace left. The scripts' own
// equations decide what an enemy and a palace are.
struct FinderFocusedEnemyPalaces : ObjectFinder {
	ObjectFinder* original;
	explicit FinderFocusedEnemyPalaces(ObjectFinder* original) : original(original) {}
	~FinderFocusedEnemyPalaces() { delete original; }
	virtual ObjectFinderResult eval(ScriptContext* ctx) override {
		if (!ctx->isServer() || !Server::instance || !Server::instance->aggressiveAI || !Server::instance->aiFocusAttacks)
			return original->eval(ctx);
		const GameSet& gs = *ctx->gameState->gameSet;
		const int isEnemy = gs.equations.names.getIndex("Candidate Is Enemy To Me");
		const int isPalace = gs.equations.names.getIndex("Candidate is a Global Delivery Point");
		const int homeFinder = gs.objectFinderDefinitions.names.getIndex("Palace Building Of Player");
		CommonGameObject* self = ctx->getSelf();
		CommonGameObject* level = ctx->gameState->level;
		if (isEnemy < 0 || isPalace < 0 || !self || !level)
			return original->eval(ctx);
		CommonGameObject* player = self->getPlayer();
		// the grudge (AIController's opponent model): the enemy who attacked the base lately
		const uint32_t grudge = (Server::instance->aiAdapt && player) ? ((ServerGameObject*)player)->aiController.grudgePlayer : 0;
		CommonGameObject* home = homeFinder >= 0 ? gs.objectFinderDefinitions[homeFinder]->getFirst(ctx) : nullptr;
		const Vector3 from = home ? home->position : self->position;
		ObjectFinderResult best;
		float bestDistance = 1e30f;
		for (const auto& [type, children] : level->children)
			for (CommonGameObject* other : children) {
				if (other == player || other->blueprint->bpClass != Tags::GAMEOBJCLASS_PLAYER)
					continue;
				{
					auto _ = ctx->change(ctx->candidate, other);
					if (gs.equations[isEnemy]->eval(ctx) <= 0.0f)
						continue;
				}
				ObjectFinderResult palaces;
				float nearest = 1e30f;
				auto walk = [&](CommonGameObject* obj, auto& self) -> void {
					for (const auto& [t, objs] : obj->children)
						for (CommonGameObject* o : objs) {
							if (o->blueprint->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
								auto _ = ctx->change(ctx->candidate, o);
								if (gs.equations[isPalace]->eval(ctx) > 0.0f) {
									palaces.push_back(o);
									nearest = std::min(nearest, (o->position - from).sqlen2xz());
								}
							}
							self(o, self);
						}
				};
				walk(other, walk);
				// a human enemy counts as nearer (aiHumanFocus percent of its distance): in a
				// skirmish with 5 AIs and a human, the AIs' armies went for each other and none
				// came near the human in 30 minutes (play test 5)
				if (other->blueprint->name == "Human Player" && !((ServerGameObject*)other)->aiController.isAI()) {
					const float f = std::clamp(Server::instance->aiHumanFocus, 10, 100) / 100.0f;
					nearest *= f * f;
				}
				// the grudge's palaces count as the nearest
				if (!palaces.empty() && other->id == grudge)
					nearest = 0.0f;
				if (!palaces.empty() && nearest < bestDistance) {
					bestDistance = nearest;
					best = std::move(palaces);
				}
			}
		return best.empty() ? original->eval(ctx) : best;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// The aggressive AI's carts (not in WKB.exe). The Kingmaker wants round(1 + stock / 1500) carts
// per village ("Carts I Need", evaluated on each village): a second one only once a village holds
// 750. On Tribes Unite (6 AIs, 20 minutes) their villages held 300 to 1,900 food that one cart
// couldn't bring home, the treasuries stood at 0 food and the AIs trained no soldiers (the user:
// "never built a second cart and the village was overflowing with resources"). At least 2 per
// village, one more per 400 it holds, at most 5.
struct ValueCartsNeeded : ValueDeterminer {
	ValueDeterminer* original;
	ValueCartsNeeded(ValueDeterminer* original) : original(original) {}
	~ValueCartsNeeded() { delete original; }
	virtual float eval(ScriptContext* ctx) override {
		const float value = original->eval(ctx);
		CommonGameObject* village = ctx->isServer() ? ctx->getSelf() : nullptr;
		if (!village || !Server::instance || !Server::instance->aggressiveAI)
			return value;
		const float stock = village->getItem(Tags::PDITEM_FOOD) + village->getItem(Tags::PDITEM_WOOD) + village->getItem(Tags::PDITEM_GOLD);
		return std::max(value, std::min(5.0f, 2.0f + std::floor(stock / 400.0f)));
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// The aggressive AI's doorstep (not in WKB.exe). "Enemies Within 250m of My Manor" holds the
// enemy characters and buildings near the palace, and "Large Enemy Army On My Doorstep" (more
// than 10 of them) switches the Kingmaker to Defensive Mode: 10 peasants and 10 farms wanted, no
// attacks. On Tribes Unite Ragnar's town stood within 250 m of Amarak's Manor, and its 33 stockade
// pieces (wkbai gives AI towns walls, Server::stampdownObject) kept both AIs in Defensive Mode
// from minute 14 to the end. Walls, gates and foundations are no army: they are left out.
struct FinderDoorstep : ObjectFinder {
	ObjectFinder* original;
	explicit FinderDoorstep(ObjectFinder* original) : original(original) {}
	~FinderDoorstep() { delete original; }
	virtual ObjectFinderResult eval(ScriptContext* ctx) override {
		ObjectFinderResult found = original->eval(ctx);
		if (!ctx->isServer() || !Server::instance || !Server::instance->aggressiveAI)
			return found;
		static const char* inert[] = { "Wall", "Stockade", "Palings", "Gatehouse", "Foundation" };
		ObjectFinderResult kept;
		for (CommonGameObject* o : found)
			if (o->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING
				|| std::none_of(std::begin(inert), std::end(inert), [&](const char* w) { return o->blueprint->name.find(w) != std::string::npos; }))
				kept.push_back(o);
		return kept;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

void InstallAIAggressionOverrides(GameSet& gs)
{
	if (const int door = gs.objectFinderDefinitions.names.getIndex("Enemies Within 250m of My Manor"); door >= 0)
		gs.objectFinderDefinitions[door] = new FinderDoorstep(gs.objectFinderDefinitions[door]);
	if (const int carts = gs.equations.names.getIndex("Carts I Need"); carts >= 0)
		gs.equations[carts] = new ValueCartsNeeded(gs.equations[carts]);
	// (the second launched every affordable minimum army at once: the scripts sent each soldier
	// out alone as soon as it was trained, 27 one-unit armies for one AI at 30 minutes, and none
	// came home to form a wave; with the war layer the scripts wait for their maximum again)
	const std::tuple<const char*, float, bool, bool> overrides[] = {
		{ "Total Peasants Needed", 80.0f, false, false },
		{ "I Have Enough Resources For Maximum Attack Of My Next Army Type Or I Have Become Impatient", 1.0f, true, true },
	};
	for (const auto& [name, limit, asMinimum, notAtWar] : overrides) {
		const int eq = gs.equations.names.getIndex(name);
		if (eq >= 0)
			gs.equations[eq] = new ValueAggressionOverride(gs.equations[eq], limit, asMinimum, notAtWar);
	}
	// after the cap of 80: max(min(scripts, 80), floor)
	if (const int peasants = gs.equations.names.getIndex("Total Peasants Needed"); peasants >= 0)
		gs.equations[peasants] = new ValuePeasantFloor(gs.equations[peasants]);
	const int villages = gs.equations.names.getIndex("How Many Resource Villages I Want");
	if (villages >= 0)
		gs.equations[villages] = new ValueGoldExpansion(gs.equations[villages]);
	const int palaces = gs.objectFinderDefinitions.names.getIndex("All Random Enemy Palaces");
	if (palaces >= 0)
		gs.objectFinderDefinitions[palaces] = new FinderFocusedEnemyPalaces(gs.objectFinderDefinitions[palaces]);
}

struct ValueCanAffordCommission : ValueDeterminer {
	const GSCommission* commission = nullptr;
	std::unique_ptr<ObjectFinder> fHandler;
	bool bestQuality = false, forceBalance = false;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer() || !commission)
			return 0.0f;
		ServerGameObject* handler = (ServerGameObject*)fHandler->getFirst(ctx);
		if (!handler) {
			if (const char* e = getenv("WKB_TRACE_AFFORD"); e && ctx->getSelf() && (uint32_t)atoi(e) == ((ServerGameObject*)ctx->getSelf())->getPlayer()->id)
				printf("AFFORD t=%.0f %s: no handler\n", Server::instance->timeManager.currentTime, Server::instance->gameSet->commissions.getString(commission).c_str());
			return 0.0f;
		}
		ServerGameObject* player = handler->getPlayer();
		static const std::pair<int, int> costItems[3] = { // as in server.cpp
			{Tags::PDITEM_FOOD, Tags::PDITEM_FOOD_COST},
			{Tags::PDITEM_WOOD, Tags::PDITEM_WOOD_COST},
			{Tags::PDITEM_GOLD, Tags::PDITEM_GOLD_COST},
		};
		float left[3];
		for (int r = 0; r < 3; r++)
			left[r] = player->getItem(costItems[r].first);
		// takes count times the type's cost from these resources, if they have it
		auto pay = [&](float* from, const GameObjBlueprint* type, int count) {
			float after[3];
			for (int r = 0; r < 3; r++) {
				after[r] = from[r] - count * std::max(0.0f, type->getStartingItemValue(costItems[r].second));
				if (after[r] < 0.0f)
					return false;
			}
			std::copy(std::begin(after), std::end(after), from);
			return true;
		};
		// the foundations this commission has started already, when it is active
		const CommissionInstance* active = nullptr;
		for (const CommissionInstance& ci : player->aiController.commissionInstances)
			if (ci.blueprint == commission && ci.handlerObject.get() == handler)
				active = &ci;
		SrvScriptContext hctx(Server::instance, handler);
		const std::vector<int> needs = AICharacterNeeds(commission, &hctx, forceBalance);
		for (size_t ri = 0; ri < commission->characterRequirements.size(); ri++) {
			const auto& req = commission->characterRequirements[ri];
			const int missing = needs[ri] - (int)req.fdAlreadyHaving->eval(&hctx).size();
			if (missing <= 0)
				continue;
			bool paid = false;
			for (const auto& entry : req.ladder->entries) {
				if (!AISpawnAllowed(entry.type, entry.finder->eval(&hctx)))
					continue;
				if (pay(left, entry.type, missing)) {
					paid = true;
					break;
				}
				if (bestQuality)
					break;
			}
			if (!paid) {
				// "WKB_TRACE_AFFORD=<player id>": why that player's army commissions can't be afforded
				if (const char* e = getenv("WKB_TRACE_AFFORD"); e && (uint32_t)atoi(e) == player->id)
					printf("AFFORD t=%.0f %s: requirement %zu (%s) misses %d, left food %.0f wood %.0f gold %.0f\n", Server::instance->timeManager.currentTime,
						Server::instance->gameSet->commissions.getString(commission).c_str(), ri, req.ladder->entries.empty() ? "-" : req.ladder->entries[0].type->name.c_str(),
						missing, left[0], left[1], left[2]);
				if (const char* e = getenv("WKB_TRACE_AFFORD"); e && (uint32_t)atoi(e) == player->id)
					for (const auto& entry : req.ladder->entries) {
						const auto found = entry.finder->eval(&hctx);
						std::string names;
						for (ServerGameObject* b : found)
							names += " " + b->blueprint->name + "(class " + std::to_string(b->blueprint->bpClass) + ")";
						printf("AFFORD   %s: %zu buildings%s, allowed %d\n", entry.type->name.c_str(), found.size(), names.c_str(), (int)AISpawnAllowed(entry.type, found));
					}
				return 0.0f;
			}
		}
		for (size_t i = 0; i < commission->buildingRequirements.size(); i++) {
			const auto& req = commission->buildingRequirements[i];
			int missing = dm::toInt(req.vdCountNeeded->eval(&hctx)) - (int)req.fdAlreadyHaving->eval(&hctx).size();
			if (active && i < active->buildingReqInsts.size())
				for (const SrvGORef& foundation : active->buildingReqInsts[i].foundations)
					if (foundation)
						missing--;
			if (missing > 0 && !pay(left, req.bpBuilding, missing))
				return 0.0f;
		}
		if (const char* e = getenv("WKB_TRACE_AFFORD"); e && (uint32_t)atoi(e) == player->id) {
			std::string list;
			for (size_t ri = 0; ri < needs.size(); ri++)
				list += " " + std::to_string(needs[ri]);
			printf("AFFORD t=%.0f %s: affordable, needs%s\n", Server::instance->timeManager.currentTime, Server::instance->gameSet->commissions.getString(commission).c_str(), list.c_str());
		}
		return 1.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		commission = gs.commissions.readPtr(gsf);
		fHandler.reset(ReadFinder(gsf, gs));
		while (!gsf.eol) {
			const std::string flag = gsf.nextString();
			if (flag == "BEST_QUALITY")
				bestQuality = true;
			else if (flag == "FORCE_BALANCE")
				forceBalance = true;
			else if (flag.empty())
				break;
		}
	}
};

// AVERAGE_, MAX_, MIN_ and TOTAL_VALUE_TAG_INTERPRETATION <value tag> <finder> (mods; RE repo
// docs/re/keyword-coverage.md): the value tag's interpretation over every object found, 0 with
// none. WKB.exe's (0x4558f0, 0x466d80, 0x467c90, 0x46baf0) read the first object on every pass
// and its MIN never leaves FLT_MAX; wkbai does what the names say.
struct ValueValueTagAggregate : ValueDeterminer {
	enum Mode { AVERAGE, MAX, MIN, TOTAL } mode;
	int valueTag = 0;
	std::unique_ptr<ObjectFinder> fnd;
	ValueValueTagAggregate(Mode mode) : mode(mode) {}
	virtual float eval(ScriptContext* ctx) override {
		float total = 0.0f, best = 0.0f;
		int n = 0;
		for (CommonGameObject* obj : fnd->eval(ctx)) {
			ValueDeterminer* vd = nullptr;
			auto it = obj->blueprint->mappedValueTags.find(valueTag);
			if (it != obj->blueprint->mappedValueTags.end())
				vd = it->second;
			else
				vd = ctx->gameState->gameSet->valueTags[valueTag].get();
			if (!vd)
				continue;
			float v;
			{
				auto _ = ctx->changeSelf(obj);
				v = vd->eval(ctx);
			}
			if (n == 0 || (mode == MAX && v > best) || (mode == MIN && v < best))
				best = v;
			total += v;
			n++;
		}
		if (n == 0)
			return 0.0f;
		return mode == AVERAGE ? total / n : mode == TOTAL ? total : best;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		valueTag = gs.valueTags.readIndex(gsf);
		fnd.reset(ReadFinder(gsf, gs));
	}
};

// FORMATION_DIMENSION_MAX <finder> (WKB.exe 0x45f730): the first formation's larger dimension
// (width or depth) in metres, 0 without one
struct ValueFormationDimensionMax : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fnd;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer())
			return 0.0f;
		for (CommonGameObject* obj : fnd->eval(ctx))
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION)
				return ((ServerGameObject*)obj)->formationController.maxDimension();
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { fnd.reset(ReadFinder(gsf, gs)); }
};

// IS_FORMED <finder> (WKB.exe 0x463570): 1 when every object found is a formation that has formed
// up (no member still walking to its place); nothing found also gives 1, as the original's
struct ValueIsFormed : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fnd;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer())
			return 0.0f;
		for (CommonGameObject* obj : fnd->eval(ctx))
			if (obj->blueprint->bpClass != Tags::GAMEOBJCLASS_FORMATION || !((ServerGameObject*)obj)->formationController.isFormedUp())
				return 0.0f;
		return 1.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { fnd.reset(ReadFinder(gsf, gs)); }
};

// LENGTH_OF_PATH_REMAINING <finder> (WKB.exe 0x465bb0): the first object's walk still ahead in
// metres on the ground, 0 when it isn't walking
struct ValueLengthOfPathRemaining : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fnd;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer())
			return 0.0f;
		ServerGameObject* obj = (ServerGameObject*)fnd->getFirst(ctx);
		return obj ? obj->movementController.remainingPathLength(obj->position) : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { fnd.reset(ReadFinder(gsf, gs)); }
};

// NUM_DISCOVERED_BUILDINGS <finder A> <finder B> (WKB.exe 0x4681f0): for the first pair of
// different players (A's, B's), how many of B's buildings A has discovered (IS_DISCOVERED's
// record: once seen, discovered for good)
struct ValueNumDiscoveredBuildings : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fA, fB;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer())
			return 0.0f;
		const auto as = fA->eval(ctx), bs = fB->eval(ctx);
		for (CommonGameObject* a : as) {
			CommonGameObject* pa = a->getPlayer();
			if (!pa)
				continue;
			for (CommonGameObject* b : bs) {
				CommonGameObject* pb = b->getPlayer();
				if (!pb || pb == pa)
					continue;
				int count = 0;
				std::vector<CommonGameObject*> stack{ pb };
				while (!stack.empty()) {
					CommonGameObject* o = stack.back();
					stack.pop_back();
					for (auto& [type, list] : o->children)
						for (auto* child : list)
							stack.push_back(child);
					if (o->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING)
						continue;
					if (ValueIsDiscovered::discovered.count({ pa->id, o->id }) || SeenByPlayer(ctx, o, pa))
						count++;
				}
				return (float)count;
			}
		}
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fA.reset(ReadFinder(gsf, gs));
		fB.reset(ReadFinder(gsf, gs));
	}
};

// COMMISSION_POSSIBLE "<commission>" <finder> (WKB.exe 0x4591a0): 1 when every requirement of the
// commission can be met for the first object found (the commissioning building or village). What
// the original's per-requirement test checks wasn't traced; wkbai's reading: an upgrade needs a
// building that supports it, characters and buildings can always be made.
struct ValueCommissionPossible : ValueDeterminer {
	const GSCommission* commission = nullptr;
	std::unique_ptr<ObjectFinder> fHandler;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer() || !commission)
			return 0.0f;
		ServerGameObject* handler = (ServerGameObject*)fHandler->getFirst(ctx);
		if (!handler)
			return 0.0f;
		SrvScriptContext hctx(Server::instance, handler);
		for (const auto& req : commission->upgradeRequirements)
			if (req.fdSupportedBuildings && req.fdSupportedBuildings->eval(&hctx).empty())
				return 0.0f;
		return 1.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		commission = gs.commissions.readPtr(gsf);
		fHandler.reset(ReadFinder(gsf, gs));
	}
};

// WITHIN_ARC <finder A> <finder B> <offset deg> <arc deg> <range> and WITHIN_ARC_TOWARDS <finder A>
// <finder T> <finder B> <arc deg> <range> (WKB.exe 0x46cd10, 0x46d870): 1 when every B is within
// range of every A (0: any distance) and inside the arc, its full width in degrees, half either
// side of A's facing turned by the offset, or of the way from A to the centre of T's objects.
// Nothing found gives 1, as the original's.
struct ValueWithinArc : ValueDeterminer {
	bool towards;
	std::unique_ptr<ObjectFinder> fA, fT, fB;
	std::unique_ptr<ValueDeterminer> vOffset, vArc, vRange;
	ValueWithinArc(bool towards) : towards(towards) {}
	static float wrap(float a) {
		a = std::fmod(a, 6.2831853f);
		return a < 0.0f ? a + 6.2831853f : a;
	}
	virtual float eval(ScriptContext* ctx) override {
		const auto as = fA->eval(ctx), bs = fB->eval(ctx);
		Vector3 centre;
		if (towards) {
			const auto ts = fT->eval(ctx);
			if (ts.empty())
				return 0.0f;
			for (CommonGameObject* t : ts)
				centre += t->position;
			centre = centre / (float)ts.size();
		}
		const float offset = towards ? 0.0f : vOffset->eval(ctx) * 3.14159265f / 180.0f;
		const float half = vArc->eval(ctx) * 3.14159265f / 180.0f * 0.5f;
		const float range = vRange->eval(ctx), r2 = range * range;
		for (CommonGameObject* a : as) {
			// wkbai's facing (sin y, -cos y) has the angle y - pi/2 in the x-z plane
			const float phi = towards ? wrap(dm::atan2(centre.z - a->position.z, centre.x - a->position.x))
				: wrap(a->orientation.y - offset - 1.5707963f);
			for (CommonGameObject* b : bs) {
				const float dx = b->position.x - a->position.x, dz = b->position.z - a->position.z;
				const float d2 = dx * dx + dz * dz;
				if (r2 != 0.0f && d2 > r2)
					return 0.0f;
				if (d2 <= 0.0f)
					continue;
				float diff = wrap(dm::atan2(dz, dx)) - phi;
				if (diff < 0.0f)
					diff += 6.2831853f;
				if (!(diff <= half || diff >= 6.2831853f - half))
					return 0.0f;
			}
		}
		return 1.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fA.reset(ReadFinder(gsf, gs));
		if (towards)
			fT.reset(ReadFinder(gsf, gs));
		fB.reset(ReadFinder(gsf, gs));
		if (!towards)
			vOffset.reset(ReadValueDeterminer(gsf, gs));
		vArc.reset(ReadValueDeterminer(gsf, gs));
		vRange.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ValueAverageItemValue : ValueDeterminer {
	int item;
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		auto objList = finder->eval(ctx);
		if (objList.empty()) {
			return 0.0f;
		}
		float sum = 0.0f;
		for (CommonGameObject* obj : objList) {
			sum += obj->getItem(item);
		}
		return sum / (float)objList.size();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		item = gs.items.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

// The way an object faces: orientation.y as movement sets it, dm::atan2(dir.x, -dir.z)
static Vector3 FacingDirection(const CommonGameObject* obj)
{
	const float angle = obj->orientation.y;
	return { dm::sin(angle), 0.0f, -dm::cos(angle) };
}

// IS_IN_FRONT_OF / IS_BEHIND <subject> <object>: the subject is in front of / behind the
// object, as the object faces ("I'm Attacking HI Formed up From the Front":
// IS_IN_FRONT_OF FINDER_SELF FINDER_TARGET)
struct ValueIsInFrontOf : ValueDeterminer {
	std::unique_ptr<ObjectFinder> subjectFinder, objectFinder;
	bool behind = false;
	ValueIsInFrontOf(bool behind = false) : behind(behind) {}
	virtual float eval(ScriptContext* ctx) override {
		// TODO Handle multiple objects from the finder
		const auto* subject = subjectFinder->getFirst(ctx);
		const auto* object = objectFinder->getFirst(ctx);
		if (!subject || !object)
			return 0.0f;
		const float d = FacingDirection(object).dot(subject->position - object->position);
		return (behind ? d < 0.0f : d > 0.0f) ? 1.0f : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		subjectFinder.reset(ReadFinder(gsf, gs));
		objectFinder.reset(ReadFinder(gsf, gs));
	}
};

// NUM_ORDERS <finder>: the orders in the first object's queue
struct ValueNumOrders : ValueDeterminer {
	std::unique_ptr<ObjectFinder> finder;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		auto* obj = finder->getFirst(ctx);
		return obj ? (float)((ServerGameObject*)obj)->orderConfig.orders.size() : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

// DOING_SAME_ORDER <a> <b>: both have a current order, of the same type (double-click selects
// the units doing what the clicked one does)
struct ValueDoingSameOrder : ValueDeterminer {
	std::unique_ptr<ObjectFinder> fa, fb;
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		auto* a = (ServerGameObject*)fa->getFirst(ctx);
		auto* b = (ServerGameObject*)fb->getFirst(ctx);
		if (!a || !b)
			return 0.0f;
		const Order* oa = a->orderConfig.getCurrentOrder();
		const Order* ob = b->orderConfig.getCurrentOrder();
		return (oa && ob && oa->blueprint == ob->blueprint) ? 1.0f : 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fa.reset(ReadFinder(gsf, gs));
		fb.reset(ReadFinder(gsf, gs));
	}
};

// CAN_TRAVERSE_TILE <traveller> <place>: the traveller could stand on the tile of the place
// (passengers: the vessel is not at sea). CAN_TRAVERSE_NEIGHBOURING_TILE <place> <travellers>:
// one of the 8 tiles around the place can take all the travellers (they can disembark).
struct ValueCanTraverseTile : ValueDeterminer {
	std::unique_ptr<ObjectFinder> f1, f2;
	bool neighbouring;
	ValueCanTraverseTile(bool neighbouring) : neighbouring(neighbouring) {}
	virtual float eval(ScriptContext* ctx) override {
		if (!ctx->isServer()) return fail(ctx);
		if (!neighbouring) {
			auto* traveller = f1->getFirst(ctx);
			auto* place = f2->getFirst(ctx);
			if (!traveller || !place)
				return 0.0f;
			return MovementController::isTileBlocked(traveller->blueprint, (int)(place->position.x / 5.0f), (int)(place->position.z / 5.0f)) ? 0.0f : 1.0f;
		}
		auto* place = f1->getFirst(ctx);
		auto travellers = f2->eval(ctx);
		if (!place || travellers.empty())
			return 0.0f;
		const int px = (int)(place->position.x / 5.0f), pz = (int)(place->position.z / 5.0f);
		for (int dz = -1; dz <= 1; dz++)
			for (int dx = -1; dx <= 1; dx++) {
				if (dx == 0 && dz == 0)
					continue;
				bool all = true;
				for (CommonGameObject* t : travellers)
					if (MovementController::isTileBlocked(t->blueprint, px + dx, pz + dz)) { all = false; break; }
				if (all)
					return 1.0f;
			}
		return 0.0f;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		f1.reset(ReadFinder(gsf, gs));
		f2.reset(ReadFinder(gsf, gs));
	}
};

// RANDOM_FRACTION: a random number in [0, 1)
struct ValueRandomFraction : ValueDeterminer {
	virtual float eval(ScriptContext* ctx) override { return (float)ScriptRand(ctx) / ((float)SIM_RAND_MAX + 1.0f); }
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

ValueDeterminer *ReadValueDeterminer(::GSFileParser &gsf, const ::GameSet &gs)
{
	ValueDeterminer *vd;
	auto strtag = gsf.nextTag();
	switch (Tags::VALUE_tagDict.getTagID(strtag.c_str())) {
	case Tags::VALUE_CONSTANT: vd = new ValueConstant(gsf.nextFloat()); return vd;
	case Tags::VALUE_DEFINED_VALUE: {
		std::string name = gsf.nextString(true);
		auto it = gs.definedValues.find(name);
		if (it == gs.definedValues.end()) {
			// e.g. defined in a linked file that a mod combination is missing
			printf("WARNING: Defined value \"%s\" not found at %s, using 0\n", name.c_str(), gsf.locate().c_str());
			return new ValueConstant(0.0f);
		}
		return new ValueConstant(it->second);
	}
	case Tags::VALUE_ITEM_VALUE: vd = new ValueItemValue; break;
	case Tags::VALUE_OBJECT_ID: if (gs.version >= gs.GSVERSION_WKBATTLES) vd = new ValueObjectId_Battles; else vd = new ValueObjectId_WKO; break;
	case Tags::VALUE_OBJECT_CLASS: vd = new ValueObjectClass; break;
	case Tags::VALUE_EQUATION_RESULT: vd = new ValueEquationResult; break;
	case Tags::VALUE_IS_SUBSET_OF: vd = new ValueIsSubsetOf; break;
	case Tags::VALUE_NUM_OBJECTS: vd = new ValueNumObjects; break;
	case Tags::VALUE_CAN_REACH: vd = new ValueCanReach; break;
	case Tags::VALUE_IS_ACCESSIBLE: vd = new ValueIsAccessible; break;
	case Tags::VALUE_HAS_APPEARANCE: vd = new ValueHasAppearance; break;
	case Tags::VALUE_SAME_PLAYER: vd = new ValueSamePlayer; break;
	case Tags::VALUE_OBJECT_TYPE: vd = new ValueObjectType; break;
	case Tags::VALUE_DISTANCE_BETWEEN: vd = new ValueDistanceBetween; break;
	case Tags::VALUE_DISTANCE_BETWEEN_INCLUDING_RADIUS: { auto* d = new ValueDistanceBetween; d->includeRadius = true; vd = d; break; }
	case Tags::VALUE_VALUE_TAG_INTERPRETATION: vd = new ValueValueTagInterpretation; break;
	case Tags::VALUE_DIPLOMATIC_STATUS_AT_LEAST: vd = new ValueDiplomaticStatusAtLeast; break;
	case Tags::VALUE_ARE_ASSOCIATED: vd = new ValueAreAssociated; break;
	case Tags::VALUE_BLUEPRINT_ITEM_VALUE: vd = new ValueBlueprintItemValue; break;
	case Tags::VALUE_TOTAL_ITEM_VALUE: vd = new ValueTotalItemValue; break;
	case Tags::VALUE_IS_IDLE: vd = new ValueIsIdle; break;
	case Tags::VALUE_FINDER_RESULTS_COUNT: vd = new ValueFinderResultsCount; break;
	case Tags::VALUE_HAS_DIRECT_LINE_OF_SIGHT_TO: vd = new ValueHasDirectLineOfSightTo; break;
	case Tags::VALUE_WATER_BENEATH: vd = new ValueWaterBeneath; break;
	case Tags::VALUE_ANGLE_BETWEEN: vd = new ValueAngleBetween; break;
	case Tags::VALUE_IS_MUSIC_PLAYING: vd = new ValueIsMusicPlaying; break;
	case Tags::VALUE_CURRENTLY_DOING_ORDER: vd = new ValueCurrentlyDoingOrder; break;
	case Tags::VALUE_CURRENTLY_DOING_TASK: vd = new ValueCurrentlyDoingTask; break;
	case Tags::VALUE_TILE_ITEM: vd = new ValueTileItem; break;
	case Tags::VALUE_NUM_ASSOCIATES: vd = new ValueNumAssociates; break;
	case Tags::VALUE_NUM_ASSOCIATORS: vd = new ValueNumAssociators; break;
	case Tags::VALUE_BUILDING_TYPE: vd = new ValueBuildingType; break;
	case Tags::VALUE_BUILDING_TYPE_OPERAND: vd = new ValueBuildingType; break;
	case Tags::VALUE_NUM_REFERENCERS: vd = new ValueNumReferencers; break;
	case Tags::VALUE_INDEXED_ITEM_VALUE: vd = new ValueIndexedItemValue; break;
	case Tags::VALUE_WITHIN_FORWARD_ARC: vd = new ValueWithinForwardArc; break;
	case Tags::VALUE_MAP_WIDTH: vd = new ValueMapWidth; break;
	case Tags::VALUE_MAP_DEPTH: vd = new ValueMapDepth; break;
	case Tags::VALUE_IS_DISABLED: vd = new ValueIsDisabled; break;
	case Tags::VALUE_IS_DISCOVERED: vd = new ValueIsDiscovered; break;
	case Tags::VALUE_IS_VISIBLE: vd = new ValueIsVisible; break;
	case Tags::VALUE_COULD_REACH: vd = new ValueCouldReach; break;
	case Tags::VALUE_AI_CONTROLLED: vd = new ValueAiControlled; break;
	case Tags::VALUE_GRADIENT_IN_FRONT: vd = new ValueGradientInFront; break;
	case Tags::VALUE_AVERAGE_EQUATION_RESULT: vd = new ValueAverageEquationResult; break;
	case Tags::VALUE_CAN_AFFORD_COMMISSION: vd = new ValueCanAffordCommission; break;
	case Tags::VALUE_AVERAGE_ITEM_VALUE: vd = new ValueAverageItemValue; break;
	case Tags::VALUE_IS_IN_FRONT_OF: vd = new ValueIsInFrontOf; break;
	default:
		// keywords of the original without a tag in wkbre2's list
		if (strtag == "IS_BEHIND") { vd = new ValueIsInFrontOf(true); break; }
		if (strtag == "CAMPAIGN_FLAG") { vd = new ValueCampaignFlag; break; }
		if (strtag == "UNITS_NEAR_POSITION") { vd = new ValueUnitsNearPosition; break; }
		if (strtag == "NUM_ORDERS") { vd = new ValueNumOrders; break; }
		if (strtag == "DOING_SAME_ORDER") { vd = new ValueDoingSameOrder; break; }
		if (strtag == "CAN_TRAVERSE_TILE") { vd = new ValueCanTraverseTile(false); break; }
		if (strtag == "CAN_TRAVERSE_NEIGHBOURING_TILE") { vd = new ValueCanTraverseTile(true); break; }
		if (strtag == "RANDOM_FRACTION") { vd = new ValueRandomFraction; break; }
		if (strtag == "MIN_EQUATION_RESULT") { vd = new ValueEquationResultOver(ValueEquationResultOver::MIN); break; }
		if (strtag == "MAX_EQUATION_RESULT") { vd = new ValueEquationResultOver(ValueEquationResultOver::MAX); break; }
		if (strtag == "TOTAL_EQUATION_RESULT") { vd = new ValueEquationResultOver(ValueEquationResultOver::TOTAL); break; }
		if (strtag == "DIPLOMATIC_STATUS_IS") { vd = new ValueDiplomaticStatusIs; break; }
		if (strtag == "AVERAGE_VALUE_TAG_INTERPRETATION") { vd = new ValueValueTagAggregate(ValueValueTagAggregate::AVERAGE); break; }
		if (strtag == "MAX_VALUE_TAG_INTERPRETATION") { vd = new ValueValueTagAggregate(ValueValueTagAggregate::MAX); break; }
		if (strtag == "MIN_VALUE_TAG_INTERPRETATION") { vd = new ValueValueTagAggregate(ValueValueTagAggregate::MIN); break; }
		if (strtag == "TOTAL_VALUE_TAG_INTERPRETATION") { vd = new ValueValueTagAggregate(ValueValueTagAggregate::TOTAL); break; }
		if (strtag == "FORMATION_DIMENSION_MAX") { vd = new ValueFormationDimensionMax; break; }
		if (strtag == "IS_FORMED") { vd = new ValueIsFormed; break; }
		if (strtag == "LENGTH_OF_PATH_REMAINING") { vd = new ValueLengthOfPathRemaining; break; }
		if (strtag == "NUM_DISCOVERED_BUILDINGS") { vd = new ValueNumDiscoveredBuildings; break; }
		if (strtag == "COMMISSION_POSSIBLE") { vd = new ValueCommissionPossible; break; }
		if (strtag == "WITHIN_ARC") { vd = new ValueWithinArc(false); break; }
		if (strtag == "WITHIN_ARC_TOWARDS") { vd = new ValueWithinArc(true); break; }
		if (const char* signature = FindStubSignature(valueStubSignatures, strtag)) {
			vd = new ValueStub(strtag, signature);
			printf("WARNING: Value determiner %s is not implemented (arguments read, evaluates to 0) at %s\n", strtag.c_str(), gsf.locate().c_str());
			break;
		}
		vd = new ValueUnknown(strtag);
		printf("WARNING: Unknown value determiner %s at %s\n", strtag.c_str(), gsf.locate().c_str());
		break;
	}
	vd->parse(gsf, gs);
	return vd;
}

// Unary equation nodes

struct UnaryEnode : ValueDeterminer {
	std::unique_ptr<ValueDeterminer> a;
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		a.reset(ReadEquationNode(gsf, gs));
	}
};

struct EnodeNot : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) <= 0.0f; }
};

struct EnodeIsZero : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) == 0.0f; }
};

struct EnodeIsPositive : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) > 0.0f; }
};

struct EnodeIsNegative : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) < 0.0f; }
};

struct EnodeAbsoluteValue : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return std::abs(a->eval(ctx)); }
};

struct EnodeCeil : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return std::ceil(a->eval(ctx)); }
};

struct EnodeNegate : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return -a->eval(ctx); }
};

struct EnodeRandomUpTo : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return RandomFromZeroToOne(ctx) * a->eval(ctx); }
};

struct EnodeRound : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return std::round(a->eval(ctx)); }
};

struct EnodeTrunc : UnaryEnode {
	virtual float eval(ScriptContext* ctx) override { return std::trunc(a->eval(ctx)); }
};

// Binary equation nodes

struct BinaryEnode : ValueDeterminer {
	std::unique_ptr<ValueDeterminer> a, b;
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		a.reset(ReadEquationNode(gsf, gs));
		b.reset(ReadEquationNode(gsf, gs));
	}
};

struct EnodeAddition : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) + b->eval(ctx); }
};

struct EnodeSubtraction : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) - b->eval(ctx); }
};

struct EnodeMultiplication : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) * b->eval(ctx); }
};

struct EnodeDivision : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) / b->eval(ctx); }
};

struct EnodeAnd : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return (a->eval(ctx) > 0.0f) && (b->eval(ctx) > 0.0f); }
};

struct EnodeOr : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return (a->eval(ctx) > 0.0f) || (b->eval(ctx) > 0.0f); }
};

struct EnodeLessThan : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) < b->eval(ctx); }
};

struct EnodeLessThanOrEqualTo : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) <= b->eval(ctx); }
};

struct EnodeGreaterThan : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) > b->eval(ctx); }
};

struct EnodeGreaterThanOrEqualTo : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) >= b->eval(ctx); }
};

struct EnodeEquals : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return a->eval(ctx) == b->eval(ctx); }
};

struct EnodeMax : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return std::max(a->eval(ctx), b->eval(ctx)); }
};

struct EnodeMin : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override { return std::min(a->eval(ctx), b->eval(ctx)); }
};

struct EnodeRandomInteger : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override {
		int x = dm::toInt(a->eval(ctx)), y = dm::toInt(b->eval(ctx));
		return (float)(ScriptRand(ctx) % (y - x + 1) + x);
	}
};

struct EnodeRandomRange : BinaryEnode {
	virtual float eval(ScriptContext* ctx) override {
		float x = a->eval(ctx), y = b->eval(ctx);
		return RandomFromZeroToOne(ctx) * (y - x) + x;
	}
};

// Ternary equation nodes

struct TernaryEnode : ValueDeterminer {
	std::unique_ptr<ValueDeterminer> a, b, c;
	virtual void parse(GSFileParser &gsf, const GameSet &gs) override {
		a.reset(ReadEquationNode(gsf, gs));
		b.reset(ReadEquationNode(gsf, gs));
		c.reset(ReadEquationNode(gsf, gs));
	}
};

struct EnodeIfThenElse : TernaryEnode {
	virtual float eval(ScriptContext* ctx) override {
		if (a->eval(ctx) > 0.0f)
			return b->eval(ctx);
		else
			return c->eval(ctx);
	}
};

struct EnodeIsBetween : TernaryEnode {
	virtual float eval(ScriptContext* ctx) override {
		float x = a->eval(ctx), y = b->eval(ctx), z = c->eval(ctx);
		return (x > y && x < z) ? 1.0f : 0.0f;
	}
};

// Quaternary equation nodes

struct QuaternaryEnode : ValueDeterminer {
	std::unique_ptr<ValueDeterminer> a, b, c, d;
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		a.reset(ReadEquationNode(gsf, gs));
		b.reset(ReadEquationNode(gsf, gs));
		c.reset(ReadEquationNode(gsf, gs));
		d.reset(ReadEquationNode(gsf, gs));
	}
};

struct EnodeFrontBackLeftRight : QuaternaryEnode {
	std::unique_ptr<ObjectFinder> f_unit, f_target;
	virtual float eval(ScriptContext* ctx) override {
		CommonGameObject* unit = f_unit->getFirst(ctx);
		CommonGameObject* target = f_unit->getFirst(ctx);
		if (!(unit && target))
			return 0.0f;
		Vector3 vec = unit->position - target->position;
		if (std::abs(vec.z) > std::abs(vec.x)) {
			// Front/back
			if (vec.z >= 0.0f) return a->eval(ctx);
			else return b->eval(ctx);
		}
		else {
			// Left/right
			if (vec.x < 0.0f) return c->eval(ctx);
			else return d->eval(ctx);
		}

	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		f_unit.reset(ReadFinder(gsf, gs));
		f_target.reset(ReadFinder(gsf, gs));
		QuaternaryEnode::parse(gsf, gs);
	}
};


ValueDeterminer *ReadEquationNode(::GSFileParser &gsf, const ::GameSet &gs)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string strtag = gsf.nextTag();
		if (strtag == "END_EQUATION")
			return new ValueUnknown("<empty EQUATION>");
		else if (strtag == "ENODE") {
			const char *oldcur = gsf.cursor;
			ValueDeterminer *vd;
			std::string nodename = gsf.nextString();
			switch (Tags::ENODE_tagDict.getTagID(nodename.c_str())) {
			case Tags::ENODE_ADDITION: vd = new EnodeAddition; break;
			case Tags::ENODE_NEGATE: vd = new EnodeNegate; break;
			case Tags::ENODE_SUBTRACTION: vd = new EnodeSubtraction; break;
			case Tags::ENODE_MULTIPLICATION: vd = new EnodeMultiplication; break;
			case Tags::ENODE_DIVISION: vd = new EnodeDivision; break;
			case Tags::ENODE_NOT: vd = new EnodeNot; break;
			case Tags::ENODE_IS_ZERO: vd = new EnodeIsZero; break;
			case Tags::ENODE_IS_POSITIVE: vd = new EnodeIsPositive; break;
			case Tags::ENODE_IS_NEGATIVE: vd = new EnodeIsNegative; break;
			case Tags::ENODE_ABSOLUTE_VALUE: vd = new EnodeAbsoluteValue; break;
			case Tags::ENODE_RANDOM_UP_TO: vd = new EnodeRandomUpTo; break;
			case Tags::ENODE_ROUND: vd = new EnodeRound; break;
			case Tags::ENODE_TRUNC: vd = new EnodeTrunc; break;
			case Tags::ENODE_AND: vd = new EnodeAnd; break;
			case Tags::ENODE_OR: vd = new EnodeOr; break;
			case Tags::ENODE_LESS_THAN: vd = new EnodeLessThan; break;
			case Tags::ENODE_LESS_THAN_OR_EQUAL_TO: vd = new EnodeLessThanOrEqualTo; break;
			case Tags::ENODE_GREATER_THAN: vd = new EnodeGreaterThan; break;
			case Tags::ENODE_GREATER_THAN_OR_EQUAL_TO: vd = new EnodeGreaterThanOrEqualTo; break;
			case Tags::ENODE_EQUALS: vd = new EnodeEquals; break;
			case Tags::ENODE_MAX: vd = new EnodeMax; break;
			case Tags::ENODE_MIN: vd = new EnodeMin; break;
			case Tags::ENODE_RANDOM_INTEGER: vd = new EnodeRandomInteger; break;
			case Tags::ENODE_RANDOM_RANGE: vd = new EnodeRandomRange; break;
			case Tags::ENODE_IF_THEN_ELSE: vd = new EnodeIfThenElse; break;
			case Tags::ENODE_IS_BETWEEN: vd = new EnodeIsBetween; break;
			case Tags::ENODE_FRONT_BACK_LEFT_RIGHT: vd = new EnodeFrontBackLeftRight; break;
			default:
				if (nodename == "CEIL") { vd = new EnodeCeil; break; }
				gsf.cursor = oldcur;
				return ReadValueDeterminer(gsf, gs);
			}
			vd->parse(gsf, gs);
			return vd;
		}
		gsf.advanceLine();
	}
	ferr("Equation reached end of file without END_EQUATION!");
	return nullptr;
}

//}