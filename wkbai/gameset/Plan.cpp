// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "Plan.h"
#include "../util/GSFileParser.h"
#include "gameset.h"
#include "../util/util.h"
#include "../server.h"
#include "finder.h"
#include "ScriptContext.h"
#include "../util/SimRandom.h"
#include "../util/DetMath.h"

struct PFNUnknown : PlanNodeBlueprint {
	struct State : PlanNodeState {
	};
	std::string name;

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
	}
	virtual PlanNodeState* createState() override {
		return new State;
	}
	virtual void reset(PlanNodeState* state) override {
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		ferr("Unknown plan node %s", name.c_str());
		return true;
	}
};

struct PFNAction : PlanNodeBlueprint {
	struct State : PlanNodeState {
	};
	Action* action;

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		action = ReadAction(gsf, gs);
	}
	virtual PlanNodeState* createState() override {
		return new State;
	}
	virtual void reset(PlanNodeState* state) override {
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		action->run(ctx);
		return true;
	}
};

struct PFNWaitFor : PlanNodeBlueprint {
	struct State : PlanNodeState {
		float endTime = 0.0f;
	};
	virtual void saveState(const PlanNodeState* state, std::vector<double>& out) const override {
		out.push_back(((const State*)state)->endTime);
	}
	virtual bool loadState(PlanNodeState* state, const std::vector<double>& in, size_t& at) const override {
		if (at >= in.size())
			return false;
		((State*)state)->endTime = (float)in[at++];
		return true;
	}
	std::unique_ptr<ValueDeterminer> waitTime;
	
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		waitTime.reset(ReadValueDeterminer(gsf, gs));
	}
	virtual PlanNodeState* createState() override {
		return new State;
	}
	virtual void reset(PlanNodeState* state) override {
		((State*)state)->endTime = Server::instance->timeManager.currentTime;
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		return Server::instance->timeManager.currentTime >= (((State*)state)->endTime + waitTime->eval(ctx));
	}
};

struct PFNWaitUntil : PlanNodeBlueprint {
	struct State : PlanNodeState {
	};
	std::unique_ptr<ValueDeterminer> value;
	
	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		value.reset(ReadValueDeterminer(gsf, gs));
	}
	virtual PlanNodeState* createState() override {
		return new State;
	}
	virtual void reset(PlanNodeState* state) override {
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		return value->booleval(ctx);
	}
};

struct PFNStartLoop : PlanNodeBlueprint {
	struct State : PlanNodeState {
		PlanNodeSequence::State seqState;
	};
	PlanNodeSequence sequence;
	virtual void saveState(const PlanNodeState* state, std::vector<double>& out) const override {
		sequence.saveState(&((const State*)state)->seqState, out);
	}
	virtual bool loadState(PlanNodeState* state, const std::vector<double>& in, size_t& at) const override {
		return sequence.loadState(&((State*)state)->seqState, in, at);
	}
	std::unique_ptr<ValueDeterminer> loopBreakCondition;

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sequence.parse(gsf, gs, "END_LOOP");
		if (gsf.nextString() == "IF")
			loopBreakCondition.reset(ReadValueDeterminer(gsf, gs));
	}
	virtual PlanNodeState* createState() override {
		State* s = new State;
		s->seqState = sequence.createState();
		return s;
	}
	virtual void reset(PlanNodeState* state) override {
		sequence.reset(&((State*)state)->seqState);
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		bool done = sequence.execute(&((State*)state)->seqState, ctx);
		if (done) {
			if (loopBreakCondition && loopBreakCondition->booleval(ctx))
				return true;
			reset(state);
			return false;
		}
		else
			return false;
	}
};

struct PFNDeployArmyFrom : PlanNodeBlueprint {
	struct State : PlanNodeState {
	};
	const ArmyCreationSchedule* schedule;
	std::unique_ptr<ObjectFinder> finder;

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		schedule = gs.armyCreationSchedules.readPtr(gsf);
		finder.reset(ReadFinder(gsf, gs));
	}
	virtual PlanNodeState* createState() override {
		return new State;
	}
	virtual void reset(PlanNodeState* state) override {
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		if (!schedule || !schedule->armyType)
			return true;
		// very simple implementation for testing
		// TODO redo it
		printf("Army deployed using \"%s\" schedule!\n", ctx->server->gameSet->armyCreationSchedules.getString(schedule).c_str());

		if (ServerGameObject* settlement = finder->getFirst(ctx)) {
			// find the buildings to spawn the unit from
			// TODO: spawn unit from the correct building
			std::vector<ServerGameObject*> buildingCandidates;
			for (auto& ct : settlement->children) {
				if (ct.first.bpClass() == Tags::GAMEOBJCLASS_BUILDING)
					for(CommonGameObject* obj : ct.second)
						buildingCandidates.push_back((ServerGameObject*)obj);
			}
			// no buildings -> units can no longer spawn
			if (buildingCandidates.empty())
				return true;

			ServerGameObject* army = ctx->server->createObject(schedule->armyType);
			army->setParent(settlement->getPlayer());
			for (auto& spawn : schedule->spawnCharacters) {
				ServerGameObject* building = buildingCandidates[SimRand() % buildingCandidates.size()];
				// create the units
				auto _ = ctx->changeSelf(army);
				int numUnits = dm::toInt(spawn.count->eval(ctx)); // Not sure what should be the SELF
				numUnits = std::min(numUnits, 7); // prevent formations to be built until they are implemented
				for (int i = 0; i < numUnits; i++) {
					ServerGameObject* unit = ctx->server->createObject(spawn.type);
					unit->setParent(army);
					unit->setPosition(building->position);
				}
			}
			schedule->armyReadySequence.run(army);
		}
		return true;
	}
};

struct PFNNoOperation : PlanNodeBlueprint {
	struct State : PlanNodeState {
	};
	std::string name;

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
	}
	virtual PlanNodeState* createState() override {
		return new State;
	}
	virtual void reset(PlanNodeState* state) override {
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		printf("Ignored plan node %s\n", name.c_str());
		return true;
	}
};

struct PFNChooseAtRandom : PlanNodeBlueprint {
	struct State : PlanNodeState {
		PlanNodeSequence::State seqState;
		uint32_t index = 0;
	};
	PlanNodeSequence sequence;
	virtual void saveState(const PlanNodeState* state, std::vector<double>& out) const override {
		out.push_back(((const State*)state)->index);
		sequence.saveState(&((const State*)state)->seqState, out);
	}
	virtual bool loadState(PlanNodeState* state, const std::vector<double>& in, size_t& at) const override {
		if (at >= in.size())
			return false;
		const uint32_t index = (uint32_t)in[at++];
		((State*)state)->index = index < sequence.nodes.size() ? index : 0;
		return sequence.loadState(&((State*)state)->seqState, in, at);
	}

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		sequence.parse(gsf, gs, "END_CHOOSE_AT_RANDOM");
	}
	virtual PlanNodeState* createState() override {
		State* s = new State;
		s->seqState = sequence.createState();
		return s;
	}
	virtual void reset(PlanNodeState* state) override {
		State* s = (State*)state;
		s->index = SimRand() % sequence.nodes.size();
		s->seqState.currentNode = s->index;
		sequence.nodes[s->index]->reset(s->seqState.nodeStates[s->index]);
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		State* s = (State*)state;
		return sequence.nodes[s->index]->execute(s->seqState.nodeStates[s->index], ctx);
	}
};

struct PFNRegisterWorkOrder : PlanNodeBlueprint {
	struct State : PlanNodeState {
	};
	int gsUnitFinder;
	const WorkOrder* workOrder;
	std::unique_ptr<ObjectFinder> cityFinder;

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		auto str = gsf.nextString();
		if (str != "FINDER_RESULTS")
			ferr("REGISTER_WORK_ORDER must be followed by a FINDER_RESULTS!");
		gsUnitFinder = gs.objectFinderDefinitions.readIndex(gsf);
		workOrder = gs.workOrders.readPtr(gsf);
		cityFinder.reset(ReadFinder(gsf, gs));
	}
	virtual PlanNodeState* createState() override {
		return new State;
	}
	virtual void reset(PlanNodeState* state) override {
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		for (ServerGameObject* city : cityFinder->eval(ctx)) {
			city->getPlayer()->aiController.registerWorkOrder(city, Server::instance->gameSet->objectFinderDefinitions.getPointer(gsUnitFinder) ? Server::instance->gameSet->objectFinderDefinitions[gsUnitFinder] : nullptr, workOrder);
		}
		return true;
	}
};

struct PFNIf : PlanNodeBlueprint {
	struct State : PlanNodeState {
		PlanNodeSequence::State seqStateTrue, seqStateFalse;
		PlanNodeSequence* chosenSequence = nullptr;
	};
	std::unique_ptr<ValueDeterminer> condition;
	PlanNodeSequence sequenceTrue, sequenceFalse;
	// (the branch taken: 0 none yet, 1 true, 2 false)
	virtual void saveState(const PlanNodeState* state, std::vector<double>& out) const override {
		const State* s = (const State*)state;
		out.push_back(!s->chosenSequence ? 0 : s->chosenSequence == &sequenceTrue ? 1 : 2);
		sequenceTrue.saveState(&s->seqStateTrue, out);
		sequenceFalse.saveState(&s->seqStateFalse, out);
	}
	virtual bool loadState(PlanNodeState* state, const std::vector<double>& in, size_t& at) const override {
		State* s = (State*)state;
		if (at >= in.size())
			return false;
		const int chosen = (int)in[at++];
		s->chosenSequence = chosen == 1 ? (PlanNodeSequence*)&sequenceTrue : chosen == 2 ? (PlanNodeSequence*)&sequenceFalse : nullptr;
		return sequenceTrue.loadState(&s->seqStateTrue, in, at) && sequenceFalse.loadState(&s->seqStateFalse, in, at);
	}

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		condition.reset(ReadValueDeterminer(gsf, gs));

		gsf.advanceLine();
		PlanNodeSequence* curSequence = &sequenceTrue;
		while (!gsf.eof) {
			std::string strtag = gsf.nextTag();
			if (strtag == "END_IF")
				return;
			else if (strtag == "ELSE")
				curSequence = &sequenceFalse;
			else if (!strtag.empty() && strtag.substr(0, 2) != "//")
				curSequence->nodes.emplace_back(PlanNodeBlueprint::createFrom(strtag, gsf, gs));
			gsf.advanceLine();
		}
		ferr("Plan node IF sequence reached end of file without END_IF!");
	}
	virtual PlanNodeState* createState() override {
		State* s = new State;
		s->seqStateTrue = sequenceTrue.createState();
		s->seqStateFalse = sequenceFalse.createState();
		return s;
	}
	virtual void reset(PlanNodeState* state) override {
		State* s = (State*)state;
		s->chosenSequence = nullptr;
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		State* s = (State*)state;
		if (!s->chosenSequence) {
			s->chosenSequence = condition->booleval(ctx) ? &sequenceTrue : &sequenceFalse;
		}
		bool done = s->chosenSequence->execute((s->chosenSequence == &sequenceTrue) ? &s->seqStateTrue : &s->seqStateFalse, ctx);
		return done;
	}
};

struct PFNEmbeddedPlan : PlanNodeBlueprint {
	struct State : PlanNodeState {
		PlanNodeSequence::State seqState;
	};
	const PlanNodeSequence* embeddedPlan;
	virtual void saveState(const PlanNodeState* state, std::vector<double>& out) const override {
		if (embeddedPlan)
			embeddedPlan->saveState(&((const State*)state)->seqState, out);
	}
	virtual bool loadState(PlanNodeState* state, const std::vector<double>& in, size_t& at) const override {
		return !embeddedPlan || embeddedPlan->loadState(&((State*)state)->seqState, in, at);
	}

	virtual void parse(GSFileParser& gsf, const GameSet& gs) override {
		embeddedPlan = gs.plans.readPtr(gsf);
	}
	virtual PlanNodeState* createState() override {
		State* s = new State;
		if (embeddedPlan)
			s->seqState = embeddedPlan->createState();
		return s;
	}
	virtual void reset(PlanNodeState* state) override {
		State* s = (State*)state;
		if (embeddedPlan)
			embeddedPlan->reset(&s->seqState);
	}
	virtual bool execute(PlanNodeState* state, SrvScriptContext* ctx) override {
		State* s = (State*)state;
		return !embeddedPlan || embeddedPlan->execute(&s->seqState, ctx);
	}
};

PlanNodeBlueprint* PlanNodeBlueprint::createFrom(const std::string& tag, GSFileParser& gsf, const GameSet& gs)
{
	PlanNodeBlueprint* node;
	if (tag == "ACTION")
		node = new PFNAction;
	else if (tag == "WAIT_FOR")
		node = new PFNWaitFor;
	else if (tag == "WAIT_UNTIL")
		node = new PFNWaitUntil;
	else if (tag == "START_LOOP")
		node = new PFNStartLoop;
	else if (tag == "DEPLOY_ARMY_FROM")
		node = new PFNDeployArmyFrom;
	else if (tag == "CHOOSE_AT_RANDOM")
		node = new PFNChooseAtRandom;
	else if (tag == "REGISTER_WORK_ORDER")
		node = new PFNRegisterWorkOrder;
	else if (tag == "IF")
		node = new PFNIf;
	else if (tag == "EMBEDDED_PLAN")
		node = new PFNEmbeddedPlan;
	else if (tag == "EXPAND_SETTLEMENT" || tag == "REGISTER_EQUILIBRIUM_PROFILE") {
		auto nop = new PFNNoOperation;
		nop->name = tag;
		node = nop;
	}
	else {
		auto unk = new PFNUnknown;
		unk->name = tag;
		node = unk;
	}
	node->parse(gsf, gs);
	return node;
}

void PlanNodeSequence::parse(GSFileParser& gsf, const GameSet& gs, const char* endtag)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string strtag = gsf.nextTag();
		if (strtag == endtag)
			return;
		else if (!strtag.empty() && strtag.substr(0,2) != "//")
			nodes.emplace_back(PlanNodeBlueprint::createFrom(strtag, gsf, gs));
		gsf.advanceLine();
	}
	ferr("Plan node sequence reached end of file without %s!", endtag);
}

PlanNodeSequence::State PlanNodeSequence::createState() const
{
	State s;
	for (auto& node : nodes)
		s.nodeStates.push_back(node->createState());
	return s;
}

void PlanNodeSequence::reset(State* state) const
{
	state->currentNode = 0;
	nodes[0]->reset(state->nodeStates[0]);
}

void PlanNodeSequence::saveState(const State* state, std::vector<double>& out) const
{
	out.push_back((double)state->currentNode);
	for (size_t i = 0; i < nodes.size() && i < state->nodeStates.size(); i++)
		nodes[i]->saveState(state->nodeStates[i], out);
}

bool PlanNodeSequence::loadState(State* state, const std::vector<double>& in, size_t& at) const
{
	if (at >= in.size())
		return false;
	state->currentNode = std::min((size_t)in[at++], nodes.size());
	for (size_t i = 0; i < nodes.size() && i < state->nodeStates.size(); i++)
		if (!nodes[i]->loadState(state->nodeStates[i], in, at))
			return false;
	return true;
}

bool PlanNodeSequence::execute(State* state, SrvScriptContext* ctx) const
{
	while (state->currentNode < nodes.size()) {
		bool done = nodes[state->currentNode]->execute(state->nodeStates[state->currentNode], ctx);
		if (!done)
			break;
		state->currentNode += 1;
		if (state->currentNode < nodes.size())
			nodes[state->currentNode]->reset(state->nodeStates[state->currentNode]);
	}
	return state->currentNode >= nodes.size();
}

// Where a plan stands (the site trace, WKB_TRACE_SITES): the nodes from the plan down to the one
// running, "<index>:<kind>" each, an embedded plan by its name
std::string PlanWhere(const PlanNodeSequence& seq, const PlanNodeSequence::State& state)
{
	if (state.currentNode >= seq.nodes.size())
		return std::to_string(state.currentNode) + ":end";
	PlanNodeBlueprint* node = seq.nodes[state.currentNode].get();
	PlanNodeState* ns = state.nodeStates[state.currentNode];
	std::string s = std::to_string(state.currentNode) + ":";
	if (auto* n = dynamic_cast<PFNStartLoop*>(node))
		return s + "loop > " + PlanWhere(n->sequence, ((PFNStartLoop::State*)ns)->seqState);
	if (auto* n = dynamic_cast<PFNIf*>(node)) {
		auto* st = (PFNIf::State*)ns;
		if (!st->chosenSequence)
			return s + "if";
		const bool t = st->chosenSequence == &n->sequenceTrue;
		return s + (t ? "if(true) > " : "if(false) > ") + PlanWhere(*st->chosenSequence, t ? st->seqStateTrue : st->seqStateFalse);
	}
	if (auto* n = dynamic_cast<PFNEmbeddedPlan*>(node))
		return s + "plan \"" + Server::instance->gameSet->plans.getString(n->embeddedPlan) + "\" > " + PlanWhere(*n->embeddedPlan, ((PFNEmbeddedPlan::State*)ns)->seqState);
	if (dynamic_cast<PFNWaitUntil*>(node)) return s + "wait until";
	if (dynamic_cast<PFNWaitFor*>(node)) return s + "wait for";
	if (dynamic_cast<PFNDeployArmyFrom*>(node)) return s + "deploy army";
	if (dynamic_cast<PFNRegisterWorkOrder*>(node)) return s + "work order";
	if (dynamic_cast<PFNAction*>(node)) return s + "action";
	return s + "other";
}
