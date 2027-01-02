// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <map>
#include <set>
#include <memory>
#include <string>
#include "../util/IndexedStringList.h"
#include "../tags.h"
#include "GameObjBlueprint.h"
#include "values.h"
#include "actions.h"
#include "../util/DynArray.h"
#include "command.h"
#include "../Model.h"
#include "OrderBlueprint.h"
#include "../util/StriCompare.h"
#include "reaction.h"
#include "ObjectCreation.h"
#include "condition.h"
#include "GameTextWindow.h"
#include "Package.h"
#include "3DClip.h"
#include "cameraPath.h"
#include "Sound.h"
#include "Footprint.h"
#include "GSTerrain.h"
#include "Plan.h"
#include "ArmyCreationSchedule.h"
#include "WorkOrder.h"
#include "Commission.h"

struct GameObjBlueprint;

template<typename T> struct GSBlueprintList {
	IndexedStringList names;
	DynArray<T> blueprints;
	T & operator[](size_t index) { return blueprints[index]; }
	const T & operator[](size_t index) const { return blueprints[index]; }
	size_t size() const { return names.size(); }
	void pass() { blueprints.resize(names.size()); }
	int readIndex(GSFileParser& gsf) const {
		auto str = gsf.nextString(true);
		auto x = names.getIndex(str);
		if (x == -1)
			printf("WARNING: Name \"%s\" not found at %s!\n", str.c_str(), gsf.locate().c_str());
		return x;
	}
	T & readRef(GSFileParser &gsf) { return blueprints[readIndex(gsf)]; }
	const T & readRef(GSFileParser &gsf) const { return blueprints[readIndex(gsf)]; }
	T* readPtr(GSFileParser& gsf) { int x = readIndex(gsf); return (x != -1) ? &blueprints[x] : nullptr; }
	// (null for a name the game set doesn't have; it had been the address before the first one)
	const T * readPtr(GSFileParser &gsf) const { int x = readIndex(gsf); return (x != -1) ? &blueprints[x] : nullptr; }

	int getIndex(const T* ptr) const { return (int)(ptr - blueprints.data()); }
	const std::string& getString(int index) const { return names.getString(index); }
	const std::string& getString(const T* ptr) const { return getString(getIndex(ptr)); }

	T* getPointer(int index) { return (index >= 0 && index < size()) ? &blueprints[index] : nullptr; }
	const T* getPointer(int index) const { return (index >= 0 && index < size()) ? &blueprints[index] : nullptr; }
};

template<> struct GSBlueprintList<void> {
	IndexedStringList names;
	size_t size() const { return names.size(); }
	void pass() {}
	int readIndex(GSFileParser &gsf) const { return names.getIndex(gsf.nextString(true)); }
};

// Folders of game set files replaced by files given in memory: a multiplayer guest takes the
// host's AI Generals (its own would make the game sets differ). Folder
// ("Warrior Kings Game Set\\AI Generals") -> file name -> text.
extern std::map<std::string, std::map<std::string, std::string, StrCICompareClass>, StrCICompareClass> g_gameSetFolderOverrides;

struct GameSet
{
	// a number of its own for each game set loaded: a cache that keeps pointers into a game set
	// compares this, not the game set's address (the next game's game set can be made at the
	// address of the last one, and the cache then kept pointers to the old one's blueprints)
	static inline uint64_t nextSerial = 0;
	const uint64_t serial = ++nextSerial;
	GSBlueprintList<GameObjBlueprint> objBlueprints[Tags::GAMEOBJCLASS_COUNT];
	GSBlueprintList<int> items;
	GSBlueprintList<ValueDeterminer*> equations;
	GSBlueprintList<ActionSequence> actionSequences;
	GSBlueprintList<void> appearances;
	GSBlueprintList<Command> commands;
	GSBlueprintList<void> animations;
	GSBlueprintList<OrderBlueprint> orders;
	GSBlueprintList<TaskBlueprint> tasks;
	GSBlueprintList<OrderAssignmentBlueprint> orderAssignments;
	GSBlueprintList<void> aliases;
	GSBlueprintList<void> events;
	GSBlueprintList<Reaction> reactions;
	GSBlueprintList<PackageReceiptTrigger> prTriggers;
	GSBlueprintList<ObjectCreation> objectCreations;
	GSBlueprintList<ObjectFinder*> objectFinderDefinitions;
	GSBlueprintList<void> associations;
	GSBlueprintList<void> typeTags;
	GSBlueprintList<std::unique_ptr<ValueDeterminer>> valueTags;
	GSBlueprintList<void> diplomaticStatuses;
	GSBlueprintList<GSCondition> conditions;
	GSBlueprintList<GameTextWindow> gameTextWindows;
	GSBlueprintList<MissionObjectives> missionObjectives;
	GSBlueprintList<GSCompany> companies; // COMPANY (Valhalla's Army Enlistment)
	std::vector<int> tributeItems; // TRIBUTES: the items (resources) players can give each other
	GSBlueprintList<void> taskCategories;
	GSBlueprintList<void> orderCategories;
	GSBlueprintList<GSPackage> packages;
	GSBlueprintList<GS3DClip> clips;
	GSBlueprintList<CameraPath> cameraPaths;
	GSBlueprintList<void> soundTags;
	GSBlueprintList<GSSound> sounds;
	GSBlueprintList<void> musicTags;
	GSBlueprintList<std::vector<Model*>> specialEffectTags;
	GSBlueprintList<Footprint> footprints;
	GSBlueprintList<GSTerrain> terrains;
	GSBlueprintList<PlanNodeSequence> plans;
	GSBlueprintList<ArmyCreationSchedule> armyCreationSchedules;
	GSBlueprintList<WorkOrder> workOrders;
	GSBlueprintList<GSCommission> commissions;
	GSBlueprintList<GSCharacterLadder> characterLadders;

	std::map<std::string, float, StrCICompareClass> definedValues;
	int defaultDiplomaticStatus = 0;
	std::map<int, std::vector<GameObjBlueprint::SoundRef>> globalSoundMap;
	std::map<std::string, GSTerrain*> associatedTileTexGroups;
	// The terrain of a tile texture group, the generated transitions' ("GRASS1-GRASS3-GRASS4",
	// TransitionGen) too; nullptr: no terrain names it
	const GSTerrain* terrainOfTileGroup(const std::string& group) const;
	// PASSABILITY_FIELDS "<name>": per terrain (index in terrains), whether a unit using the
	// fields (USE_PASSABILITY_FIELDS) can stand on it. The game set's "Land Unit" leaves out water,
	// river beds, coastline and mountains.
	std::map<std::string, std::vector<bool>> passabilityFields;
	// TERRAIN_BLUEPRINT_LIST "<name>" (Footprints.cpp): per terrain, whether a footprint tile
	// using the list (USE_TERRAIN_BLUEPRINT_LIST) may be placed on it. "Can Support Buildings"
	// leaves out sand, water, shores, mountains and swamps; "Can Be Farmed On" takes only the
	// grasses and forest floors (no hills, rock or mud). Empty: a list never defined
	std::map<std::string, std::vector<bool>> terrainBlueprintLists;

	mutable ModelCache modelCache;

	enum {
		GSVERSION_UNKNOWN = 0,
		GSVERSION_WKONE = 1,
		GSVERSION_WKBATTLES = 2,
	};
	int version = 0;
	// a hash of every game set file as parseFile read it, in that order (Server::simFingerprint)
	uint64_t sourceHash = 0x9E3779B97F4A7C15ull;
	// the AI Generals' files as read (Warrior Kings Game Set\AI Generals\*.gsf: the AI General
	// Editor's, a host's): name -> text. A save game keeps them (its "generals" section), so that
	// the game goes on with the generals it started with, whatever the folder has by then
	std::map<std::string, std::string> aiGeneralFiles;

	IndexedStringList gsfFileList;
	// LINK_GAME_SET targets that don't exist ("<file> (linked from <file>)"), skipped while loading
	std::vector<std::string> missingLinkedFiles;

	void parseFile(const char *fn, int pass);
	// wkbai's game set patches (gameset.cpp), after the game set in that pass
	void parsePatches(int pass);
	void load(const char *fn);

	const GameObjBlueprint* findBlueprint(int cls, const std::string& name) const
	{
		int x = objBlueprints[cls].names.getIndex(name);
		if (x == -1) return nullptr;
		else return &objBlueprints[cls][x];
	}

	const GameObjBlueprint* getBlueprint(uint32_t fullId) const {
		const auto bpIndex = GameObjBlueprintIndex::fromFullId(fullId);
		return &objBlueprints[bpIndex.bpClass()][bpIndex.bpId()];
	}

	const GameObjBlueprint* readObjBlueprintPtr(GSFileParser& gsf) const;

	GameSet() {}
	GameSet(const char* fn, int ver) { version = ver; load(fn); }
};
