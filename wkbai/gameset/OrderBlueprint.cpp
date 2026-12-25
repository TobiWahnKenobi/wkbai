// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "OrderBlueprint.h"
#include "../util/GSFileParser.h"
#include "../gameset/gameset.h"
#include "finder.h"
#include "../server.h"
#include "ScriptContext.h"

void OrderBlueprint::parse(GSFileParser & gsf, GameSet &gs)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string tag = gsf.nextTag();
		if (tag == "END_ORDER")
			break;
		else if (tag == "IN_ORDER_CATEGORY")
			category = gs.orderCategories.readIndex(gsf);
		else if (tag == "CLASS_TYPE")
			this->classType = Tags::ORDTSKTYPE_tagDict.getTagID(gsf.nextString().c_str());
		else if (tag == "USE_TASK")
			if (auto* task = gs.tasks.readPtr(gsf))
				this->tasks.push_back(task);
		else if (tag == "REPLACES_SPAWN_ORDER")
			replacesSpawnOrder = gs.orders.readIndex(gsf);
		else if (tag == "FLAG") {
			std::string flag = gsf.nextString();
			if (flag == "CYCLE_ORDER")
				cycleOrder = true;
			else if (flag == "CANNOT_INTERRUPT_ORDER")
				cannotInterruptOrder = true;
			else if (flag == "OVERRIDE_NON_INTERRUPTIBLE_ORDERS")
				overrideNonInterruptible = true;
		}
		else if (tag == "PRE_CONDITION")
			preConditions.push_back(gs.equations.readIndex(gsf));
		else if (tag == "INITIALISATION_SEQUENCE")
			this->initSequence.init(gsf, gs, "END_INITIALISATION_SEQUENCE");
		else if (tag == "START_SEQUENCE")
			this->startSequence.init(gsf, gs, "END_START_SEQUENCE");
		else if (tag == "RESUMPTION_SEQUENCE")
			this->resumptionSequence.init(gsf, gs, "END_RESUMPTION_SEQUENCE");
		else if (tag == "SUSPENSION_SEQUENCE")
			this->suspensionSequence.init(gsf, gs, "END_SUSPENSION_SEQUENCE");
		else if (tag == "TERMINATION_SEQUENCE")
			this->terminationSequence.init(gsf, gs, "END_TERMINATION_SEQUENCE");
		else if (tag == "CANCELLATION_SEQUENCE")
			this->cancellationSequence.init(gsf, gs, "END_CANCELLATION_SEQUENCE");
		gsf.advanceLine();
	}
}

void TaskBlueprint::parse(GSFileParser & gsf, GameSet &gs)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string tag = gsf.nextTag();
		if (tag == "END_TASK")
			break;
		else if (tag == "IN_TASK_CATEGORY")
			category = gs.taskCategories.readIndex(gsf);
		else if (tag == "CLASS_TYPE")
			this->classType = Tags::ORDTSKTYPE_tagDict.getTagID(gsf.nextString().c_str());
		else if (tag == "TASK_TARGET")
			this->taskTarget = ReadFinder(gsf, gs);
		else if (tag == "INITIALISATION_SEQUENCE")
			this->initSequence.init(gsf, gs, "END_INITIALISATION_SEQUENCE");
		else if (tag == "START_SEQUENCE")
			this->startSequence.init(gsf, gs, "END_START_SEQUENCE");
		else if (tag == "RESUMPTION_SEQUENCE")
			this->resumptionSequence.init(gsf, gs, "END_RESUMPTION_SEQUENCE");
		else if (tag == "SUSPENSION_SEQUENCE")
			this->suspensionSequence.init(gsf, gs, "END_SUSPENSION_SEQUENCE");
		else if (tag == "TERMINATION_SEQUENCE")
			this->terminationSequence.init(gsf, gs, "END_TERMINATION_SEQUENCE");
		else if (tag == "CANCELLATION_SEQUENCE")
			this->cancellationSequence.init(gsf, gs, "END_CANCELLATION_SEQUENCE");
		else if (tag == "TRIGGER") {
			auto trigname = gsf.nextString();
			if (trigname == "COLLISION")
				collisionTrigger.init(gsf, gs, "END_TRIGGER");
			else if (trigname == "STRUCK_FLOOR")
				struckFloorTrigger.init(gsf, gs, "END_TRIGGER");
			else {
				this->triggers.emplace_back(Tags::TASKTRIGGER_tagDict.getTagID(trigname.c_str()));
				TriggerBlueprint& trig = this->triggers.back();
				if (trig.type == Tags::TASKTRIGGER_TIMER)
					trig.period = ReadValueDeterminer(gsf, gs);
				trig.actions.init(gsf, gs, "END_TRIGGER");
			}
		}
		else if (tag == "PROXIMITY_REQUIREMENT")
			this->proximityRequirement = ReadValueDeterminer(gsf, gs);
		else if (tag == "PROXIMITY_SATISFIED_SEQUENCE")
			this->proximitySatisfiedSequence.init(gsf, gs, "END_PROXIMITY_SATISFIED_SEQUENCE");
		else if (tag == "PROXIMITY_DISSATISFIED_SEQUENCE") {
			// an optional condition on the line; a comment there ("// ..." in Fire Arrow) is none
			if (!gsf.eol) {
				const std::string name = gsf.nextString(true);
				if (name.rfind("//", 0) != 0) {
					this->proximityDissatisfiedEquation = gs.equations.names.getIndex(name);
					if (this->proximityDissatisfiedEquation >= 0)
						this->proximityDissatisfiedFinder = ReadFinder(gsf, gs);
				}
			}
			this->proximityDissatisfiedSequence.init(gsf, gs, "END_PROXIMITY_DISSATISFIED_SEQUENCE");
		}
		else if (tag == "PLAY_ANIMATION") {
			auto animtype = gsf.nextString();
			if (animtype == "TAG")
				this->defaultAnim = gs.animations.readIndex(gsf);
			else if (animtype == "FROM_SELECTION") {
				gsf.advanceLine();
				while (!gsf.eof) {
					auto tag = gsf.nextTag();
					if (tag == "ON_EQUATION_SUCCESS") {
						int equ = gs.equations.readIndex(gsf);
						int anim = gs.animations.readIndex(gsf);
						this->equAnims.emplace_back(equ, anim);
					}
					else if (tag == "DEFAULT_ANIMATION")
						this->defaultAnim = gs.animations.readIndex(gsf);
					else if (tag == "END_PLAY_ANIMATION")
						break;
					gsf.advanceLine();
				}
			}
		}
		else if (tag == "USE_PREVIOUS_TASK_TARGET")
			usePreviousTaskTarget = true;
		else if (tag == "TERMINATE_ENTIRE_ORDER_IF_NO_TARGET")
			terminateEntireOrderIfNoTarget = true;
		else if (tag == "REJECT_TARGET_IF_IT_IS_TERMINATED")
			rejectTargetIfItIsTerminated = true;
		else if (tag == "PLAY_ANIMATION_ONCE")
			playAnimationOnce = true;
		else if (tag == "MOVEMENT_COMPLETED_SEQUENCE")
			movementCompletedSequence.init(gsf, gs, "END_MOVEMENT_COMPLETED_SEQUENCE");
		else if (tag == "MOVEMENT_STARTED_SEQUENCE")
			movementStartedSequence.init(gsf, gs, "END_MOVEMENT_STARTED_SEQUENCE");
		else if (tag == "PATHFIND_TO_SHORE")
			pathfindToShore = true;
		else if (tag == "SYNCH_ANIMATION_TO_FRACTION")
			synchAnimationToFraction = ReadValueDeterminer(gsf, gs);
		else if (tag == "PLAY_ANIMATION_TO_FIT")
			playAnimationToFit = ReadValueDeterminer(gsf, gs);
		else if (tag == "FILTER_CONDITION") {
			if (int equation = gs.equations.readIndex(gsf); equation != -1)
				filterConditionEquations.push_back(equation);
		}
		else if (tag == "IDENTIFY_TARGET_EACH_CYCLE")
			identifyTargetEachCycle = true;
		else if (tag == "ATTACHMENT_PATH_CATEGORY")
		{
			const std::string path = gsf.nextString();
			deliveryPath = path == "DELIVERY";
			activityPath = path == "ACTIVITY_PATH";
			attackPath = path == "ATTACK";
		}
		gsf.advanceLine();
	}
}

void OrderAssignmentBlueprint::parse(GSFileParser & gsf, GameSet &gs)
{
	gsf.advanceLine();
	while (!gsf.eof) {
		std::string tag = gsf.nextTag();
		if (tag == "END_ORDER_ASSIGNMENT")
			break;
		else if (tag == "ORDER_TO_ASSIGN")
			this->orderToAssign = gs.orders.readPtr(gsf);
		else if (tag == "ORDER_ASSIGNMENT_MODE")
			this->orderAssignmentMode = Tags::ORDERASSIGNMODE_tagDict.getTagID(gsf.nextString().c_str());
		else if (tag == "ORDER_TARGET")
			this->orderTarget = ReadFinder(gsf, gs);
		gsf.advanceLine();
	}
}

void OrderAssignmentBlueprint::assignTo(ServerGameObject* gameobj, SrvScriptContext* ctx, ServerGameObject* giver) const
{
	if (!this->orderToAssign)
		return;
	auto _1 = ctx->changeSelf(gameobj);
	auto _2 = ctx->change(ctx->orderGiver, giver);
	ServerGameObject *target = this->orderTarget ? this->orderTarget->getFirst(ctx) : nullptr;
	gameobj->orderConfig.assignOrder(this->orderToAssign, this->orderAssignmentMode, target);
}
