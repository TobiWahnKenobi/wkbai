// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "actions.h"
#include "../util/ScriptProfile.h"
#include "../util/DetMath.h"
#include "../terrain.h"
#include "finder.h"
#include "../util/GSFileParser.h"
#include "gameset.h"
#include "../util/util.h"
#include "../server.h"
#include "../network.h"
#include "ScriptContext.h"
#include "../BreakpointManager.h"
#include "../Order.h"
#include "../settings.h"

#include <cassert>
#include <functional>
#include <set>
#include <string_view>
#include <map>
#include <string>
#include <typeinfo>
#include <SDL3/SDL_timer.h>
#include <nlohmann/json.hpp>
#include "../util/SimRandom.h"

static bool traceMessageEnabled(std::string_view message)
{
	const auto it = g_settings.find("tracePrefixFilter");
	if (it == g_settings.end())
		return false;
	if (!it->is_string())
		return false;
	const std::string& filter = it->get_ref<const std::string&>();
	return message.substr(0, filter.size()) == filter;
}

struct ActionUnknown : Action {
	std::string name, location;
	virtual void run(SrvScriptContext* ctx) override {
		ferr("Unknown action %s at %s!", name.c_str(), location.c_str());
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {}
	ActionUnknown(const std::string& name, const std::string& location) : name(name), location(location) {}
};

struct ActionTrace : Action {
	std::string message;
	virtual void run(SrvScriptContext* ctx) override {
		if (!traceMessageEnabled(message))
			return;
		printf("Trace: %s\n", message.c_str());
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		message = gsf.nextString(true);
	}
	ActionTrace() {}
	ActionTrace(std::string &&message) : message(message) {}
};

struct ActionTraceValue : Action {
	std::string message;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		if (!traceMessageEnabled(message))
			return;
		printf("Trace Value: %s %f\n", message.c_str(), value->eval(ctx));
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		message = gsf.nextString(true);
		value.reset(ReadValueDeterminer(gsf, gs));
	}
	ActionTraceValue() {}
	ActionTraceValue(std::string &&message, ValueDeterminer *value) : message(message), value(value) {}
};

struct ActionTraceFinderResults : Action {
	std::string message;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!traceMessageEnabled(message))
			return;
		auto vec = finder->eval(ctx);
		printf("Trace Finder: %s\n %zi objects:\n", message.c_str(), vec.size());
		for (ServerGameObject *obj : vec)
			printf(" - %i %s\n", obj->id, obj->blueprint->getFullName().c_str());
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		message = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionTracePosition : Action {
	std::string message;
	std::unique_ptr<PositionDeterminer> position;
	virtual void run(SrvScriptContext* ctx) override {
		if (!traceMessageEnabled(message))
			return;
		OrientedPosition result = position->eval(ctx);
		printf("Trace Position: %s\n   Position: %f %f %f\n   Orientation: %f %f %f\n", message.c_str(),
			result.position.x, result.position.y, result.position.z,
			result.rotation.x, result.rotation.y, result.rotation.z);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		message = gsf.nextString(true);
		position.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

struct ActionTracePositionsOf : Action {
	std::string message;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!traceMessageEnabled(message))
			return;
		auto vec = finder->eval(ctx);
		printf("Trace Positions of objects: %s\n %zi objects:\n", message.c_str(), vec.size());
		for (ServerGameObject* obj : vec) {
			printf(" - %i %s\n   Position: %f %f %f\n", obj->id, obj->blueprint->getFullName().c_str(),
				obj->position.x, obj->position.y, obj->position.z);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		message = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionUponCondition : Action {
	std::unique_ptr<ValueDeterminer> value;
	ActionSequence trueList, falseList;
	virtual void run(SrvScriptContext* ctx) override {
		if (value->eval(ctx) > 0.0f)
			trueList.run(ctx);
		else
			falseList.run(ctx);
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		value.reset(ReadValueDeterminer(gsf, gs));
		gsf.advanceLine();

		ActionSequence *curlist = &trueList;
		while (!gsf.eof) {
			std::string strtag = gsf.nextTag();

			if (strtag == "ACTION")
				curlist->addActionFromGsf(gsf, gs);
			else if (strtag == "ELSE")
				curlist = &falseList;
			else if (strtag == "END_UPON_CONDITION")
				return;
			gsf.advanceLine();
		}
		ferr("END_UPON_CONDITION missing!");
	}
};

struct ActionSetItem : Action {
	int item;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		float val = value->eval(ctx);
		for (ServerGameObject *obj : finder->eval(ctx)) {
			obj->setItem(item, val);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		item = gs.items.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
		value.reset(ReadValueDeterminer(gsf, gs));
	}
	ActionSetItem() {}
	ActionSetItem(int item, ObjectFinder *finder, ValueDeterminer *value) : item(item), finder(finder), value(value) {}
};

struct ActionIncreaseItem : Action {
	int item;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		float val = value->eval(ctx);
		for (ServerGameObject *obj : finder->eval(ctx)) {
			obj->setItem(item, obj->getItem(item) + val);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		item = gs.items.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
		value.reset(ReadValueDeterminer(gsf, gs));
	}
	ActionIncreaseItem() {}
	ActionIncreaseItem(int item, ObjectFinder *finder, ValueDeterminer *value) : item(item), finder(finder), value(value) {}
};

struct ActionDecreaseItem : Action {
	int item;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		float val = value->eval(ctx);
		for (ServerGameObject *obj : finder->eval(ctx)) {
			obj->setItem(item, obj->getItem(item) - val);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		item = gs.items.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
		value.reset(ReadValueDeterminer(gsf, gs));
	}
	ActionDecreaseItem() {}
	ActionDecreaseItem(int item, ObjectFinder *finder, ValueDeterminer *value) : item(item), finder(finder), value(value) {}
};

struct ActionExecuteSequence : Action {
	const ActionSequence *sequence;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!sequence)
			return;
		for (ServerGameObject* obj : finder->eval(ctx)) {
			auto _1 = ctx->change(ctx->sequenceExecutor, ctx->getSelf());
			auto _2 = ctx->changeSelf(obj);
			sequence->run(ctx);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		sequence = gs.actionSequences.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
	ActionExecuteSequence() {}
	ActionExecuteSequence(ActionSequence *sequence, ObjectFinder *finder) : sequence(sequence), finder(finder) {}
};

struct ActionExecuteSequenceAfterDelay : Action {
	const ActionSequence *sequence;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> delay;
	virtual void run(SrvScriptContext* ctx) override {
		if (!sequence)
			return;
		Server::DelayedSequence ds;
		ds.executor = ctx->getSelf();
		ds.actionSequence = sequence;
		//ds.selfs = finder->eval(ctx);
		for (ServerGameObject *obj : finder->eval(ctx))
			ds.selfs.emplace_back(obj);
		game_time_t atTime = Server::instance->timeManager.currentTime + delay->eval(ctx);
		Server::instance->delayedSequences.insert(std::make_pair(atTime, ds));
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		sequence = gs.actionSequences.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
		delay.reset(ReadValueDeterminer(gsf, gs));
	}
	ActionExecuteSequenceAfterDelay() {}
	ActionExecuteSequenceAfterDelay(ActionSequence *sequence, ObjectFinder *finder, ValueDeterminer *delay) : sequence(sequence), finder(finder), delay(delay) {}
};

struct ActionPlayAnimationIfIdle : Action {
	int animationIndex;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		auto objs = finder->eval(ctx);
		for (ServerGameObject *obj : objs) {
			if (!obj->orderConfig.getCurrentOrder())
				obj->setAnimation(animationIndex);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		animationIndex = gs.animations.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
	ActionPlayAnimationIfIdle() {}
	ActionPlayAnimationIfIdle(int animTag, ObjectFinder *finder) : animationIndex(animTag), finder(finder) {}
};

struct ActionExecuteOneAtRandom : Action {
	ActionSequence actionseq;
	virtual void run(SrvScriptContext* ctx) override {
		if (!actionseq.actionList.empty()) {
			int x = SimRand() % actionseq.actionList.size();
			if (actionseq.debugInfo) {
				BreakpointManager::instance().checkAndBreak(actionseq.debugInfo->fileIndex, actionseq.debugInfo->actionLineIndices[x]);
			}
			actionseq.actionList[x]->run(ctx);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		actionseq.init(gsf, gs, "END_EXECUTE_ONE_AT_RANDOM");
	}
};

struct ActionTerminateThisTask : Action {
	virtual void run(SrvScriptContext* ctx) override {
		if (Order *order = ctx->getSelf()->orderConfig.getCurrentOrder())
			order->getCurrentTask()->terminate();
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {}
};

struct ActionTerminateThisOrder : Action {
	bool endsOrder() const override { return true; }
	virtual void run(SrvScriptContext* ctx) override {
		if (Order *order = ctx->getSelf()->orderConfig.getCurrentOrder())
			order->terminate();
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {}
};

struct ActionTerminateTask : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			if (Order* order = obj->orderConfig.getCurrentOrder())
				order->getCurrentTask()->terminate();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionTerminateOrder : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			if (Order* order = obj->orderConfig.getCurrentOrder())
				order->terminate();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionCancelOrder : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			if (Order* order = obj->orderConfig.getCurrentOrder())
				order->cancel();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionTransferControl : Action {
	std::unique_ptr<ObjectFinder> togiveFinder, recipientFinder;
	virtual void run(SrvScriptContext* ctx) override {
		auto objs = togiveFinder->eval(ctx);
		ServerGameObject *recipient = recipientFinder->getFirst(ctx);
		if (!recipient) {
			printf("WARNING: Attempt to transfer %zu objects to non-existent parent!\n", objs.size());
			return;
		}
		for (ServerGameObject* obj : objs) {
			ServerGameObject* oldParent = obj->getParent();
			if (oldParent == recipient) {
				continue;
			}
			if (getenv("WKB_TRACE_TRANSFER") && recipient->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER)
			{
				Order* o = obj->orderConfig.getCurrentOrder();
				Task* t = o ? o->getCurrentTask() : nullptr;
				ServerGameObject* tg = t ? t->target.get() : nullptr;
				printf("TRANSFER t=%.2f %u %s from %s to player, order %s, target %s %u at %.1f m, sight %.1f\n", Server::instance->timeManager.currentTime, obj->id, obj->blueprint->name.c_str(),
					oldParent ? oldParent->blueprint->name.c_str() : "-", o ? Server::instance->gameSet->orders.names.getString(o->blueprint->bpid).c_str() : "-",
					tg ? tg->blueprint->name.c_str() : "-", tg ? tg->id : 0, tg ? (tg->position - obj->position).len2xz() : 0.0f, obj->getItem(Tags::PDITEM_ACTUAL_SIGHT_RANGE) * 5.0f);
			}

			if (const char* only = getenv("WKB_TRACE_TRANSFER_ID"); only && (uint32_t)atoi(only) == obj->id) {
				ServerGameObject* self = ctx->getSelf();
				Order* so = self ? self->orderConfig.getCurrentOrder() : nullptr;
				printf("TRANSFERID t=%.2f %u from %s %u to %s %u, run by %s %u (order %s)\n", Server::instance->timeManager.currentTime, obj->id,
					oldParent ? oldParent->blueprint->name.c_str() : "-", oldParent ? oldParent->id : 0, recipient->blueprint->name.c_str(), recipient->id,
					self ? self->blueprint->name.c_str() : "-", self ? self->id : 0, so ? Server::instance->gameSet->orders.names.getString(so->blueprint->bpid).c_str() : "-");
			}
			if (!recipient->deleted) {
				obj->setParent(recipient);
			}
			else {
				printf("WARNING: Parent object deleted during TRANSFER_CONTROL\n");
			}

			// Events are sent even when the recipient is deleted
			// TODO: Event Order
			// Below commented as already done in obj->setParent (is this correct?)
			//if (oldParent->countChildren() == 0)
			//	oldParent->sendEvent(Tags::PDEVENT_ON_LAST_SUBORDINATE_RELEASED);
			obj->sendEvent(Tags::PDEVENT_ON_CONTROL_TRANSFERRED);
			recipient->sendEvent(Tags::PDEVENT_ON_SUBORDINATE_RECEIVED, obj);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		togiveFinder.reset(ReadFinder(gsf, gs));
		recipientFinder.reset(ReadFinder(gsf, gs));
	}
	ActionTransferControl() {}
	ActionTransferControl(ObjectFinder *togiveFinder, ObjectFinder *recipientFinder) : togiveFinder(togiveFinder), recipientFinder(recipientFinder) {}
};

struct ActionAssignOrderVia : Action {
	const OrderAssignmentBlueprint *oabp;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!oabp)
			return;
		for (ServerGameObject *obj : finder->eval(ctx)) {
			oabp->assignTo(obj, ctx, ctx->getSelf());
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		oabp = gs.orderAssignments.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
	ActionAssignOrderVia() {}
	ActionAssignOrderVia(const OrderAssignmentBlueprint *oabp, ObjectFinder *finder) : oabp(oabp), finder(finder) {}
};

struct ActionRemove : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		// REMOVE is like TERMINATE, but ensures that the object is completely removed (esp. for characters)
		for (ServerGameObject *obj : finder->eval(ctx)) {
			obj->terminate();
			obj->destroy();
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
	ActionRemove() {}
	ActionRemove(ObjectFinder *finder) : finder(finder) {}
};

struct ActionAssignAlias : Action {
	int aliasIndex;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject *obj : finder->eval(ctx)) {
			ctx->server->assignAlias(aliasIndex, obj);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		aliasIndex = gs.aliases.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
	ActionAssignAlias() {}
	ActionAssignAlias(int aliasIndex, ObjectFinder *finder) : aliasIndex(aliasIndex), finder(finder) {}
};

struct ActionUnassignAlias : Action {
	int aliasIndex;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject *obj : finder->eval(ctx)) {
			ctx->server->unassignAlias(aliasIndex, obj);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		aliasIndex = gs.aliases.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
	ActionUnassignAlias() {}
	ActionUnassignAlias(int aliasIndex, ObjectFinder *finder) : aliasIndex(aliasIndex), finder(finder) {}
};

struct ActionClearAlias : Action {
	int aliasIndex;
	virtual void run(SrvScriptContext* ctx) override {
		ctx->server->clearAlias(aliasIndex);
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		aliasIndex = gs.aliases.readIndex(gsf);
	}
	ActionClearAlias() {}
	ActionClearAlias(int aliasIndex) : aliasIndex(aliasIndex) {}
};

struct ActionAddReaction : Action {
	const Reaction *reaction;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!reaction)
			return;
		for(ServerGameObject *obj : finder->eval(ctx))
			obj->individualReactions.insert(reaction);
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		reaction = gs.reactions.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionRemoveReaction : Action {
	const Reaction *reaction;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!reaction)
			return;
		for (ServerGameObject *obj : finder->eval(ctx))
			obj->individualReactions.erase(reaction);
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		reaction = gs.reactions.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSendEvent : Action {
	int event = -1;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (event == -1) return;
		for (ServerGameObject *obj : finder->eval(ctx))
			obj->sendEvent(event, ctx->getSelf());
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		event = gs.events.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionCreateObjectVia : Action {
	const ObjectCreation *info;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!info)
			return;
		for (ServerGameObject *obj : finder->eval(ctx)) {
			if (getenv("WKB_TRACE_CREATION")) {
				ServerGameObject* self = ctx->getSelf();
				printf("CREATION t=%.2f \"%s\" for %s %u, run by %s %u (next id %u)\n", Server::instance->timeManager.currentTime,
					Server::instance->gameSet->objectCreations.getString(info).c_str(), obj->blueprint->name.c_str(), obj->id,
					self ? self->blueprint->name.c_str() : "-", self ? self->id : 0, Server::instance->nextUniqueId + 1);
			}
			info->run(obj, ctx);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		info = gs.objectCreations.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

bool ArmyCannotReach(ServerGameObject* army, ServerGameObject* target); // Order.cpp
bool RecentlyGaveUp(const ServerGameObject* holder, const ServerGameObject* target); // Order.cpp (kiting)

struct ActionRegisterAssociates : Action {
	std::unique_ptr<ObjectFinder> f_aors, f_ated;
	int category;
	// wkbai's: an AI army's "Units In Range I Should Attack" (the victims its formations go for,
	// the Siege/Kingmaker armies' "What Units In Range Should I Attack?" reactions, by distance
	// alone) leaves out enemies its soldiers can't get within reach of (ArmyCannotReach: a scout
	// on a hilltop no spearman can climb). Three Kingmaker armies stood on the slope below one
	// for good, "clearing" it every 4 s (the AI play test's PERFORMANCE3 save, 2026-11-18).
	bool reachableOnly = false;
	virtual void run(SrvScriptContext* ctx) override {
		auto aors = f_aors->eval(ctx);
		auto ated = f_ated->eval(ctx);
		for (ServerGameObject *aor : aors) {
			if (!reachableOnly) {
				for (ServerGameObject* obj : ated)
					aor->associateObject(category, obj);
				continue;
			}
			// (the army's members found once for all the targets: associating changes no member)
			const ArmyReach reach(aor);
			for (ServerGameObject *obj : ated)
				if (!reach.cannotReach(obj) && !RecentlyGaveUp(aor, obj))
					aor->associateObject(category, obj);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		f_aors.reset(ReadFinder(gsf, gs));
		category = gs.associations.readIndex(gsf);
		f_ated.reset(ReadFinder(gsf, gs));
		// (also a formation army's "Victims", "Enemy Units Within Formation Attack Range metres of
		// Me" every 2.5 s, and a formation's "Original Victim": with the scout among them the
		// Formation Army's attack never ended, its formation stood in "Wait" and the siege army's
		// march to its next target found no idle formation to send, PERFORMANCE3)
		if (category >= 0) {
			const std::string& name = gs.associations.names.getString(category);
			reachableOnly = name == "Units In Range I Should Attack" || name == "Victims" || name == "Original Victim";
		}
	}
};

struct ActionDeregisterAssociates : Action {
	std::unique_ptr<ObjectFinder> f_aors, f_ated;
	int category;
	virtual void run(SrvScriptContext* ctx) override {
		auto aors = f_aors->eval(ctx);
		auto ated = f_ated->eval(ctx);
		for (ServerGameObject *aor : aors) {
			for (ServerGameObject *obj : ated)
				aor->dissociateObject(category, obj);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		f_aors.reset(ReadFinder(gsf, gs));
		category = gs.associations.readIndex(gsf);
		f_ated.reset(ReadFinder(gsf, gs));
	}
};

struct ActionClearAssociates : Action {
	int category;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject *obj : finder->eval(ctx))
			obj->clearAssociates(category);
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		category = gs.associations.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionConvertTo : Action {
	const GameObjBlueprint *postbp;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!postbp)
			return;
		for (ServerGameObject* obj : finder->eval(ctx)) {
			obj->convertTo(postbp);
			obj->sendEvent(Tags::PDEVENT_ON_CONVERSION_END);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		postbp = gs.readObjBlueprintPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

// SWITCH_ON_INTENSITY_MAP "<map>" <finder>: the units' paths avoid their player's map from now on,
// for those whose type allows it (APPLY_INTERMITTANT_MY_PLAYERS_INTENSITY_MAP_TO_PATHFINDING)
struct ActionSwitchOnIntensityMap : Action {
	std::string map;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->intensityMaps.switchOn(obj, map);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		map = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionNop : Action {
	virtual void run(SrvScriptContext* ctx) override {}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {}
};

// The game ends, back to the main menu (the campaign map in a campaign). WKB.exe (0x483C50) sends
// it to the context player's own client only: a guest who clicks Exit leaves alone
// (NETCLIMSG_EXIT_TO_MENU) and the host's game goes on; an AI player (no client) leaves nobody.
struct ActionExitToMainMenu : Action {
	virtual void run(SrvScriptContext* ctx) override {
		ServerGameObject* self = ctx->getSelf();
		CommonGameObject* player = self ? self->getPlayer() : nullptr;
		const int client = player ? player->dyncast<ServerGameObject>()->clientIndex : 0;
		if (client > 0) {
			NetPacketWriter msg(NETCLIMSG_EXIT_TO_MENU);
			ctx->server->sendToClient(client, msg);
		}
		else if (client == 0)
			ctx->server->exitToMenu = true;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// A player's game is over (Game Endings.cpp: lost, or won): wkbai notes it for the view
// (Server::finishedPlayers: that client sees the whole map and every player's statistics). The
// player stays in the game otherwise, as the game set's text box offers "Return to Game".
struct ActionRemoveMultiplayerPlayer : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			if (obj && obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER)
				ctx->server->playerFinished(obj);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { finder.reset(ReadFinder(gsf, gs)); }
};

// The game ends and the level (from Save_Games) starts: the tutorials' next lesson or a repeat
struct ActionBootLevel : Action {
	std::string level;
	virtual void run(SrvScriptContext* ctx) override {
		ctx->server->bootLevel = level;
		ctx->server->levelBooted = true;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		level = gsf.nextString(true);
		// "Save_Games\x.lvl" or "x.lvl"
		if (const size_t slash = level.find_last_of("\\/"); slash != std::string::npos)
			level = level.substr(slash + 1);
	}
};

// The Kingmaker campaign: the province is won; the game goes back to the campaign map.
// CONQUER_LEVEL "<outcome>" (wkbai, step 17.11): won with that outcome, which chooses the next
// nodes of a branching campaign (campaign.json "outcomes"); the original's takes none
struct ActionConquerLevel : Action {
	std::string outcome;
	virtual void run(SrvScriptContext* ctx) override {
		// (the first ending counts: a second CONQUER_LEVEL in the same step changes nothing)
		if (!ctx->server->levelConquered)
			ctx->server->levelOutcome = outcome;
		ctx->server->levelConquered = true;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { outcome = gsf.nextString(true); }
};

// SET_CAMPAIGN_FLAG "<name>" <value> (wkbai, step 17.11): a named flag of the campaign, kept in
// the campaign profile when the mission is won and given to the next missions (CAMPAIGN_FLAG
// "<name>"); in a game outside a campaign it lasts for the game (saved with it)
struct ActionSetCampaignFlag : Action {
	std::string name;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		if (!name.empty())
			ctx->server->campaignFlags[name] = value->eval(ctx);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		name = gsf.nextString(true);
		value.reset(ReadValueDeterminer(gsf, gs));
	}
};

// The Kingmaker campaign: the USER object's items go into the player's campaign profile
struct ActionUpdateUserProfile : Action {
	virtual void run(SrvScriptContext* ctx) override {
		Server* server = ctx->server;
		ServerGameObject* user = server->findUser();
		if (!user)
			return;
		server->userProfileItems.clear();
		for (const auto& [item, value] : user->items)
			server->userProfileItems[server->gameSet->items.names.getString(item)] = value;
		server->userProfileUpdated = true;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

struct ActionSwitchAppearance : Action {
	int appear;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject *obj : finder->eval(ctx))
			obj->setSubtypeAndAppearance(obj->subtype, appear);
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		appear = gs.appearances.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionConvertAccordingToTag : Action {
	int typeTag;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject *obj : finder->eval(ctx)) {
			auto it = obj->blueprint->mappedTypeTags.find(typeTag);
			if (it != obj->blueprint->mappedTypeTags.end() && it->second) {
				obj->convertTo(it->second);
				obj->sendEvent(Tags::PDEVENT_ON_CONVERSION_END);
			}
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		typeTag = gs.typeTags.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionRepeatSequence : Action {
	const ActionSequence *sequence;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> vdcount;
	virtual void run(SrvScriptContext* ctx) override {
		if (!sequence)
			return;
		int count = dm::toInt(vdcount->eval(ctx));
		for (ServerGameObject* obj : finder->eval(ctx)) {
			auto _1 = ctx->change(ctx->sequenceExecutor, ctx->getSelf());
			auto _2 = ctx->changeSelf(obj);
			for (int i = 0; i < count; i++)
				sequence->run(ctx);
		}
	}
	virtual void parse(GSFileParser & gsf, const GameSet & gs) override {
		sequence = gs.actionSequences.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
		vdcount.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionIdentifyAndMarkClusters : Action {
	const GameObjBlueprint* objtype;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> vcr;
	std::unique_ptr<ValueDeterminer> vir;
	std::unique_ptr<ValueDeterminer> vmr;
	virtual void run(SrvScriptContext* ctx) override {
		if (!objtype)
			return;
		ServerGameObject* player = ctx->getSelf()->getPlayer();
		auto gl = finder->eval(ctx);
		float rad = vcr->eval(ctx);
		float fmr = vmr->eval(ctx);
		float sqrad = rad * rad;
		DynArray<bool> taken(gl.size());
		for (bool& b : taken) b = false;
		for (size_t i = 0; i < gl.size(); i++) {
			if (taken[i]) continue;
			ServerGameObject* o = gl[i];

			float clrat = 0;
			for (size_t j = 0; j < gl.size(); j++) {
				if (taken[j]) continue;
				ServerGameObject* p = gl[j];
				if ((p->position - o->position).sqlen2xz() < sqrad) {
					auto _ = ctx->changeSelf(p);
					clrat += vir->eval(ctx);
				}
			}

			if (clrat >= fmr) {
				ServerGameObject* mark = Server::instance->createObject(objtype);
				mark->setParent(player);
				mark->setPosition(o->position);
				for (size_t j = 0; j < gl.size(); j++) {
					if (taken[j]) continue;
					ServerGameObject* p = gl[j];
					if ((p->position - o->position).sqlen2xz() < sqrad) {
						taken[j] = true;
					}
				}
			}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		objtype = gs.objBlueprints[Tags::GAMEOBJCLASS_MARKER].readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
		vcr.reset(ReadValueDeterminer(gsf, gs));
		vir.reset(ReadValueDeterminer(gsf, gs));
		vmr.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionExecuteSequenceOverPeriod : Action {
	const ActionSequence* sequence;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> vdperiod;
	virtual void run(SrvScriptContext* ctx) override {
		if (!sequence)
			return;
		auto vec = finder->eval(ctx);
		Server::OverPeriodSequence ops;
		ops.actionSequence = sequence;
		ops.executor = ctx->getSelf();
		ops.startTime = Server::instance->timeManager.currentTime;
		ops.period = vdperiod->eval(ctx);
		ops.remainingObjects = std::vector<SrvGORef>(vec.begin(), vec.end());
		ops.numExecutionsDone = 0;
		ops.numTotalExecutions = ops.remainingObjects.size();
		Server::instance->overPeriodSequences.push_back(std::move(ops));
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sequence = gs.actionSequences.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
		vdperiod.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionRepeatSequenceOverPeriod : Action {
	const ActionSequence* sequence;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> vdcount;
	std::unique_ptr<ValueDeterminer> vdperiod;
	virtual void run(SrvScriptContext* ctx) override {
		if (!sequence)
			return;
		auto vec = finder->eval(ctx);
		Server::OverPeriodSequence ops;
		ops.actionSequence = sequence;
		ops.executor = ctx->getSelf();
		ops.startTime = Server::instance->timeManager.currentTime;
		ops.period = vdperiod->eval(ctx);
		ops.remainingObjects = std::vector<SrvGORef>(vec.begin(), vec.end());
		ops.numExecutionsDone = 0;
		ops.numTotalExecutions = dm::toInt(vdcount->eval(ctx));
		Server::instance->repeatOverPeriodSequences.push_back(std::move(ops));
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sequence = gs.actionSequences.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
		vdcount.reset(ReadValueDeterminer(gsf, gs));
		vdperiod.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionDisplayGameTextWindow : Action {
	int gtwIndex;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* player : finder->eval(ctx))
			Server::instance->showGameTextWindow(player, gtwIndex);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		gtwIndex = gs.gameTextWindows.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

// The mission objectives (WKB.exe's Set_Active_Mission_Objectives_Blueprint and the
// Show/Hide_Mission_Objectives_Entry ones): the finder's players (or the players of the objects
// found) get the set or the entry's new state on their objectives window
static void ForEachObjectivesPlayer(SrvScriptContext* ctx, ObjectFinder* finder, const std::function<void(ServerGameObject*)>& f)
{
	std::set<ServerGameObject*> players;
	for (ServerGameObject* obj : finder->eval(ctx)) {
		ServerGameObject* player = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? obj : obj->getPlayer();
		if (player && player->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER && players.insert(player).second)
			f(player);
	}
}

struct ActionSetActiveMissionObjectives : Action {
	int index = -1;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		ForEachObjectivesPlayer(ctx, finder.get(), [&](ServerGameObject* player) { ctx->server->setMissionObjectives(player, index); });
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		index = gs.missionObjectives.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionMissionObjectivesEntry : Action {
	int state;
	std::string key;
	std::unique_ptr<ObjectFinder> finder;
	explicit ActionMissionObjectivesEntry(int state) : state(state) {}
	virtual void run(SrvScriptContext* ctx) override {
		ForEachObjectivesPlayer(ctx, finder.get(), [&](ServerGameObject* player) { ctx->server->setMissionObjectivesEntry(player, key, state); });
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		key = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

// ENABLE_GAME_INTERFACE / DISABLE_GAME_INTERFACE <players>: their HUD and orders on or off
// (Level Intros and Outros.cpp: off for a campaign level's intro and its end)
struct ActionGameInterface : Action {
	bool enable;
	std::unique_ptr<ObjectFinder> finder;
	explicit ActionGameInterface(bool enable) : enable(enable) {}
	virtual void run(SrvScriptContext* ctx) override {
		ForEachObjectivesPlayer(ctx, finder.get(), [&](ServerGameObject* player) { ctx->server->setGameInterface(player, enable); });
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

// INDICATE_POSITION_OF_MISSION_OBJECTIVES_ENTRY <entry> <position> <players>,
// TRACK_OBJECT_POSITION_FROM_MISSION_OBJECTIVES_ENTRY <entry> <objects> <players>,
// STOP_INDICATING_POSITION_OF_MISSION_OBJECTIVES_ENTRY <entry> <players>: the entry's marker
// on those players' minimaps (a place, the first object found, or none)
struct ActionObjectiveMarker : Action {
	int kind; // 0 stop, 1 a place, 2 an object
	std::string key;
	std::unique_ptr<PositionDeterminer> position;
	std::unique_ptr<ObjectFinder> objects, players;
	explicit ActionObjectiveMarker(int kind) : kind(kind) {}
	virtual void run(SrvScriptContext* ctx) override {
		Server::ObjectiveMarker m;
		m.kind = (uint8_t)kind;
		if (kind == 1) {
			const Vector3 p = position->eval(ctx).position;
			m.x = p.x;
			m.z = p.z;
		}
		else if (kind == 2) {
			ServerGameObject* obj = objects->getFirst(ctx);
			if (!obj)
				return;
			m.object = obj->id;
			m.x = obj->position.x;
			m.z = obj->position.z;
		}
		ForEachObjectivesPlayer(ctx, players.get(), [&](ServerGameObject* player) { ctx->server->setObjectiveMarker(player, key, m); });
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		key = gsf.nextString(true);
		if (kind == 1)
			position.reset(PositionDeterminer::createFrom(gsf, gs));
		else if (kind == 2)
			objects.reset(ReadFinder(gsf, gs));
		players.reset(ReadFinder(gsf, gs));
	}
};

// UNLOCK_LEVEL "<level>": the level noted as unlocked on the players' machines
struct ActionUnlockLevel : Action {
	std::string level;
	virtual void run(SrvScriptContext* ctx) override { ctx->server->unlockLevel(level); }
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { level = gsf.nextString(true); }
};

struct ActionSetScale : Action {
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> vdx;
	std::unique_ptr<ValueDeterminer> vdy;
	std::unique_ptr<ValueDeterminer> vdz;
	virtual void run(SrvScriptContext* ctx) override {
		Vector3 scale = Vector3(vdx->eval(ctx), vdy->eval(ctx), vdz->eval(ctx));
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->setScale(scale);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
		vdx.reset(ReadValueDeterminer(gsf, gs));
		vdy.reset(ReadValueDeterminer(gsf, gs));
		vdz.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionTerminate : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->terminate();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionHideGameTextWindow : Action {
	int gtwIndex;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* player : finder->eval(ctx))
			Server::instance->hideGameTextWindow(player, gtwIndex);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		gtwIndex = gs.gameTextWindows.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionHideCurrentGameTextWindow : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* player : finder->eval(ctx))
			Server::instance->hideCurrentGameTextWindow(player);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionDisable : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->disable();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionEnable : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->enable();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSetSelectable : Action {
	bool value;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->updateFlags((obj->flags & ~ServerGameObject::fSelectable) | (value ? ServerGameObject::fSelectable : 0));
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		value = gsf.nextInt();
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSetTargetable : Action {
	bool value;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->updateFlags((obj->flags & ~ServerGameObject::fTargetable) | (value ? ServerGameObject::fTargetable : 0));
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		value = gsf.nextInt();
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSetRenderable : Action {
	bool value;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->updateFlags((obj->flags & ~ServerGameObject::fRenderable) | (value ? ServerGameObject::fRenderable : 0));
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		value = gsf.nextInt();
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSendPackage : Action {
	const GSPackage* package;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!package)
			return;
		for (ServerGameObject* obj : finder->eval(ctx))
			package->send(obj, ctx);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		package = gs.packages.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionChangeReactionProfile : Action {
	int mode;
	const Reaction* reaction;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!reaction)
			return;
		if (mode == 0)
			for (ServerGameObject* obj : finder->eval(ctx))
				obj->individualReactions.insert(reaction);
		else if (mode == 1)
			for (ServerGameObject* obj : finder->eval(ctx))
				obj->individualReactions.erase(reaction);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		auto smode = gsf.nextString();
		mode = 0;
		if (smode == "ADD") mode = 0;
		else if (smode == "REMOVE") mode = 1;
		reaction = gs.reactions.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSwitchCommon : Action {
	struct SwitchCase {
		std::unique_ptr<ValueDeterminer> value;
		ActionSequence actions;
	};
	std::vector<SwitchCase> cases;
	void parseCases(GSFileParser& gsf, const GameSet& gs, const std::string& endtag) {
		gsf.advanceLine();
		while (!gsf.eol) {
			auto tag = gsf.nextTag();
			if (tag == endtag)
				break;
			else if (tag == "CASE") {
				cases.emplace_back();
				auto& newcase = cases.back();
				newcase.value.reset(ReadValueDeterminer(gsf, gs));
				newcase.actions.init(gsf, gs, "END_CASE");
			}
			gsf.advanceLine();
		}
	}
};

struct ActionSwitchCondition : ActionSwitchCommon {
	std::unique_ptr<ValueDeterminer> valuedet;
	virtual void run(SrvScriptContext* ctx) override {
		float value = valuedet->eval(ctx);
		for (auto& scase : cases)
			if (scase.value->eval(ctx) == value)
				scase.actions.run(ctx);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		valuedet.reset(ReadValueDeterminer(gsf, gs));
		parseCases(gsf, gs, "END_SWITCH_CONDITION");
	}
};

struct ActionSwitchHighest : ActionSwitchCommon {
	virtual void run(SrvScriptContext* ctx) override {
		float maxvalue = -INFINITY;
		SwitchCase* maxcase = nullptr;
		for (auto& scase : cases) {
			float value = scase.value->eval(ctx);
			if (value > maxvalue) {
				maxvalue = value;
				maxcase = &scase;
			}
		}
		maxcase->actions.run(ctx);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		parseCases(gsf, gs, "END_SWITCH_HIGHEST");
	}
};

// SWITCH_LOWEST: the case of the lowest value, as SWITCH_HIGHEST the highest (mods; no shipped
// script uses it)
// PAUSE_GAME / RESUME_GAME (for mods; no shipped script uses them): the game clock stops or
// goes on, as the pause key does, and the clients are told
struct ActionPauseGame : Action {
	bool pause;
	explicit ActionPauseGame(bool pause) : pause(pause) {}
	virtual void run(SrvScriptContext* ctx) override {
		if (pause)
			ctx->server->timeManager.pause();
		else
			ctx->server->timeManager.unpause();
		ctx->server->syncTime();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// RECALCULATE_SIGHT_RANGE <finder> (for mods): the objects' sight range from their equation again
struct ActionRecalculateSightRange : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->updateSightRange();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSwitchLowest : ActionSwitchCommon {
	virtual void run(SrvScriptContext* ctx) override {
		float minvalue = INFINITY;
		SwitchCase* mincase = nullptr;
		for (auto& scase : cases) {
			float value = scase.value->eval(ctx);
			if (value < minvalue) {
				minvalue = value;
				mincase = &scase;
			}
		}
		if (mincase)
			mincase->actions.run(ctx);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		parseCases(gsf, gs, "END_SWITCH_LOWEST");
	}
};

struct ActionPlayClip : Action {
	int clip;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		auto _ = ctx->changeSelf(ctx->getSelf()->getPlayer());
		Server::instance->gameSet->clips[clip].postClipSequence.run(ctx);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		clip = gs.clips.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionStoreCameraPosition : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->storeCameraPosition(obj);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSnapCameraToStoredPosition : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->restoreCameraPosition(obj);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionPlayCameraPath : Action {
	int camPathIndex;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->playCameraPath(obj, camPathIndex);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		camPathIndex = gs.cameraPaths.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionStopCameraPathPlayback : Action {
	std::unique_ptr<ObjectFinder> finder;
	bool skipActions = false;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->stopCameraPath(obj, skipActions);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
		skipActions = gsf.nextString() == "SKIP_ACTIONS";
	}
};

struct ActionCreateFormation : Action {
	const GameObjBlueprint* formationType;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!formationType)
			return;
		auto objList = finder->eval(ctx);
		if (objList.empty())
			return;
		if (objList.size() == 1 && objList[0]->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
			objList[0]->convertTo(formationType);
			// (the same type too: "Reform Yourself", as the Halt command sends it, forms up again)
			objList[0]->formationController.requestFormUp();
			return;
		}

		// Reuse a formation object if available in the list or used by an unit, otherwise create a new one.
		// Reusing is important if we want to change the type of formation without losing the orders!
		ServerGameObject* formation = nullptr;
		for (ServerGameObject* obj : objList) {
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
				formation = obj;
				formation->convertTo(formationType);
				break;
			}
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER && obj->getParent()->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
				formation = obj->getParent();
				formation->convertTo(formationType);
				break;
			}
		}
		if (!formation) {
			ServerGameObject* parent = ctx->getSelf()->blueprint->bpClass == Tags::GAMEOBJCLASS_ARMY ? ctx->getSelf() : ctx->getSelf()->getPlayer();
			formation = ctx->server->spawnObject(formationType, parent, {}, {});
		}

		printf("== CREATE_FORMATION %s %i\n", formation->blueprint->getFullName().c_str(), formation->id);
		for (ServerGameObject* obj : objList) {
			if (obj == formation) {
				continue;
			}
			if (obj->blueprint->bpClass == Tags::GAMEOBJCLASS_FORMATION) {
				printf("from formation %s %i\n", obj->blueprint->getFullName().c_str(), obj->id);
				for (auto& [unitType, units] : obj->children) {
					if (unitType.bpClass() == Tags::GAMEOBJCLASS_CHARACTER) {
						auto unitsCopy = units;
						for (CommonGameObject* unit : unitsCopy) {
							assert(unit->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER);
							printf("  unit %s %i\n", unit->blueprint->getFullName().c_str(), unit->id);
							unit->dyncast<ServerGameObject>()->setParent(formation);
						}
					}
				}
			}
			else {
				assert(obj->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER);
				printf("unit %s %i\n", obj->blueprint->getFullName().c_str(), obj->id);
				obj->setParent(formation);
			}
		}

		Vector3 center{ 0.0f, 0.0f, 0.0f };
		int numUnits = 0;
		for (auto& [unitType, units] : formation->children) {
			for (CommonGameObject* unit : units) {
				center += unit->position;
				numUnits += 1;
			}
		}
		center /= numUnits;
		formation->setPosition(center);
		FormationController::faceMembersWay(formation);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		formationType = gs.objBlueprints[Tags::GAMEOBJCLASS_FORMATION].readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSetIndexedItem : Action {
	int item;
	std::unique_ptr<ValueDeterminer> index;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		int x = dm::toInt(index->eval(ctx));
		float val = value->eval(ctx);
		for (ServerGameObject* obj : finder->eval(ctx)) {
			obj->setIndexedItem(item, x, val);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		item = gs.items.readIndex(gsf);
		index.reset(ReadValueDeterminer(gsf, gs));
		finder.reset(ReadFinder(gsf, gs));
		value.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionIncreaseIndexedItem : Action {
	int item;
	std::unique_ptr<ValueDeterminer> index;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		int x = dm::toInt(index->eval(ctx));
		float val = value->eval(ctx);
		for (ServerGameObject* obj : finder->eval(ctx)) {
			obj->setIndexedItem(item, x, obj->getIndexedItem(item, x) + val);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		item = gs.items.readIndex(gsf);
		index.reset(ReadValueDeterminer(gsf, gs));
		finder.reset(ReadFinder(gsf, gs));
		value.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionDecreaseIndexedItem : Action {
	int item;
	std::unique_ptr<ValueDeterminer> index;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> value;
	virtual void run(SrvScriptContext* ctx) override {
		int x = dm::toInt(index->eval(ctx));
		float val = value->eval(ctx);
		for (ServerGameObject* obj : finder->eval(ctx)) {
			obj->setIndexedItem(item, x, obj->getIndexedItem(item, x) - val);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		item = gs.items.readIndex(gsf);
		index.reset(ReadValueDeterminer(gsf, gs));
		finder.reset(ReadFinder(gsf, gs));
		value.reset(ReadValueDeterminer(gsf, gs));
	}
};

struct ActionCopyFacingOf : Action {
	std::unique_ptr<ObjectFinder> objTo, objFrom;
	virtual void run(SrvScriptContext* ctx) override {
		if (auto* from = objFrom->getFirst(ctx)) {
			for (auto* to : objTo->eval(ctx))
				to->setOrientation(from->orientation);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		objTo.reset(ReadFinder(gsf, gs));
		objFrom.reset(ReadFinder(gsf, gs));
	}
};

struct ActionPlaySound : Action {
	int soundTag;
	std::unique_ptr<ObjectFinder> objFrom, objTo;
	virtual void run(SrvScriptContext* ctx) override {
		// TODO: Check for multiple objects
		if (auto* from = objFrom->getFirst(ctx)) {
			if (auto* to = objTo->getFirst(ctx)) {
				from->playSoundAtObject(soundTag, to);
			}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		soundTag = gs.soundTags.readIndex(gsf);
		objFrom.reset(ReadFinder(gsf, gs));
		objTo.reset(ReadFinder(gsf, gs));
	}
};

struct ActionPlayMusic : Action {
	int musicTag;
	std::unique_ptr<ObjectFinder> fPlayer;
	virtual void run(SrvScriptContext* ctx) override {
		for (auto* player : fPlayer->eval(ctx)) {
			ctx->server->playMusic(player, musicTag);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		musicTag = gs.musicTags.readIndex(gsf);
		fPlayer.reset(ReadFinder(gsf, gs));
	}
};

// STOP_MUSIC <players> and FADE_STOP_MUSIC <players> (the tutorials' last page, before
// BOOT_LEVEL or EXIT_TO_MAIN_MENU): their music stops, at once or fading out
struct ActionStopMusic : Action {
	bool fade;
	ActionStopMusic(bool fade) : fade(fade) {}
	std::unique_ptr<ObjectFinder> fPlayer;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : fPlayer->eval(ctx))
			if (ServerGameObject* player = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? obj : obj->getPlayer())
				ctx->server->stopMusic(player, fade);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fPlayer.reset(ReadFinder(gsf, gs));
	}
};

struct ActionTeleport : Action {
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<PositionDeterminer> pos;
	virtual void run(SrvScriptContext* ctx) override {
		auto op = pos->eval(ctx);
		for (ServerGameObject* obj : finder->eval(ctx)) {
			// WKB.exe's TELEPORT (0x49e430 -> 0x547e90) stops the walk and moves the unit; its orders
			// and the running task go on (a siege tower's Scale ends with its own
			// TERMINATE_THIS_TASK; a Banished unit walks back and carries on)
			if (obj->movementController.isMoving())
				obj->movementController.stopMovement();
			obj->setPosition(op.position);
			obj->setOrientation(op.rotation);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
		pos.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

// MAKE_DIPLOMATIC_OFFER "<status>" <from> <to>: each player found by <to> gets the event
// "Diplomatic Offer - <status>" with the offering player as its package sender. The AI players'
// reactions to it (AI\Diplomacy\Diplomacy.cpp) weigh the offer and change the status themselves.
// Human players get no offer window yet.
// MAKE_DIPLOMATIC_OFFER "<status>" <from> <to> (WKB.exe 0x489320): from's offer to each of to
// (Server::makeDiplomaticOffer; a status no better than the present one withdraws the offer)
struct ActionMakeDiplomaticOffer : Action {
	int status = -1;
	std::unique_ptr<ObjectFinder> fFrom, fTo;
	virtual void run(SrvScriptContext* ctx) override {
		ServerGameObject* from = fFrom->getFirst(ctx);
		if (!from)
			return;
		for (ServerGameObject* to : fTo->eval(ctx))
			if (to != from && ctx->server->getDiplomaticOffer(from, to) != status)
				ctx->server->makeDiplomaticOffer(from, to, status);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		status = gs.diplomaticStatuses.names.getIndex(gsf.nextString(true));
		fFrom.reset(ReadFinder(gsf, gs));
		fTo.reset(ReadFinder(gsf, gs));
	}
};

// ACCEPT_DIPLOMATIC_OFFER <acceptor> <offerer> (0x46f580): the offerer's offer to the acceptor
// becomes their status (the original wrote an invalid status without an offer: skipped here)
// DECLINE_DIPLOMATIC_OFFER <decliner> <offerer> (0x47a800): the offerer's offer withdrawn
struct ActionAnswerDiplomaticOffer : Action {
	bool accept;
	std::unique_ptr<ObjectFinder> fMe, fOfferer;
	explicit ActionAnswerDiplomaticOffer(bool accept) : accept(accept) {}
	virtual void run(SrvScriptContext* ctx) override {
		auto offerers = fOfferer->eval(ctx);
		for (ServerGameObject* me : fMe->eval(ctx))
			for (ServerGameObject* offerer : offerers) {
				if (me == offerer)
					continue;
				const int offer = ctx->server->getDiplomaticOffer(offerer, me);
				if (offer < 0)
					continue;
				if (accept)
					ctx->server->setDiplomaticStatus(me, offerer, offer, me);
				else
					ctx->server->makeDiplomaticOffer(offerer, me, -1);
			}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fMe.reset(ReadFinder(gsf, gs));
		fOfferer.reset(ReadFinder(gsf, gs));
	}
};

// SEND_CHAT_MESSAGE "<chat display>" <from> <to> (0x493220): an AI General's message
struct ActionSendChatMessage : Action {
	std::string display;
	std::unique_ptr<ObjectFinder> fFrom, fTo;
	virtual void run(SrvScriptContext* ctx) override {
		auto receivers = fTo->eval(ctx);
		for (ServerGameObject* from : fFrom->eval(ctx)) {
			ServerGameObject* fromPlayer = from->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? from : from->getPlayer();
			for (ServerGameObject* to : receivers) {
				ServerGameObject* toPlayer = to->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? to : to->getPlayer();
				if (fromPlayer && toPlayer && fromPlayer != toPlayer)
					ctx->server->sendChatDisplay(fromPlayer, toPlayer, display);
			}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		display = gsf.nextString(true);
		fFrom.reset(ReadFinder(gsf, gs));
		fTo.reset(ReadFinder(gsf, gs));
	}
};

// STOP_SOUND <objects>: the sounds those objects play stopped (a warning's marker before the next,
// the battle sound markers, the player's own announcements)
struct ActionStopSound : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->stopSound(obj);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

// SHOW_BLINKING_DOT_ON_MINIMAP <position> <colour> <seconds> <players> (WKB.exe 0x497740, message
// 0x7b) and COLLAPSING_CIRCLE_ON_MINIMAP <position> <colour> <seconds> <circles> <players>
// (0x4773f0, 0xc9: the circles' count rounded to a whole number): a fight, a fire, Charm of
// Madness's false alarms, Valhalla's flags on those players' minimaps.
// The colour: COLOUR_<name> or PLAYER_COLOUR <finder> (the first object's player's colour).
struct ActionMinimapAlert : Action {
	bool circle;
	ActionMinimapAlert(bool circle) : circle(circle) {}
	std::unique_ptr<PositionDeterminer> position;
	uint32_t colour = 0xFFFFFF;
	std::unique_ptr<ObjectFinder> colourOf, players;
	std::unique_ptr<ValueDeterminer> seconds, count;
	virtual void run(SrvScriptContext* ctx) override {
		const Vector3 pos = position->eval(ctx).position;
		uint32_t c = colour;
		if (colourOf) {
			c = Server::ALERT_PLAYER_COLOUR; // the player colour index in the low byte
			for (ServerGameObject* obj : colourOf->eval(ctx))
				if (ServerGameObject* player = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? obj : obj->getPlayer()) {
					c |= (uint32_t)player->color & 0xFF;
					break;
				}
		}
		const float s = seconds->eval(ctx);
		const int n = circle && count ? dm::toInt(count->eval(ctx)) : 1;
		for (ServerGameObject* p : players->eval(ctx))
			if (ServerGameObject* player = p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? p : p->getPlayer())
				ctx->server->sendMinimapAlert(player, circle, pos, c, s, n);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		position.reset(PositionDeterminer::createFrom(gsf, gs));
		const std::string word = gsf.nextString();
		static const std::pair<const char*, uint32_t> named[] = {
			{ "COLOUR_BLACK", 0x000000 }, { "COLOUR_BLUE", 0x2060FF }, { "COLOUR_BROWN", 0x8B5A2B },
			{ "COLOUR_CYAN", 0x00FFFF }, { "COLOUR_GREEN", 0x20E020 }, { "COLOUR_GREY", 0x909090 },
			{ "COLOUR_MAGENTA", 0xFF00FF }, { "COLOUR_ORANGE", 0xFF9010 }, { "COLOUR_PURPLE", 0x9030D0 },
			{ "COLOUR_RED", 0xFF2020 }, { "COLOUR_WHITE", 0xFFFFFF }, { "COLOUR_YELLOW", 0xFFFF20 } };
		if (word == "PLAYER_COLOUR")
			colourOf.reset(ReadFinder(gsf, gs));
		else
			for (const auto& [name, rgb] : named)
				if (word == name)
					colour = rgb;
		seconds.reset(ReadValueDeterminer(gsf, gs));
		if (circle)
			count.reset(ReadValueDeterminer(gsf, gs));
		players.reset(ReadFinder(gsf, gs));
	}
};

// ADOPT_APPEARANCE_FOR <class> "<blueprint>" "<subtype>" "<appearance>" <finder>: the objects look
// like that to their players' enemies (Espionage.cpp: a spy as a peasant), until unmasked
struct ActionAdoptAppearanceFor : Action {
	const GameObjBlueprint* bp = nullptr;
	int subtype = 0, appearance = 0;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		if (!bp)
			return;
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->setDisguise(obj, bp, subtype, appearance);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		bp = gs.readObjBlueprintPtr(gsf);
		const std::string sub = gsf.nextString(true), app = gsf.nextString(true);
		if (bp)
			subtype = std::max(0, bp->subtypeNames.getIndex(sub));
		appearance = std::max(0, gs.appearances.names.getIndex(app));
		finder.reset(ReadFinder(gsf, gs));
	}
};

// ADOPT_DEFAULT_APPEARANCE_FOR <objects> <players>: the disguise seen through by those players
// (Counter Espionage.cpp); the object's own player among them drops it for everyone
struct ActionAdoptDefaultAppearanceFor : Action {
	std::unique_ptr<ObjectFinder> fObjects, fPlayers;
	virtual void run(SrvScriptContext* ctx) override {
		std::vector<ServerGameObject*> players;
		for (ServerGameObject* p : fPlayers->eval(ctx))
			players.push_back(p);
		for (ServerGameObject* obj : fObjects->eval(ctx))
			ctx->server->unmaskDisguise(obj, players);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fObjects.reset(ReadFinder(gsf, gs));
		fPlayers.reset(ReadFinder(gsf, gs));
	}
};

// REVEAL_FOG_OF_WAR <objects> <seconds, 0: for good> <radius in 5 m tiles> <players>: the objects
// seen by those players (an Act of God's bishop by its victim, an artillery piece by its target's
// player, Espionage Military's units)
struct ActionRevealFogOfWar : Action {
	std::unique_ptr<ObjectFinder> fObjects, fPlayers;
	std::unique_ptr<ValueDeterminer> vDuration, vRadius;
	virtual void run(SrvScriptContext* ctx) override {
		const float duration = vDuration->eval(ctx), radius = vRadius->eval(ctx);
		auto players = fPlayers->eval(ctx);
		for (ServerGameObject* obj : fObjects->eval(ctx))
			for (ServerGameObject* p : players) {
				ServerGameObject* player = p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? p : p->getPlayer();
				if (player && player != obj->getPlayer())
					ctx->server->revealFogOfWar(obj, player, duration, radius);
			}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fObjects.reset(ReadFinder(gsf, gs));
		vDuration.reset(ReadValueDeterminer(gsf, gs));
		vRadius.reset(ReadValueDeterminer(gsf, gs));
		fPlayers.reset(ReadFinder(gsf, gs));
	}
};

// SET_CHAT_PERSONALITY "<personality>" <finder> (0x494f70)
struct ActionSetChatPersonality : Action {
	std::string personality;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			if (ServerGameObject* player = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? obj : obj->getPlayer())
				ctx->server->chatPersonalities[player->id] = personality;
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		personality = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

// ENABLE_/DISABLE_DIPLOMACY_WINDOW, _DIPLOMATIC_REPORT_WINDOW, _TRIBUTES_WINDOW <tooltip key>
// <players> (0x480450): the top bar's button on those players' screens
struct ActionDiplomacyWindow : Action {
	int window;
	bool enable;
	std::string tooltip;
	std::unique_ptr<ObjectFinder> finder;
	ActionDiplomacyWindow(int window, bool enable) : window(window), enable(enable) {}
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			if (ServerGameObject* player = obj->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? obj : obj->getPlayer())
				ctx->server->setDiplomacyWindow(player, window, enable, tooltip);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		tooltip = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionChangeDiplomaticStatus : Action {
	std::unique_ptr<ObjectFinder> fPlayer1;
	std::unique_ptr<ObjectFinder> fPlayer2;
	int nextStatus;
	virtual void run(SrvScriptContext* ctx) override {
		// (WKB.exe 0x476560: every pair; the first finder's player is the one changing it)
		auto others = fPlayer2->eval(ctx);
		for (ServerGameObject* player1 : fPlayer1->eval(ctx))
			for (ServerGameObject* player2 : others)
				if (player1 != player2)
					Server::instance->setDiplomaticStatus(player2, player1, nextStatus, player1);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fPlayer1.reset(ReadFinder(gsf, gs));
		fPlayer2.reset(ReadFinder(gsf, gs));
		nextStatus = gs.diplomaticStatuses.readIndex(gsf);
	}
};

struct ActionSinkAndRemove : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx)) {
			Server::instance->deleteObject(obj);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionPlaySoundAtPosition_WKO : Action {
	int soundTag;
	std::unique_ptr<ObjectFinder> objPlayers;
	virtual void run(SrvScriptContext* ctx) override {
		auto* from = ctx->getSelf();
		from->playSoundAtPosition(soundTag, from->position);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		soundTag = gs.soundTags.readIndex(gsf);
		objPlayers.reset(ReadFinder(gsf, gs));
	}
};

struct ActionPlaySoundAtPosition_Battles : Action {
	int soundTag;
	std::unique_ptr<PositionDeterminer> pPosition;
	virtual void run(SrvScriptContext* ctx) override {
		auto* from = ctx->getSelf();
		from->playSoundAtPosition(soundTag, pPosition->eval(ctx).position);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		soundTag = gs.soundTags.readIndex(gsf);
		pPosition.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

struct ActionFaceTowards : Action {
	std::unique_ptr<ObjectFinder> fObjects, fTarget;
	virtual void run(SrvScriptContext* ctx) override {
		if (auto* target = fTarget->getFirst(ctx)) {
			const Vector3& b = target->position;
			for (auto* obj : fObjects->eval(ctx)) {
				const Vector3& a = obj->position;
				Vector3 dir = b - a;
				obj->setOrientation(Vector3(0.0f, dm::atan2(dir.x, -dir.z), 0.0f));
				//Vector3 d{ dm::sin(op.rotation.y), 0.0f, -dm::cos(op.rotation.y) };
			}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fObjects.reset(ReadFinder(gsf, gs));
		fTarget.reset(ReadFinder(gsf, gs));
	}
};

struct ActionSnapCameraToPosition : Action {
	std::unique_ptr<PositionDeterminer> posdet;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		auto posori = posdet->eval(ctx);
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->snapCameraPosition(obj, posori.position, posori.rotation);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		posdet.reset(PositionDeterminer::createFrom(gsf, gs));
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionReevaluateTaskTarget :Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (auto* obj : finder->eval(ctx)) {
			if (auto* order = obj->orderConfig.getCurrentOrder()) {
				if (auto* task = order->getCurrentTask()) {
					task->reevaluateTarget();
				}
			}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionPlaySpecialEffect :Action {
	int sfxTag;
	std::unique_ptr<ObjectFinder> fObject;
	std::unique_ptr<PositionDeterminer> pPosition;
	virtual void run(SrvScriptContext* ctx) override {
		if (auto* obj = fObject->getFirst(ctx)) {
			auto posori = pPosition->eval(ctx);
			obj->playSpecialEffectAt(sfxTag, posori.position);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sfxTag = gs.specialEffectTags.readIndex(gsf);
		fObject.reset(ReadFinder(gsf, gs));
		pPosition.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

struct ActionPlaySpecialEffectBetween :Action {
	int sfxTag;
	std::unique_ptr<ObjectFinder> fObject;
	std::unique_ptr<PositionDeterminer> pPosition1, pPosition2;
	virtual void run(SrvScriptContext* ctx) override {
		if (auto* obj = fObject->getFirst(ctx)) {
			Vector3 pos1 = pPosition1->eval(ctx).position;
			Vector3 pos2 = pPosition2->eval(ctx).position;
			obj->playSpecialEffectBetween(sfxTag, pos1, pos2);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sfxTag = gs.specialEffectTags.readIndex(gsf);
		fObject.reset(ReadFinder(gsf, gs));
		pPosition1.reset(PositionDeterminer::createFrom(gsf, gs));
		pPosition2.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

struct ActionAttachSpecialEffect :Action {
	int sfxTag;
	std::unique_ptr<ObjectFinder> fObject;
	std::unique_ptr<ObjectFinder> fTarget;
	virtual void run(SrvScriptContext* ctx) override {
		if (auto* obj = fObject->getFirst(ctx)) {
			for (auto* target : fTarget->eval(ctx)) {
				obj->playAttachedSpecialEffect(sfxTag, target);
			}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sfxTag = gs.specialEffectTags.readIndex(gsf);
		fObject.reset(ReadFinder(gsf, gs));
		fTarget.reset(ReadFinder(gsf, gs));
	}
};

struct ActionCreateObject : Action {
	const GameObjBlueprint* objbp;
	std::unique_ptr<PositionDeterminer> pPosition;
	virtual void run(SrvScriptContext* ctx) override {
		if (!objbp)
			return;
		auto posori = pPosition->eval(ctx);
		if (!posori.found)
			return;
		ServerGameObject* obj = ctx->server->spawnObject(objbp, ctx->getSelf()->getPlayer(), posori.position, posori.rotation);
		// levelled as a stamped-down building (see ObjectCreation::run: WKB.exe 0x513790)
		ctx->server->levelTerrainUnder(obj);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		objbp = gs.readObjBlueprintPtr(gsf);
		pPosition.reset(PositionDeterminer::createFrom(gsf, gs));
	}

};

struct ActionAttachLoopingSpecialEffect : Action {
	int sfxTag;
	std::unique_ptr<ObjectFinder> fObject;
	std::unique_ptr<PositionDeterminer> pPosition;
	virtual void run(SrvScriptContext* ctx) override {
		for (auto* obj : fObject->eval(ctx)) {
			auto tvSelf = ctx->changeSelf(obj);
			obj->attachLoopingSpecialEffect(sfxTag, pPosition->eval(ctx).position);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sfxTag = gs.specialEffectTags.readIndex(gsf);
		fObject.reset(ReadFinder(gsf, gs));
		pPosition.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

struct ActionDetachLoopingSpecialEffect : Action {
	int sfxTag;
	std::unique_ptr<ObjectFinder> fObject;
	virtual void run(SrvScriptContext* ctx) override {
		for (auto* obj : fObject->eval(ctx)) {
			obj->detachLoopingSpecialEffect(sfxTag);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sfxTag = gs.specialEffectTags.readIndex(gsf);
		fObject.reset(ReadFinder(gsf, gs));
	}
};

// SKIP_CAMERA_PATH_PLAYBACK <finder> [SKIP_ACTIONS] (WKB.exe 0x641a30): the path's end view at
// once, its POST_PLAY_SEQUENCE run unless SKIP_ACTIONS
struct ActionSkipCameraPathPlayback : Action {
	std::unique_ptr<ObjectFinder> finder;
	bool skipActions = false;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->skipCameraPath(obj, skipActions);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
		skipActions = gsf.nextString() == "SKIP_ACTIONS";
	}
};

// LOCK_TIME / UNLOCK_TIME (the campaign's intros, WKB.exe's time lock): the game time stands
// still until it is unlocked as often as it was locked
struct ActionLockTime : Action {
	bool lock;
	ActionLockTime(bool lock) : lock(lock) {}
	virtual void run(SrvScriptContext* ctx) override {
		auto& tm = ctx->server->timeManager;
		if (lock)
			tm.scriptLocks++;
		else if (tm.scriptLocks > 0)
			tm.scriptLocks--;
		ctx->server->syncTime();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

struct ActionActivatePlan : Action {
	int planBlueprint;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->aiController.activatePlan(planBlueprint);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		planBlueprint = gs.plans.readIndex(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionRegisterWorkOrder : Action {
	int gsUnitFinder;
	const WorkOrder* workOrder;
	std::unique_ptr<ObjectFinder> cityFinder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* city : cityFinder->eval(ctx)) {
			city->getPlayer()->aiController.registerWorkOrder(city, Server::instance->gameSet->objectFinderDefinitions.getPointer(gsUnitFinder) ? Server::instance->gameSet->objectFinderDefinitions[gsUnitFinder] : nullptr, workOrder);
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		auto str = gsf.nextString();
		if (str != "FINDER_RESULTS")
			ferr("REGISTER_WORK_ORDER must be followed by a FINDER_RESULTS!");
		gsUnitFinder = gs.objectFinderDefinitions.readIndex(gsf);
		workOrder = gs.workOrders.readPtr(gsf);
		cityFinder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionAbandonPlan : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->aiController.abandonPlan();
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionActivateCommission : Action {
	const GSCommission* commission;
	std::unique_ptr<ObjectFinder> finder;
	bool forceBalance = false;
	virtual void run(SrvScriptContext* ctx) override {
		if (!commission)
			return;
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->getPlayer()->aiController.activateCommission(commission, obj, forceBalance);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		commission = gs.commissions.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
		// FORCE_BALANCE, BEST_QUALITY (the AI's character requirements take their ladders'
		// best spawnable rung anyway)
		while (!gsf.eol) {
			const std::string flag = gsf.nextString();
			if (flag == "FORCE_BALANCE")
				forceBalance = true;
			else if (flag.empty())
				break;
		}
	}
};

struct ActionDeactivateCommission : Action {
	const GSCommission* commission;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			obj->getPlayer()->aiController.deactivateCommission(commission, obj);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		commission = gs.commissions.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionInterpolateCameraToPosition : Action {
	std::unique_ptr<PositionDeterminer> posdet;
	std::unique_ptr<ValueDeterminer> duration;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		auto posori = posdet->eval(ctx);
		float durationValue = duration->eval(ctx);
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->interpolateCameraToPosition(obj, posori.position, posori.rotation, durationValue);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		posdet.reset(PositionDeterminer::createFrom(gsf, gs));
		duration.reset(ReadValueDeterminer(gsf, gs));
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionInterpolateCameraToStoredPosition : Action {
	std::unique_ptr<ValueDeterminer> duration;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		float durationValue = duration->eval(ctx);
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->interpolateCameraToStoredPosition(obj, durationValue);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		duration.reset(ReadValueDeterminer(gsf, gs));
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionDisbandFormation : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* formation : finder->eval(ctx))
			FormationController::disband(formation);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

struct ActionLeaveFormation : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* object : finder->eval(ctx)) {
			if (object->blueprint->bpClass == Tags::GAMEOBJCLASS_CHARACTER) {
				object->setParent(object->getPlayer());
				// TODO: events?
			}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		finder.reset(ReadFinder(gsf, gs));
	}
};

// ---- The original's actions only mods use (RE repo docs/re/keyword-coverage.md, traced in
// WKB.exe; where the original has an evident bug, wkbai does what the keyword says)

// FLOODFILL_AREA_WITH <type> <position> <half size> and FLOODFILL_MAP_WITH <type> (WKB.exe 0x484640,
// 0x484b50): one object of the type for self's player on every tile of the square around the
// position's tile (or of the whole map), each with On Stampdown as a placed one. (The original
// steps 2 m one way and 5 m the other; wkbai one per tile.)
struct ActionFloodfill : Action {
	bool wholeMap;
	const GameObjBlueprint* objbp = nullptr;
	std::unique_ptr<PositionDeterminer> pCentre;
	std::unique_ptr<ValueDeterminer> vHalfSize;
	ActionFloodfill(bool wholeMap) : wholeMap(wholeMap) {}
	virtual void run(SrvScriptContext* ctx) override {
		Server* server = ctx->server;
		if (!objbp || !server->terrain || !ctx->getSelf())
			return;
		const auto [w, h] = server->terrain->getNumPlayableTiles();
		int x0 = 0, z0 = 0, x1 = w - 1, z1 = h - 1;
		if (!wholeMap) {
			const OrientedPosition c = pCentre->eval(ctx);
			const float r = vHalfSize->eval(ctx);
			if (!c.found || r <= 0.0f)
				return;
			const float cx = std::floor(c.position.x / 5.0f) * 5.0f + 2.5f, cz = std::floor(c.position.z / 5.0f) * 5.0f + 2.5f;
			x0 = std::max(0, (int)std::floor((cx - r) / 5.0f));
			z0 = std::max(0, (int)std::floor((cz - r) / 5.0f));
			x1 = std::min(w - 1, (int)std::floor((cx + r) / 5.0f));
			z1 = std::min(h - 1, (int)std::floor((cz + r) / 5.0f));
		}
		ServerGameObject* player = ctx->getSelf()->getPlayer();
		for (int tx = x0; tx <= x1; tx++)
			for (int tz = z0; tz <= z1; tz++) {
				const float x = tx * 5.0f + 2.5f, z = tz * 5.0f + 2.5f;
				server->spawnObject(objbp, player, Vector3(x, server->terrain->getHeight(x, z), z), Vector3());
			}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		objbp = gs.readObjBlueprintPtr(gsf);
		if (!wholeMap) {
			pCentre.reset(PositionDeterminer::createFrom(gsf, gs));
			vHalfSize.reset(ReadValueDeterminer(gsf, gs));
		}
	}
};

// ASSERT <value> "<message>": WKB.exe's release build does nothing (0x4a0be0); wkbai prints the
// message when the value is 0
struct ActionAssert : Action {
	std::unique_ptr<ValueDeterminer> value;
	std::string message;
	virtual void run(SrvScriptContext* ctx) override {
		if (value->eval(ctx) == 0.0f)
			printf("ASSERT failed: %s\n", message.c_str());
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		value.reset(ReadValueDeterminer(gsf, gs));
		message = gsf.nextString(true);
	}
};

// Read and left without effect, as in WKB.exe (their execute is an empty 0x4a0be0):
// DISPLAY_ON_MINIMAP <finder> <value> <value> <finder> and SET_AMBIENT_LIGHTING <r> <g> <b>
// (three plain numbers)
struct ActionReadOnly : Action {
	std::vector<std::unique_ptr<ObjectFinder>> finders;
	std::vector<std::unique_ptr<ValueDeterminer>> values;
	const char* signature;
	ActionReadOnly(const char* signature) : signature(signature) {}
	virtual void run(SrvScriptContext* ctx) override {}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		for (const char* c = signature; *c; c++)
			switch (*c) {
			case 'F': finders.emplace_back(ReadFinder(gsf, gs)); break;
			case 'V': values.emplace_back(ReadValueDeterminer(gsf, gs)); break;
			case 'I': gsf.nextInt(); break;
			}
	}
};

// DEREGISTER_WORK_ORDER <unit finder> <city finder> (WKB.exe 0x47cfd0): the work orders
// REGISTER_WORK_ORDER gave the cities for those units dropped. As in the original the units are
// matched by the finder itself, so only FINDER_RESULTS "<name>" (the one REGISTER takes) matches.
struct ActionDeregisterWorkOrder : Action {
	int gsUnitFinder = -1;
	std::unique_ptr<ObjectFinder> otherFinder;
	std::unique_ptr<ObjectFinder> cityFinder;
	virtual void run(SrvScriptContext* ctx) override {
		if (gsUnitFinder < 0)
			return;
		for (ServerGameObject* city : cityFinder->eval(ctx))
			if (ServerGameObject* player = city->getPlayer())
				player->aiController.deregisterWorkOrder(city, Server::instance->gameSet->objectFinderDefinitions[gsUnitFinder]);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		const char* before = gsf.cursor;
		if (gsf.nextString() == "FINDER_RESULTS")
			gsUnitFinder = gs.objectFinderDefinitions.readIndex(gsf);
		else {
			gsf.cursor = before;
			otherFinder.reset(ReadFinder(gsf, gs));
		}
		cityFinder.reset(ReadFinder(gsf, gs));
	}
};

// ENABLE_SHADOW / DISABLE_SHADOW <finder> (WKB.exe 0x4811e0 / 0x47e9b0): the objects' static
// shadow on or off. (Both of the original's turn it off.)
struct ActionShadowSwitch : Action {
	bool on;
	std::unique_ptr<ObjectFinder> finder;
	ActionShadowSwitch(bool on) : on(on) {}
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->sendShadowSwitch(obj, on);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { finder.reset(ReadFinder(gsf, gs)); }
};

// DISPLAY_SAVE_GAME_MENU (WKB.exe 0x47f7b0): self's player's client opens the Save screen
struct ActionDisplaySaveGameMenu : Action {
	virtual void run(SrvScriptContext* ctx) override {
		if (ServerGameObject* self = ctx->getSelf())
			ctx->server->openSaveGameMenu(self->getPlayer());
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {}
};

// PLAY_LOOPED_SOUND "<tag>" <source> <receiver> (WKB.exe 0x48aaa0): PLAY_SOUND, looping until
// STOP_SOUND of the source
struct ActionPlayLoopedSound : Action {
	int soundTag;
	std::unique_ptr<ObjectFinder> objFrom, objTo;
	virtual void run(SrvScriptContext* ctx) override {
		if (auto* from = objFrom->getFirst(ctx))
			for (ServerGameObject* to : objTo->eval(ctx))
				ctx->server->playLoopedSound(from, soundTag, to);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		soundTag = gs.soundTags.readIndex(gsf);
		objFrom.reset(ReadFinder(gsf, gs));
		objTo.reset(ReadFinder(gsf, gs));
	}
};

// REEVALUATE_TASK_PROXIMITY <finder> (WKB.exe 0x48ce20): the current task's PROXIMITY_REQUIREMENT
// evaluated again (-1 without one)
struct ActionReevaluateTaskProximity : Action {
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx)) {
			Order* order = obj->orderConfig.getCurrentOrder();
			Task* task = order && order->isWorking() ? order->getCurrentTask() : nullptr;
			if (!task)
				continue;
			if (task->blueprint->proximityRequirement) {
				SrvScriptContext tctx(Server::instance, obj);
				task->proximity = task->blueprint->proximityRequirement->eval(&tctx);
			}
			else
				task->proximity = -1.0f;
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { finder.reset(ReadFinder(gsf, gs)); }
};

// REPEAT_SEQUENCE_AFTER_DELAY "<sequence>" <finder> <count> <delay> (WKB.exe 0x48f0e0): after the
// delay (at once when it isn't positive), the sequence count times for each object, the objects
// found now
struct ActionRepeatSequenceAfterDelay : Action {
	const ActionSequence* sequence;
	std::unique_ptr<ObjectFinder> finder;
	std::unique_ptr<ValueDeterminer> vdCount, vdDelay;
	virtual void run(SrvScriptContext* ctx) override {
		if (!sequence)
			return;
		const int count = dm::toInt(vdCount->eval(ctx));
		if (count <= 0)
			return;
		auto objs = finder->eval(ctx);
		const float delay = vdDelay->eval(ctx);
		if (delay <= 0.0f) {
			for (ServerGameObject* obj : objs) {
				auto _1 = ctx->change(ctx->sequenceExecutor, ctx->getSelf());
				auto _2 = ctx->changeSelf(obj);
				for (int i = 0; i < count; i++)
					sequence->run(ctx);
			}
			return;
		}
		Server::DelayedSequence ds;
		ds.executor = ctx->getSelf();
		ds.actionSequence = sequence;
		for (ServerGameObject* obj : objs)
			ds.selfs.emplace_back(obj);
		const game_time_t atTime = Server::instance->timeManager.currentTime + delay;
		for (int i = 0; i < count; i++)
			Server::instance->delayedSequences.insert(std::make_pair(atTime, ds));
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sequence = gs.actionSequences.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
		vdCount.reset(ReadValueDeterminer(gsf, gs));
		vdDelay.reset(ReadValueDeterminer(gsf, gs));
	}
};

// RESET_FOG_OF_WAR <objects> <players> (WKB.exe 0x491f50): REVEAL_FOG_OF_WAR undone
struct ActionResetFogOfWar : Action {
	std::unique_ptr<ObjectFinder> fObjects, fPlayers;
	virtual void run(SrvScriptContext* ctx) override {
		auto players = fPlayers->eval(ctx);
		for (ServerGameObject* obj : fObjects->eval(ctx))
			for (ServerGameObject* p : players) {
				ServerGameObject* player = p->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER ? p : p->getPlayer();
				ctx->server->resetFogOfWar(obj, player);
			}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		fObjects.reset(ReadFinder(gsf, gs));
		fPlayers.reset(ReadFinder(gsf, gs));
	}
};

// SUSPEND_ORDER / RESUME_ORDER <finder> (WKB.exe 0x561d30 / 0x561d60): the first active order held
// (its task's and its own SUSPENSION_SEQUENCE run) until RESUME_ORDER, which takes up every held
// order (RESUMPTION_SEQUENCEs)
struct ActionSuspendOrder : Action {
	bool resume;
	std::unique_ptr<ObjectFinder> finder;
	ActionSuspendOrder(bool resume) : resume(resume) {}
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx)) {
			if (resume) {
				for (Order& order : obj->orderConfig.orders)
					if (order.scriptSuspended) {
						order.scriptSuspended = false;
						if (order.state == OTS_SUSPENDED)
							order.resume();
					}
			}
			else
				for (Order& order : obj->orderConfig.orders)
					if (order.state == OTS_PROCESSING && !order.scriptSuspended) {
						order.suspend();
						order.scriptSuspended = true;
						break;
					}
		}
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { finder.reset(ReadFinder(gsf, gs)); }
};

// SET_ACTIVE_MISSION_OBJECTIVES_MAP_GRAPHIC "<picture>" <players> (WKB.exe 0x494750): the picture
// in the players' Mission Objectives window
struct ActionSetObjectivesMapGraphic : Action {
	std::string path;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		ForEachObjectivesPlayer(ctx, finder.get(), [&](ServerGameObject* player) { ctx->server->setObjectivesMapGraphic(player, path); });
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		path = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

// SET_TILE_STATUS <status> <position> (WKB.exe 0x496f70): the position's tile, if passable now,
// gets the status (CommonGameState::Tile::scriptStatus)
struct ActionSetTileStatus : Action {
	int status = 5;
	std::unique_ptr<PositionDeterminer> pos;
	virtual void run(SrvScriptContext* ctx) override {
		const OrientedPosition p = pos->eval(ctx);
		if (p.found)
			ctx->server->setTileStatus((int)std::floor(p.position.x / 5.0f), (int)std::floor(p.position.z / 5.0f), status);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		static const char* const names[6] = { "BLOCKED", "CANNOT_BE_CONSTRUCTED_UPON", "BLOCKED_BY_CITY_PERIMETER", "CONTAINS_WALL_SECTION", "HAS_FORMATION", "PASSABLE" };
		const std::string word = gsf.nextString();
		for (int i = 0; i < 6; i++)
			if (word == names[i])
				status = i;
		pos.reset(PositionDeterminer::createFrom(gsf, gs));
	}
};

// SWITCH_FOOTPRINT "<footprint>" (WKB.exe 0x49c7d0): self, a building, takes the tiles of that
// footprint instead of its type's. (The original frees and takes its old ones again.)
struct ActionSwitchFootprint : Action {
	const Footprint* footprint = nullptr;
	virtual void run(SrvScriptContext* ctx) override {
		ServerGameObject* obj = ctx->getSelf();
		Server* server = ctx->server;
		if (!obj || !footprint || obj->blueprint->bpClass != Tags::GAMEOBJCLASS_BUILDING || !server->tiles || !server->terrain)
			return;
		const Footprint* old = obj->footprintOverride ? obj->footprintOverride : obj->blueprint->footprint;
		if (old == footprint)
			return;
		if (old) {
			const auto [w, h] = server->terrain->getNumPlayableTiles();
			const auto origin = old->rotateOrigin(obj->orientation.y);
			const int ox = (int)((obj->position.x - origin.first) / 5.0f), oz = (int)((obj->position.z - origin.second) / 5.0f);
			for (const auto& to : old->tiles) {
				const auto ro = to.rotate(obj->orientation.y);
				const int px = ox + ro.first, pz = oz + ro.second;
				if (px >= 0 && px < w && pz >= 0 && pz < h && server->tiles[(size_t)pz * w + px].building == obj->id)
					server->tiles[(size_t)pz * w + px].building = nullptr;
			}
		}
		obj->footprintOverride = footprint;
		server->updateOccupiedTiles(obj, obj->position, obj->orientation, obj->position, obj->orientation);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override { footprint = gs.footprints.readPtr(gsf); }
};

// SWITCH_OFF_INTENSITY_MAP "<map>" <finder> (WKB.exe 0x49dbc0): SWITCH_ON_INTENSITY_MAP undone
struct ActionSwitchOffIntensityMap : Action {
	std::string map;
	std::unique_ptr<ObjectFinder> finder;
	virtual void run(SrvScriptContext* ctx) override {
		for (ServerGameObject* obj : finder->eval(ctx))
			ctx->server->intensityMaps.switchOff(obj, map);
	}
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		map = gsf.nextString(true);
		finder.reset(ReadFinder(gsf, gs));
	}
};

Action *ReadAction(GSFileParser &gsf, const GameSet &gs)
{
	Action *action;
	const auto name = gsf.nextString();
	switch (Tags::ACTION_tagDict.getTagID(name.c_str())) {
	case Tags::ACTION_TRACE: action = new ActionTrace; break;
	case Tags::ACTION_TRACE_VALUE: action = new ActionTraceValue; break;
	case Tags::ACTION_TRACE_FINDER_RESULTS: action = new ActionTraceFinderResults; break;
	case Tags::ACTION_TRACE_POSITION: action = new ActionTracePosition; break;
	case Tags::ACTION_TRACE_POSITIONS_OF: action = new ActionTracePositionsOf; break;
	case Tags::ACTION_SET_ITEM: action = new ActionSetItem; break;
	case Tags::ACTION_INCREASE_ITEM: action = new ActionIncreaseItem; break;
	case Tags::ACTION_DECREASE_ITEM: action = new ActionDecreaseItem; break;
	case Tags::ACTION_UPON_CONDITION:action = new ActionUponCondition; break;
	case Tags::ACTION_EXECUTE_SEQUENCE: action = new ActionExecuteSequence; break;
	case Tags::ACTION_EXECUTE_SEQUENCE_AFTER_DELAY: action = new ActionExecuteSequenceAfterDelay; break;
	case Tags::ACTION_PLAY_ANIMATION_IF_IDLE: action = new ActionPlayAnimationIfIdle; break;
	case Tags::ACTION_EXECUTE_ONE_AT_RANDOM: action = new ActionExecuteOneAtRandom; break;
	case Tags::ACTION_TERMINATE_THIS_TASK: action = new ActionTerminateThisTask; break;
	case Tags::ACTION_TERMINATE_THIS_ORDER: action = new ActionTerminateThisOrder; break;
	case Tags::ACTION_TERMINATE_TASK: action = new ActionTerminateTask; break;
	case Tags::ACTION_TERMINATE_ORDER: action = new ActionTerminateOrder; break;
	case Tags::ACTION_CANCEL_ORDER: action = new ActionCancelOrder; break;
	case Tags::ACTION_TRANSFER_CONTROL: action = new ActionTransferControl; break;
	case Tags::ACTION_ASSIGN_ORDER_VIA: action = new ActionAssignOrderVia; break;
	case Tags::ACTION_REMOVE: action = new ActionRemove; break;
	case Tags::ACTION_ASSIGN_ALIAS: action = new ActionAssignAlias; break;
	case Tags::ACTION_UNASSIGN_ALIAS: action = new ActionUnassignAlias; break;
	case Tags::ACTION_CLEAR_ALIAS: action = new ActionClearAlias; break;
	case Tags::ACTION_ADD_REACTION: action = new ActionAddReaction; break;
	case Tags::ACTION_REMOVE_REACTION: action = new ActionRemoveReaction; break;
	case Tags::ACTION_SEND_EVENT: action = new ActionSendEvent; break;
	case Tags::ACTION_CREATE_OBJECT_VIA: action = new ActionCreateObjectVia; break;
	case Tags::ACTION_REGISTER_ASSOCIATES: action = new ActionRegisterAssociates; break;
	case Tags::ACTION_DEREGISTER_ASSOCIATES: action = new ActionDeregisterAssociates; break;
	case Tags::ACTION_CLEAR_ASSOCIATES: action = new ActionClearAssociates; break;
	case Tags::ACTION_CONVERT_TO: action = new ActionConvertTo; break;
	case Tags::ACTION_SWITCH_APPEARANCE: action = new ActionSwitchAppearance; break;
	case Tags::ACTION_CONVERT_ACCORDING_TO_TAG: action = new ActionConvertAccordingToTag; break;
	case Tags::ACTION_REPEAT_SEQUENCE: action = new ActionRepeatSequence; break;
	case Tags::ACTION_IDENTIFY_AND_MARK_CLUSTERS: action = new ActionIdentifyAndMarkClusters; break;
	case Tags::ACTION_EXECUTE_SEQUENCE_OVER_PERIOD: action = new ActionExecuteSequenceOverPeriod; break;
	case Tags::ACTION_REPEAT_SEQUENCE_OVER_PERIOD: action = new ActionRepeatSequenceOverPeriod; break;
	case Tags::ACTION_DISPLAY_GAME_TEXT_WINDOW: action = new ActionDisplayGameTextWindow; break;
	case Tags::ACTION_SET_SCALE: action = new ActionSetScale; break;
	case Tags::ACTION_TERMINATE: action = new ActionTerminate; break;
	case Tags::ACTION_HIDE_GAME_TEXT_WINDOW: action = new ActionHideGameTextWindow; break;
	case Tags::ACTION_HIDE_CURRENT_GAME_TEXT_WINDOW: action = new ActionHideCurrentGameTextWindow; break;
	case Tags::ACTION_DISABLE: action = new ActionDisable; break;
	case Tags::ACTION_ENABLE: action = new ActionEnable; break;
	case Tags::ACTION_SET_SELECTABLE: action = new ActionSetSelectable; break;
	case Tags::ACTION_SET_TARGETABLE: action = new ActionSetTargetable; break;
	case Tags::ACTION_SET_RENDERABLE: action = new ActionSetRenderable; break;
	case Tags::ACTION_SEND_PACKAGE: action = new ActionSendPackage; break;
	case Tags::ACTION_CHANGE_REACTION_PROFILE: action = new ActionChangeReactionProfile; break;
	case Tags::ACTION_SWITCH_CONDITION: action = new ActionSwitchCondition; break;
	case Tags::ACTION_SWITCH_HIGHEST: action = new ActionSwitchHighest; break;
	case Tags::ACTION_PLAY_CLIP: action = new ActionPlayClip; break;
	case Tags::ACTION_STORE_CAMERA_POSITION: action = new ActionStoreCameraPosition; break;
	case Tags::ACTION_SNAP_CAMERA_TO_STORED_POSITION: action = new ActionSnapCameraToStoredPosition; break;
	case Tags::ACTION_PLAY_CAMERA_PATH: action = new ActionPlayCameraPath; break;
	case Tags::ACTION_STOP_CAMERA_PATH_PLAYBACK: action = new ActionStopCameraPathPlayback; break;
	case Tags::ACTION_CREATE_FORMATION: action = new ActionCreateFormation; break;
	case Tags::ACTION_CREATE_FORMATION_REFERENCE: action = new ActionCreateFormation; break;
	case Tags::ACTION_SET_INDEXED_ITEM: action = new ActionSetIndexedItem; break;
	case Tags::ACTION_INCREASE_INDEXED_ITEM: action = new ActionIncreaseIndexedItem; break;
	case Tags::ACTION_DECREASE_INDEXED_ITEM: action = new ActionDecreaseIndexedItem; break;
	case Tags::ACTION_COPY_FACING_OF: action = new ActionCopyFacingOf; break;
	case Tags::ACTION_PLAY_SOUND: action = new ActionPlaySound; break;
	case Tags::ACTION_PLAY_MUSIC: action = new ActionPlayMusic; break;
	case Tags::ACTION_FORCE_PLAY_MUSIC: action = new ActionPlayMusic; break;
	case Tags::ACTION_TELEPORT: action = new ActionTeleport; break;
	case Tags::ACTION_CHANGE_DIPLOMATIC_STATUS: action = new ActionChangeDiplomaticStatus; break;
	case Tags::ACTION_SINK_AND_REMOVE: action = new ActionSinkAndRemove; break;
	case Tags::ACTION_PLAY_SOUND_AT_POSITION: if (gs.version >= gs.GSVERSION_WKBATTLES) action = new ActionPlaySoundAtPosition_Battles; else action = new ActionPlaySoundAtPosition_WKO; break;
	case Tags::ACTION_FACE_TOWARDS: action = new ActionFaceTowards; break;
	case Tags::ACTION_SNAP_CAMERA_TO_POSITION: action = new ActionSnapCameraToPosition; break;
	case Tags::ACTION_REEVALUATE_TASK_TARGET: action = new ActionReevaluateTaskTarget; break;
	case Tags::ACTION_PLAY_SPECIAL_EFFECT: action = new ActionPlaySpecialEffect; break;
	case Tags::ACTION_PLAY_SPECIAL_EFFECT_BETWEEN: action = new ActionPlaySpecialEffectBetween; break;
	case Tags::ACTION_ATTACH_SPECIAL_EFFECT: action = new ActionAttachSpecialEffect; break;
	case Tags::ACTION_CREATE_OBJECT: action = new ActionCreateObject; break;
	case Tags::ACTION_ATTACH_LOOPING_SPECIAL_EFFECT: action = new ActionAttachLoopingSpecialEffect; break;
	case Tags::ACTION_DETACH_LOOPING_SPECIAL_EFFECT: action = new ActionDetachLoopingSpecialEffect; break;
	case Tags::ACTION_SKIP_CAMERA_PATH_PLAYBACK: action = new ActionSkipCameraPathPlayback; break;
	case Tags::ACTION_ACTIVATE_PLAN: action = new ActionActivatePlan; break;
	case Tags::ACTION_REGISTER_WORK_ORDER: action = new ActionRegisterWorkOrder; break;
	case Tags::ACTION_ABANDON_PLAN: action = new ActionAbandonPlan; break;
	case Tags::ACTION_ACTIVATE_COMMISSION: action = new ActionActivateCommission; break;
	case Tags::ACTION_DEACTIVATE_COMMISSION: action = new ActionDeactivateCommission; break;
	case Tags::ACTION_INTERPOLATE_CAMERA_TO_POSITION: action = new ActionInterpolateCameraToPosition; break;
	case Tags::ACTION_INTERPOLATE_CAMERA_TO_STORED_POSITION: action = new ActionInterpolateCameraToStoredPosition; break;
	case Tags::ACTION_DISBAND_FORMATION: action = new ActionDisbandFormation; break;
	case Tags::ACTION_LEAVE_FORMATION: action = new ActionLeaveFormation; break;
	case Tags::ACTION_STOP_SOUND: action = new ActionStopSound; break;
	case Tags::ACTION_FADE_STOP_MUSIC: action = new ActionStopMusic(true); break;
	case Tags::ACTION_ENABLE_GAME_INTERFACE: action = new ActionGameInterface(true); break;
	case Tags::ACTION_DISABLE_GAME_INTERFACE: action = new ActionGameInterface(false); break;
	case Tags::ACTION_INDICATE_POSITION_OF_MISSION_OBJECTIVES_ENTRY: action = new ActionObjectiveMarker(1); break;
	case Tags::ACTION_TRACK_OBJECT_POSITION_FROM_MISSION_OBJECTIVES_ENTRY: action = new ActionObjectiveMarker(2); break;
	case Tags::ACTION_STOP_INDICATING_POSITION_OF_MISSION_OBJECTIVES_ENTRY: action = new ActionObjectiveMarker(0); break;
	case Tags::ACTION_UNLOCK_LEVEL: action = new ActionUnlockLevel; break;
		// Below are ignored actions (that should not affect gameplay very much)
	case Tags::ACTION_SWITCH_ON_INTENSITY_MAP: action = new ActionSwitchOnIntensityMap; break;
	case Tags::ACTION_LOCK_TIME: action = new ActionLockTime(true); break;
	case Tags::ACTION_UNLOCK_TIME: action = new ActionLockTime(false); break;
	case Tags::ACTION_DISPLAY_LOAD_GAME_MENU:
	case Tags::ACTION_SET_RECONNAISSANCE:
	case Tags::ACTION_RESERVE_TILE_FOR_CONSTRUCTION:
	case Tags::ACTION_RESERVE_SPACE_FOR_CONSTRUCTION:
	case Tags::ACTION_REGISTER_VICTOR:
		action = new ActionNop; break;
	case Tags::ACTION_MAKE_DIPLOMATIC_OFFER: action = new ActionMakeDiplomaticOffer; break;
	case Tags::ACTION_DECLINE_DIPLOMATIC_OFFER: action = new ActionAnswerDiplomaticOffer(false); break;
	case Tags::ACTION_SEND_CHAT_MESSAGE: action = new ActionSendChatMessage; break;
	case Tags::ACTION_ADOPT_APPEARANCE_FOR: action = new ActionAdoptAppearanceFor; break;
	case Tags::ACTION_SHOW_BLINKING_DOT_ON_MINIMAP: action = new ActionMinimapAlert(false); break;
	case Tags::ACTION_COLLAPSING_CIRCLE_ON_MINIMAP: action = new ActionMinimapAlert(true); break;
	case Tags::ACTION_ADOPT_DEFAULT_APPEARANCE_FOR: action = new ActionAdoptDefaultAppearanceFor; break;
	case Tags::ACTION_REVEAL_FOG_OF_WAR: action = new ActionRevealFogOfWar; break;
	case Tags::ACTION_SET_CHAT_PERSONALITY: action = new ActionSetChatPersonality; break;
	case Tags::ACTION_ENABLE_DIPLOMACY_WINDOW: action = new ActionDiplomacyWindow(Server::WINDOW_DIPLOMACY, true); break;
	case Tags::ACTION_DISABLE_DIPLOMACY_WINDOW: action = new ActionDiplomacyWindow(Server::WINDOW_DIPLOMACY, false); break;
	case Tags::ACTION_ENABLE_DIPLOMATIC_REPORT_WINDOW: action = new ActionDiplomacyWindow(Server::WINDOW_REPORT, true); break;
	case Tags::ACTION_DISABLE_DIPLOMATIC_REPORT_WINDOW: action = new ActionDiplomacyWindow(Server::WINDOW_REPORT, false); break;
	case Tags::ACTION_ENABLE_TRIBUTES_WINDOW: action = new ActionDiplomacyWindow(Server::WINDOW_TRIBUTES, true); break;
	case Tags::ACTION_DISABLE_TRIBUTES_WINDOW: action = new ActionDiplomacyWindow(Server::WINDOW_TRIBUTES, false); break;
	case Tags::ACTION_SET_ACTIVE_MISSION_OBJECTIVES: action = new ActionSetActiveMissionObjectives; break;
	case Tags::ACTION_SHOW_MISSION_OBJECTIVES_ENTRY: action = new ActionMissionObjectivesEntry(MissionObjectives::SHOWN); break;
	case Tags::ACTION_SHOW_MISSION_OBJECTIVES_ENTRY_INACTIVE: action = new ActionMissionObjectivesEntry(MissionObjectives::INACTIVE); break;
	case Tags::ACTION_HIDE_MISSION_OBJECTIVES_ENTRY: action = new ActionMissionObjectivesEntry(MissionObjectives::HIDDEN); break;
	case Tags::ACTION_CONQUER_LEVEL: action = new ActionConquerLevel; break;
	case Tags::ACTION_EXIT_TO_MAIN_MENU: action = new ActionExitToMainMenu; break;
	case Tags::ACTION_REMOVE_MULTIPLAYER_PLAYER: action = new ActionRemoveMultiplayerPlayer; break;
	case Tags::ACTION_BOOT_LEVEL: action = new ActionBootLevel; break;
	case Tags::ACTION_UPDATE_USER_PROFILE: action = new ActionUpdateUserProfile; break;
		//
	default:
		// keywords of the original without a tag in wkbre2's list
		if (name == "SWITCH_LOWEST") { action = new ActionSwitchLowest; break; }
		if (name == "SET_CAMPAIGN_FLAG") { action = new ActionSetCampaignFlag; break; }
		if (name == "ACCEPT_DIPLOMATIC_OFFER") { action = new ActionAnswerDiplomaticOffer(true); break; }
		// the *_STAT traces read as the plain ones (debug output; extra words on the line are skipped)
		if (name == "TRACE_STAT") { action = new ActionTrace; break; }
		if (name == "TRACE_VALUE_STAT") { action = new ActionTraceValue; break; }
		if (name == "TRACE_FINDER_RESULTS_STAT") { action = new ActionTraceFinderResults; break; }
		if (name == "PAUSE_GAME") { action = new ActionPauseGame(true); break; }
		if (name == "RESUME_GAME") { action = new ActionPauseGame(false); break; }
		if (name == "RECALCULATE_SIGHT_RANGE") { action = new ActionRecalculateSightRange; break; }
		if (name == "STOP_MUSIC") { action = new ActionStopMusic(false); break; }
		if (name == "FLOODFILL_AREA_WITH") { action = new ActionFloodfill(false); break; }
		if (name == "FLOODFILL_MAP_WITH") { action = new ActionFloodfill(true); break; }
		if (name == "ABORT_TASK") { action = new ActionTerminateTask; break; } // the same function in WKB.exe (0x561cd0)
		if (name == "ASSERT") { action = new ActionAssert; break; }
		if (name == "DEREGISTER_WORK_ORDER") { action = new ActionDeregisterWorkOrder; break; }
		if (name == "ENABLE_SHADOW") { action = new ActionShadowSwitch(true); break; }
		if (name == "DISABLE_SHADOW") { action = new ActionShadowSwitch(false); break; }
		if (name == "DISPLAY_ON_MINIMAP") { action = new ActionReadOnly("FVVF"); break; }
		if (name == "SET_AMBIENT_LIGHTING") { action = new ActionReadOnly("III"); break; }
		if (name == "DISPLAY_SAVE_GAME_MENU") { action = new ActionDisplaySaveGameMenu; break; }
		if (name == "PLAY_LOOPED_SOUND") { action = new ActionPlayLoopedSound; break; }
		if (name == "REEVALUATE_TASK_PROXIMITY") { action = new ActionReevaluateTaskProximity; break; }
		if (name == "REPEAT_SEQUENCE_AFTER_DELAY") { action = new ActionRepeatSequenceAfterDelay; break; }
		if (name == "RESET_FOG_OF_WAR") { action = new ActionResetFogOfWar; break; }
		if (name == "SUSPEND_ORDER") { action = new ActionSuspendOrder(false); break; }
		if (name == "RESUME_ORDER") { action = new ActionSuspendOrder(true); break; }
		if (name == "SET_ACTIVE_MISSION_OBJECTIVES_MAP_GRAPHIC") { action = new ActionSetObjectivesMapGraphic; break; }
		if (name == "SET_TILE_STATUS") { action = new ActionSetTileStatus; break; }
		if (name == "SWITCH_FOOTPRINT") { action = new ActionSwitchFootprint; break; }
		if (name == "SWITCH_OFF_INTENSITY_MAP") { action = new ActionSwitchOffIntensityMap; break; }
		action = new ActionUnknown(name, gsf.locate()); printf("WARNING: Unknown ACTION %s at %s\n", name.c_str(), gsf.locate().c_str()); break;
	}
	action->parse(gsf, gs);
	return action;
}

void ActionSequence::init(GSFileParser &gsf, const GameSet &gs, const char *endtag)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string strtag = gsf.nextTag();

		if (strtag == "ACTION")
			addActionFromGsf(gsf, gs);
		else if (strtag == endtag)
			return;
		gsf.advanceLine();
	}
	ferr("Action sequence reached end of file without END_ACTION_SEQUENCE!");
}

void ActionSequence::addActionFromGsf(GSFileParser& gsf, const GameSet& gs)
{
	if (actionList.empty()) {
		debugInfo = std::make_unique<ActionSequence::DebugInfo>();
		debugInfo->fileIndex = gsf.fileIndex;
	}
	if (debugInfo) {
		debugInfo->actionLineIndices.push_back(gsf.linenum);
	}
	actionList.push_back(std::unique_ptr<Action>(ReadAction(gsf, gs)));
}

// the simulation profiling test ("detail"): the time per action type (its own, without the
// actions it runs: an UPON_CONDITION's are theirs), ms
bool g_actionProfile = false;
std::map<std::string, double> g_actionMs;

void ActionSequence::run(SrvScriptContext* ctx) const {
	ScriptMark mark(ScriptMarks::SEQUENCE, this);
	const bool hasDebugInfo = debugInfo.get() && BreakpointManager::active();
	extern uint64_t g_scriptWork;
	g_scriptWork += actionList.size();
	for (size_t i = 0; i < actionList.size(); ++i) {
		if (hasDebugInfo) {
			BreakpointManager::instance().checkAndBreak(debugInfo->fileIndex, debugInfo->actionLineIndices[i]);
		}
		if (g_actionProfile) {
			static double inner = 0.0; // the time of the actions run inside the one running
			const double saved = inner;
			inner = 0.0;
			const uint64_t start = SDL_GetPerformanceCounter();
			actionList[i]->run(ctx);
			const double took = (double)(SDL_GetPerformanceCounter() - start) * 1000.0 / (double)SDL_GetPerformanceFrequency();
			const Action& a = *actionList[i];
			g_actionMs[typeid(a).name()] += took - inner;
			inner = saved + took;
		}
		else
			actionList[i]->run(ctx);
	}
}

void ActionSequence::run(ServerGameObject* self) const {
	SrvScriptContext ctx(Server::instance, self);
	run(&ctx);
}

void SequencePlayerCosts(const ActionSequence& seq, SrvScriptContext* ctx, const int* items, float* costs, int count)
{
	ServerGameObject* self = ctx->getSelf() ? (ServerGameObject*)ctx->getSelf() : nullptr;
	ServerGameObject* player = self ? self->getPlayer() : nullptr;
	for (const auto& action : seq.actionList) {
		const auto* dec = dynamic_cast<const ActionDecreaseItem*>(action.get());
		if (!dec || !player)
			continue;
		for (int i = 0; i < count; i++) {
			if (dec->item != items[i])
				continue;
			const auto found = dec->finder->eval(ctx);
			if (std::find(found.begin(), found.end(), player) != found.end())
				costs[i] += std::max(0.0f, dec->value->eval(ctx));
		}
	}
}
