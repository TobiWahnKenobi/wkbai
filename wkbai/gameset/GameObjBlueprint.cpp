// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "GameObjBlueprint.h"
#include "gameset.h"
#include "values.h"
#include "../tags.h"
#include <string>
#include "../file.h"
#include "../SwimAnim.h"
#include "../settings.h"
#include <nlohmann/json.hpp>
#include "finder.h"
#include "../common.h"

void GameObjBlueprint::loadAnimations(GameObjBlueprint::BPAppearance &ap, const std::string &dir, bool overrideAnims) {
	//printf("Loading anims from %s\n", dir.c_str());
	std::vector<std::string> gsl;
	ListFiles(dir.c_str(), &gsl);
	std::set<int> alreadyOverridenAnims;
	for (const std::string &fn : gsl) {
		size_t pp = fn.find('.');
		std::string name = fn.substr(0, pp);
		std::string ext = fn.substr(pp + 1);
		if (!StrCICompare(ext, "mesh3") || !StrCICompare(ext, "anim3")) {
			int pn = name.find_first_of("0123456789");
			std::string ats = name.substr(0, pn);
			//std::string num = name.substr(pn);
			//printf("? %s\n", ats.c_str());
			int animTag = this->gameSet->animations.names.getIndex(ats);
			if (animTag != -1) {
				// (a real animation takes the place of one made in code: the Scout's own SWIM1, a
				// mod's or an HD model's)
				auto made = ap.animations.find(animTag);
				if (made != ap.animations.end() && !made->second.empty()) {
					auto* am = dynamic_cast<AnimatedModel*>(made->second.front());
					if (am && am->generator)
						made->second.clear();
				}
				if(overrideAnims)
					if (!alreadyOverridenAnims.count(animTag)) {
						alreadyOverridenAnims.insert(animTag);
						ap.animations[animTag].clear();
					}
				//printf("Found %s\n", fn.c_str());
				ap.animations[animTag].push_back(this->gameSet->modelCache.getModel(dir + fn));
			}
		}
		//printf("%s %s\n", ext.c_str(), name.c_str());
	}
	// Ensure first variant of animation is an anim3 (prob bad trick, fixes birds having static mesh as first variant)
	for (auto &anim : ap.animations) {
		for (auto &mod : anim.second) {
			if (dynamic_cast<AnimatedModel*>(mod)) {
				std::swap(anim.second.front(), mod);
				break;
			}
		}
	}
	addMadeSwim(ap);
}

// wkbai: a character with a walk but no swim of its own gets one made from its walk (SwimAnim.h),
// made when first drawn; the river currents play it (ServerEnvironment). Made again from the walk
// an override brings; a real SWIM file found later (another LOAD_ANIMATIONS_FROM, a mod) takes
// its place (loadAnimations).
void GameObjBlueprint::addMadeSwim(BPAppearance& ap)
{
	// ("madeSwimAnimations": false: none made, the walk slowed down as before)
	static const bool on = g_settings.value<bool>("madeSwimAnimations", true);
	if (bpClass != Tags::GAMEOBJCLASS_CHARACTER || !on || !SwimsByName(name))
		return;
	const int swimTag = gameSet->animations.names.getIndex("Swim");
	const int moveTag = gameSet->animations.names.getIndex("Move");
	if (swimTag < 0 || moveTag < 0)
		return;
	auto swim = ap.animations.find(swimTag);
	if (swim != ap.animations.end() && !swim->second.empty()) {
		auto* am = dynamic_cast<AnimatedModel*>(swim->second.front());
		if (!am || !am->generator)
			return; // (its own)
	}
	auto move = ap.animations.find(moveTag);
	AnimatedModel* walk = move != ap.animations.end() && !move->second.empty() ? dynamic_cast<AnimatedModel*>(move->second.front()) : nullptr;
	if (!walk) {
		if (swim != ap.animations.end())
			ap.animations.erase(swim);
		return;
	}
	const std::string& file = walk->fileName;
	const size_t slash = file.find_last_of("\\/");
	const std::string folder = slash == std::string::npos ? std::string() : file.substr(0, slash + 1);
	const SwimStyle style = SwimStyleForFolder(folder);
	AnimatedModel* made = gameSet->modelCache.getGeneratedAnim(file + "*swim", walk, [walk, style](Anim& out) {
		if (!MakeSwimAnim(walk->getAnim(), style, out))
			out = walk->getAnim(); // (a walk it can't use: the walk itself)
	});
	ap.animations[swimTag] = { made };
}

void GameObjBlueprint::init(int i_bpClass, int i_bpId, const std::string &i_name, GameSet *i_gameSet) {
	bpClass = i_bpClass; bpId = i_bpId; name = i_name; gameSet = i_gameSet;
	displayOnMinimap = (bpClass == Tags::GAMEOBJCLASS_CHARACTER || bpClass == Tags::GAMEOBJCLASS_BUILDING);
	// what WKB.exe's blueprints start with, read in the running game (docs/re/missiles-removal-siege-carts.md A):
	// missiles pass through the characters of the firer's side and its allies, and through every prop
	ignoreFriendlyMissileCollision = bpClass == Tags::GAMEOBJCLASS_CHARACTER;
	ignoreAllMissileCollision = bpClass == Tags::GAMEOBJCLASS_PROP;
}

void GameObjBlueprint::parse(GSFileParser & gsf, const std::string &directory, bool isExtension) {
	//printf("Parsing blueprint \"%s\"\n", this->name.c_str());
	// TODO: read model path
	modelPath = gsf.nextString(true);
	gsf.advanceLine();
	std::string endtag("END_");
	endtag += Tags::GAMEOBJCLASS_tagDict.getStringFromID(bpClass);
	if (isExtension)
		endtag += "_EXTENSION";
	while (!gsf.eof)
	{
		// nextTag skips /* ... */ as the original does: multi-player extensions.cpp has its
		// gatehouses' STARTS_WITH_ITEM "Can Build ... Gatehouse" 1 commented out that way, read
		// they unlocked the Gatehouse Battlements before the walls' research
		std::string strtag = gsf.nextTag();
		int tag = Tags::CBLUEPRINT_tagDict.getTagID(strtag.c_str());
		if (strtag == endtag)
			break;
		// keywords WKB.exe reads that aren't in the tag list (docs/re/combat.md)
		if (strtag == "DAMAGE_SHARE_PERCENTAGE") {
			damageSharePercentage = gsf.nextFloat();
			gsf.advanceLine();
			continue;
		}
		if (strtag == "NUMBER_OF_DAMAGE_SHARERS") {
			damageSharers = gsf.nextInt();
			gsf.advanceLine();
			continue;
		}
		if (strtag == "IGNORE_ALL_MISSILE_COLLISION") {
			ignoreAllMissileCollision = true;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "IGNORE_FRIENDLY_MISSILE_COLLISION") {
			ignoreFriendlyMissileCollision = true;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "STRIKE_FLOOR_SPECIAL_EFFECT") {
			strikeFloorEffect = gameSet->specialEffectTags.readIndex(gsf);
			gsf.advanceLine();
			continue;
		}
		if (strtag == "DEFAULT_ATTACK_COMMAND" || strtag == "FORMATION_ATTACK_COMMAND") {
			const int cmd = gameSet->commands.names.getIndex(gsf.nextString(true));
			(strtag == "DEFAULT_ATTACK_COMMAND" ? defaultAttackCommand : formationAttackCommand) = cmd;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "MAX_GRADIENT") {
			maxGradient = std::clamp(gsf.nextFloat(), 0.0f, 90.0f);
			hasMaxGradient = true;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "IDEAL_TURN_RADIUS" || strtag == "MINIMUM_TURN_RADIUS" || strtag == "PREFERRED_SPACING") {
			const float v = std::max(0.0f, gsf.nextFloat());
			(strtag[0] == 'I' ? idealTurnRadius : strtag[0] == 'M' ? minTurnRadius : preferredSpacing) = v;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "PERPENDICULAR_TO_LANDSCAPE") {
			perpendicularToLandscape = true;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "TRIGGER_SOUND_FROM_ANIMATION") {
			const int anim = gameSet->animations.names.getIndex(gsf.nextString(true));
			if (anim >= 0)
				soundFromAnimations.push_back(anim);
			gsf.advanceLine();
			continue;
		}
		if (strtag == "WHEEL_ON_FACING") {
			wheelOnFacing = gsf.nextInt() != 0;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "CREATE_INTENSITY_MAP") {
			createsIntensityMaps.push_back(gsf.nextString(true));
			gsf.advanceLine();
			continue;
		}
		if (strtag == "START_APPLY_MY_PLAYERS_INTENSITY_MAP_TO_PATHFINDING" || strtag == "APPLY_INTERMITTANT_MY_PLAYERS_INTENSITY_MAP_TO_PATHFINDING") {
			(strtag[0] == 'S' ? appliesIntensityMaps : intermittentIntensityMaps).push_back(gsf.nextString(true));
			gsf.advanceLine();
			continue;
		}
		if (strtag == "APPLY_INTENSITY_MAP_TO_PATHFINDING") {
			if (gsf.nextString(true) == "Threat")
				avoidsThreat = true;
			gsf.advanceLine();
			continue;
		}
		if (strtag == "UPDATE_INTENSITY_MAP") {
			const std::string map = gsf.nextString(true), when = gsf.nextString();
			if (when == "ON_SIGHTING") {
				IntensityWriter w;
				w.map = map;
				w.radius = ReadValueDeterminer(gsf, *gameSet);
				w.strength = ReadValueDeterminer(gsf, *gameSet);
				if (w.radius && w.strength)
					intensityWriters.push_back(w);
			}
			else if (map == "Threat" && when == "ON_TILE_CHANGE") {
				std::unique_ptr<ValueDeterminer> radius(ReadValueDeterminer(gsf, *gameSet));
				std::unique_ptr<ValueDeterminer> strength(ReadValueDeterminer(gsf, *gameSet));
				// (constants in the shipped game set: radius 0, strength 5)
				if (radius && strength) {
					writesThreat = true;
					threatRadius = radius->eval(nullptr);
					threatStrength = strength->eval(nullptr);
				}
			}
			gsf.advanceLine();
			continue;
		}
		if (strtag == "BOUNDING_VOLUME") {
			if (gsf.nextString() == "SPHERE")
				boundingRadius = gsf.nextFloat();
			gsf.advanceLine();
			continue;
		}
		if (strtag == "CAN_BE_BUILT_UPON") {
			canBeBuiltUpon = gsf.nextInt() != 0;
			gsf.advanceLine();
			continue;
		}
		// MAP_CHAT_MESSAGE "<chat personality>" "<chat display>" <Language.txt key>: the texts an AI
		// General's SEND_CHAT_MESSAGE picks from (AI_Personalities.gsf, 4 to 10 per display)
		if (strtag == "MAP_CHAT_MESSAGE") {
			std::string personality = gsf.nextString(true);
			std::string display = gsf.nextString(true);
			ChatMessage msg;
			msg.key = gsf.nextString(true);
			// the values up to the end of the line (or a // comment)
			for (;;) {
				const char* c = gsf.cursor;
				while (*c == ' ' || *c == '\t')
					c++;
				if (*c == 0 || *c == '\n' || *c == '\r' || (c[0] == '/' && c[1] == '/'))
					break;
				ValueDeterminer* vd = ReadValueDeterminer(gsf, *gameSet);
				if (!vd)
					break;
				msg.values.emplace_back(vd);
			}
			if (!msg.key.empty())
				chatMessages[personality][display].push_back(std::move(msg));
			gsf.advanceLine();
			continue;
		}
		switch (tag) {
		case Tags::CBLUEPRINT_ITEM:
		case Tags::CBLUEPRINT_STARTS_WITH_ITEM: {
			int x = gameSet->items.readIndex(gsf);
			this->startItemValues[x] = gsf.nextFloat();
			break;
		}
		case Tags::CBLUEPRINT_BLUEPRINT_TOOLTIP:
			tooltip = gsf.nextString(true);
			break;
		case Tags::CBLUEPRINT_PHYSICAL_SUBTYPE: {
			std::string sts = gsf.nextString(true);
			subtypeNames.insertString(sts);
			PhysicalSubtype &ps = this->subtypes[subtypeNames.getIndex(sts)];
			ps.dir = gsf.nextString(true);
			if(!ps.dir.empty())
				if (ps.dir.back() != '\\')
					ps.dir += '\\';
			gsf.advanceLine();
			while (!gsf.eof) {
				std::string apphead = gsf.nextTag();
				if (apphead == "END_PHYSICAL_SUBTYPE")
					break;
				else if (apphead == "APPEARANCE") {
					std::string appstr = gsf.nextString(true);
					int appid = gameSet->appearances.names.getIndex(appstr);
					gsf.advanceLine();
					BPAppearance &ap = ps.appearances[appid];
					while (!gsf.eof) {
						std::string ldfstr = gsf.nextTag();
						if (ldfstr == "END_APPEARANCE")
							break;
						else if (ldfstr == "LOAD_ANIMATIONS_FROM") {
							ap.dir = gsf.nextString(true);
							bool over = gsf.nextString() == "OVERRIDE";
							loadAnimations(ap, directory + modelPath + ps.dir + ap.dir, over);
						}
						gsf.advanceLine();
					}
				}
				else if (apphead == "MAP_SOUND_TAG") {
					int st = gameSet->soundTags.readIndex(gsf);
					int unk1 = gsf.nextInt();
					const bool far = gsf.nextString() == "FAR";
					ps.soundMap[st].push_back(gsf.nextString(true));
					ps.soundMap[st].back().far = far;
				}
				else if (apphead == "MAP_SOUND_TAG_TO") {
					int st = gameSet->soundTags.readIndex(gsf);
					int unk1 = gsf.nextInt();
					const bool far = gsf.nextString() == "FAR";
					ps.soundMap[st].push_back(gameSet->sounds.readIndex(gsf));
					ps.soundMap[st].back().far = far;
				}
				gsf.advanceLine();
			}
			// If there is no appearance, make a default one
			if (ps.appearances.empty()) {
				loadAnimations(ps.appearances[0], directory + modelPath + ps.dir);
			}
			break;
		}
		case Tags::CBLUEPRINT_OFFERS_COMMAND: {
			int x = gameSet->commands.readIndex(gsf);
			if(x != -1) // TODO: WARNING
				offeredCommands.push_back(&gameSet->commands[x]);
			break;
		}
		case Tags::CBLUEPRINT_INTRINSIC_REACTION: {
			if (Reaction* react = gameSet->reactions.readPtr(gsf)) // TODO: WARNING
				intrinsicReactions.push_back(react);
			break;
		}
		case Tags::CBLUEPRINT_MAP_TYPE_TAG: {
			int tag = gameSet->typeTags.readIndex(gsf);
			mappedTypeTags[tag] = gameSet->readObjBlueprintPtr(gsf);
			break;
		}
		case Tags::CBLUEPRINT_REPRESENT_AS: {
			representAs = gameSet->modelCache.getModel("Warrior Kings Game Set\\" + gsf.nextString(true));
			break;
		}
		case Tags::CBLUEPRINT_INTERPRET_VALUE_TAG_AS: {
			int vt = gameSet->valueTags.readIndex(gsf);
			mappedValueTags[vt] = ReadValueDeterminer(gsf, *gameSet);
			break;
		}
		case Tags::CBLUEPRINT_MISSILE_SPEED: {
			missileSpeed = ReadValueDeterminer(gsf, *gameSet);
			break;
		}
		case Tags::CBLUEPRINT_MAP_SOUND_TAG: {
			int st = gameSet->soundTags.readIndex(gsf);
			int unk1 = gsf.nextInt();
			//assert(unk1 == 1);
			const bool far = gsf.nextString() == "FAR";
			soundMap[st].push_back(gsf.nextString(true));
			soundMap[st].back().far = far;
			break;
		}
		case Tags::CBLUEPRINT_MAP_SOUND_TAG_TO: {
			int st = gameSet->soundTags.readIndex(gsf);
			int unk1 = gsf.nextInt();
			const bool far = gsf.nextString() == "FAR";
			soundMap[st].push_back(gameSet->sounds.readIndex(gsf));
			soundMap[st].back().far = far;
			break;
		}
		case Tags::CBLUEPRINT_MAP_MUSIC_TAG: {
			int mt = gameSet->musicTags.readIndex(gsf);
			musicMap[mt].push_back(gsf.nextString(true));
			break;
		}
		case Tags::CBLUEPRINT_GENERATE_SIGHT_RANGE_EVENTS: {
			generateSightRangeEvents = true; break;
		}
		case Tags::CBLUEPRINT_RECEIVE_SIGHT_RANGE_EVENTS: {
			receiveSightRangeEvents = true; break;
		}
		case Tags::CBLUEPRINT_SHOULD_PROCESS_SIGHT_RANGE: {
			shouldProcessSightRange = ReadValueDeterminer(gsf, *gameSet); break;
		}
		case Tags::CBLUEPRINT_SIGHT_RANGE_EQUATION: {
			sightRangeEquation = gameSet->equations.readIndex(gsf); break;
		}
		case Tags::CBLUEPRINT_STRIKE_FLOOR_SOUND: {
			strikeFloorSound = gameSet->soundTags.readIndex(gsf); break;
		}
		case Tags::CBLUEPRINT_STRIKE_WATER_SOUND: {
			strikeWaterSound = gameSet->soundTags.readIndex(gsf); break;
		}
		case Tags::CBLUEPRINT_DO_NOT_COLLIDE_WITH: {
			doNotCollideWith = ReadValueDeterminer(gsf, *gameSet); break;
		}
		case Tags::CBLUEPRINT_MAP_SPECIAL_EFFECT_TAG: {
			int tag = gameSet->specialEffectTags.readIndex(gsf);
			specialEffectMap[tag].push_back(gameSet->modelCache.getModel("Warrior Kings Game Set\\" + gsf.nextString(true)));
			break;
		}
		case Tags::CBLUEPRINT_CAN_SPAWN: {
			auto name = gsf.nextString(true);
			int x = gameSet->commands.names.getIndex("Spawn " + name);
			if (x != -1)
				offeredCommands.push_back(&gameSet->commands[x]);
			break;
		}
		case Tags::CBLUEPRINT_INHERITS_FROM: {
			GameObjBlueprint* base = gameSet->objBlueprints[bpClass].readPtr(gsf);
			auto backup_bpId = bpId;
			auto backup_name = name;
			*this = *base;
			bpId = backup_bpId;
			name = backup_name;
			break;
		}
		case Tags::CBLUEPRINT_USE_FOOTPRINT: {
			footprint = gameSet->footprints.readPtr(gsf);
			break;
		}
		case Tags::CBLUEPRINT_SCALE_APPEARANCE: {
			for (auto& f : scaleAppearance)
				f = gsf.nextFloat();
			break;
		}
		case Tags::CBLUEPRINT_VARY_X_SCALE: {
			minScaleVary.x = gsf.nextFloat();
			maxScaleVary.x = gsf.nextFloat();
			break;
		}
		case Tags::CBLUEPRINT_VARY_Y_SCALE: {
			minScaleVary.y = gsf.nextFloat();
			maxScaleVary.y = gsf.nextFloat();
			break;
		}
		case Tags::CBLUEPRINT_VARY_Z_SCALE: {
			minScaleVary.z = gsf.nextFloat();
			maxScaleVary.z = gsf.nextFloat();
			break;
		}
		case Tags::CBLUEPRINT_FLOATS_ON_WATER: {
			floatsOnWater = true;
			break;
		}
		case Tags::CBLUEPRINT_REMOVE_WHEN_NOT_REFERENCED: {
			removeWhenNotReferenced = true;
			break;
		}
		case Tags::CBLUEPRINT_MOVEMENT_SPEED_EQUATION: {
			movementSpeedEquation = gameSet->equations.readIndex(gsf);
			break;
		}
		case Tags::CBLUEPRINT_MOVEMENT_BAND: {
			movementBands.emplace_back();
			MovementBand& mb = movementBands.back();
			gsf.advanceLine();
			while (!gsf.eof) {
				auto btag = gsf.nextTag();
				if (btag == "NATURAL_MOVEMENT_SPEED")
					mb.naturalMovementSpeed = gsf.nextFloat();
				else if (btag == "PLAY_ANIMATION") {
					auto btype = gsf.nextString();
					if (btype == "TAG") {
						mb.defaultAnim = gameSet->animations.readIndex(gsf);
					}
					else if (btype == "FROM_SELECTION") {
						gsf.advanceLine();
						while (!gsf.eof) {
							auto stag = gsf.nextTag();
							if (stag == "ON_EQUATION_SUCCESS") {
								int eq = gameSet->equations.readIndex(gsf);
								int anim = gameSet->animations.readIndex(gsf);
								mb.onEquAnims.emplace_back(eq, anim);
							}
							else if (stag == "DEFAULT_ANIMATION") {
								mb.defaultAnim = gameSet->animations.readIndex(gsf);
							}
							else if (stag == "END_PLAY_ANIMATION")
								break;
							gsf.advanceLine();
						}
					}
				}
				else if (btag == "END_MOVEMENT_BAND")
					break;
				gsf.advanceLine();
			}
			break;
		}
		case Tags::CBLUEPRINT_CAN_BUILD: {
			auto name = gsf.nextString(true);
			int x = gameSet->commands.names.getIndex("Build " + name);
			if (x != -1)
				offeredCommands.push_back(&gameSet->commands[x]);
			break;
		}
		case Tags::CBLUEPRINT_BUILDING_TYPE: {
			buildingType = Tags::BUILDINGTYPE_tagDict.getTagID(gsf.nextString(false).c_str());
			break;
		}
		case Tags::CBLUEPRINT_OBJECT_IS_RENDERABLE: {
			objectIsRenderable = gsf.nextInt() != 0;
			break;
		}
		case Tags::CBLUEPRINT_OBJECT_IS_SELECTABLE: {
			objectIsSelectable = gsf.nextInt() != 0;
			break;
		}
		case Tags::CBLUEPRINT_OBJECT_IS_TARGETABLE: {
			objectIsTargetable = gsf.nextInt() != 0;
			break;
		}
		case Tags::CBLUEPRINT_HAS_DYNAMIC_SHADOW: {
			hasDynamicShadow = gsf.nextInt() != 0;
			break;
		}
		case Tags::CBLUEPRINT_HAS_STATIC_SHADOW: {
			hasStaticShadow = gsf.nextInt() != 0;
			break;
		}
		case Tags::CBLUEPRINT_SHEAR_MODEL: {
			shearModel = true;
			break;
		}
		case Tags::CBLUEPRINT_CREATE_GATEHOUSE_WHEN_AUTOWALLING: {
			createGatehouseWhenAutowalling = true;
			break;
		}
		}
		if (strtag == "AI__SPAWN_LOCATION_SELECTOR") {
			aiSpawnLocationSelector = ReadFinder(gsf, *gameSet);
		}
		else if (strtag == "DISPLAY_SPRITE_WHEN_SELECTED" || strtag == "DISPLAY_SPRITE_WHEN_STAMPING_DOWN") {
			RangeSprite sprite;
			sprite.texture = "Warrior Kings Game Set\\Textures\\" + gsf.nextString(true);
			sprite.radius = ReadValueDeterminer(gsf, *gameSet);
			(strtag == "DISPLAY_SPRITE_WHEN_SELECTED" ? spritesWhenSelected : spritesWhenStampingDown).push_back(std::move(sprite));
		}
		else if (strtag == "DISPLAY_SPRITE_WHEN_SELECTED_FOR") {
			spritesWhenSelectedFor.push_back(ReadFinder(gsf, *gameSet));
		}
		else if (strtag == "FORMATION_SEPERATION_X") {
			formationSeparationX = gsf.nextFloat();
		}
		else if (strtag == "FORMATION_SEPERATION_Y") {
			formationSeparationY = gsf.nextFloat();
		}
		else if (strtag == "SPATIAL_INACCURACY") {
			spatialInaccuracy = ReadValueDeterminer(gsf, *gameSet);
		}
		else if (strtag == "LEAD_ACCURACY") {
			leadAccuracy = ReadValueDeterminer(gsf, *gameSet);
		}
		else if (strtag == "APPLY_INACCURACY_TO_BUILDING_TARGETS") {
			inaccuracyOnBuildings = true;
		}
		else if (strtag == "HEIGHT_SHOULD_NOT_AFFECT_SIGHT_RANGE") {
			heightAffectsSight = false;
		}
		else if (strtag == "USE_PASSABILITY_FIELDS") {
			passabilityFieldsName = gsf.nextString(true);
		}
		else if (strtag == "CAN_TRAVERSE") {
			canTraverseNames.push_back(gsf.nextString(true));
		}
		else if (strtag == "DISPLAY_ON_MINIMAP") {
			displayOnMinimap = gsf.nextInt() != 0;
		}
		else if (strtag == "DISPLAY_CATEGORY") {
			displayCategory = gsf.nextString();
		}
		else if (strtag == "MINIMAP_DISPLAY_CATEGORY") {
			const std::string category = gsf.nextString();
			if (category == "MILITARY") minimapCategories |= MINIMAP_MILITARY;
			else if (category == "ECONOMIC") minimapCategories |= MINIMAP_ECONOMIC;
			else if (category == "RESOURCE") minimapCategories |= MINIMAP_RESOURCE;
		}
		gsf.advanceLine();
	}
	// If there are no subtypes, make a Default subtype with one Default appearance
	if(!isExtension && this->subtypes.empty()) {
		this->subtypeNames.insertString("Default");
		loadAnimations(this->subtypes[0].appearances[0], directory + modelPath);
	}
}

std::string GameObjBlueprint::getFullName() const {
	return std::string(Tags::GAMEOBJCLASS_tagDict.getStringFromID(bpClass)) + " \"" + name + "\"";
}

std::tuple<std::string, float, float> GameObjBlueprint::getSound(int sndTag, int subtype, float listenerDistance) const
{
	const std::vector<GameObjBlueprint::SoundRef>* sndVars = nullptr;
	auto it = soundMap.find(sndTag);
	if (it != soundMap.end()) {
		sndVars = &it->second;
	}
	else {
		auto& pssm = subtypes.at(subtype).soundMap;
		it = pssm.find(sndTag);
		if (it != pssm.end())
			sndVars = &it->second;
	}
	if (!sndVars) {
		it = gameSet->globalSoundMap.find(sndTag);
		if (it != gameSet->globalSoundMap.end())
			sndVars = &it->second;
	}
	if (sndVars) {
		const std::string* path = nullptr;
		float refDist = 30.0f; float maxDist = 300.0f;
		// the NEAR or FAR list by the listener's distance (either when the other is empty)
		std::vector<const GameObjBlueprint::SoundRef*> pick;
		const bool wantFar = listenerDistance > 60.0f;
		for (const auto& r : *sndVars)
			if (r.far == wantFar)
				pick.push_back(&r);
		if (pick.empty())
			for (const auto& r : *sndVars)
				pick.push_back(&r);
		const GameObjBlueprint::SoundRef& sndref = *pick[rand() % pick.size()];
		if (sndref.soundBlueprint != -1) {
			GSSound& snd = gameSet->sounds[sndref.soundBlueprint];
			refDist = snd.gradientStartDist;
			// (MUTE_DIST unused, as in WKB.exe: its DirectSound maximum is FLT_MAX, the sound fades
			// as refDist / d; wkbai stops at 300 m, a tenth of the volume)
			//maxDist = snd.muteDist;
			if (snd.files.size() > 0)
				path = &snd.files[rand() % snd.files.size()];
		}
		else if (!sndref.filePath.empty()) {
			path = &sndref.filePath;
		}
		if (path)
			return { *path, refDist, maxDist };
	}
	return {};
}

const GameObjBlueprint::BPAppearance* GameObjBlueprint::getAppearance(int subtype, int appear) const
{
	const auto itSubtype = subtypes.find(subtype);
	if (itSubtype == subtypes.end())
		return nullptr;
	const auto itAppear = itSubtype->second.appearances.find(appear);
	if (itAppear == itSubtype->second.appearances.end())
		return nullptr;
	return &itAppear->second;
}

Model* GameObjBlueprint::getModel(int subtype, int appearance, int animationIndex, int animationVariant) const
{
	const auto* appear = getAppearance(subtype, appearance);
	if (!appear) {
		return nullptr;
	}

	const auto& ap = *appear;
	auto it = ap.animations.find(animationIndex);
	if (it == ap.animations.end())
		it = ap.animations.find(0);
	if (it != ap.animations.end()) {
		const auto& anim = it->second;
		if (!anim.empty()) // (a variant beyond the list: the last, e.g. from a save)
			return anim[std::clamp(animationVariant, 0, (int)anim.size() - 1)];
	}
	return nullptr;
}

Model* GameObjBlueprint::getSpecialEffect(int sfxTag) const
{
	auto it = specialEffectMap.find(sfxTag);
	const std::vector<Model*>* vec;
	if (it == specialEffectMap.end())
		vec = &gameSet->specialEffectTags[sfxTag];
	else
		vec = &it->second;
	if (!vec->empty()) {
		return (*vec)[rand() % vec->size()];
	}
	return nullptr;
}

const std::vector<bool>* GameObjBlueprint::getPassableTerrains() const
{
	if (!passableTerrainsResolved) {
		passableTerrainsResolved = true;
		if (!canTraverseNames.empty()) {
			traverseMask.assign(gameSet->terrains.size(), false);
			for (const std::string& name : canTraverseNames) {
				const int t = gameSet->terrains.names.getIndex(name);
				if (t >= 0)
					traverseMask[t] = true;
			}
			passableTerrains = &traverseMask;
		}
		else {
			auto it = gameSet->passabilityFields.find(passabilityFieldsName);
			if (!passabilityFieldsName.empty() && it != gameSet->passabilityFields.end())
				passableTerrains = &it->second;
		}
	}
	return passableTerrains;
}

bool GameObjBlueprint::wades() const
{
	for (const std::string& name : canTraverseNames)
		if (name == "Water")
			return true;
	return false;
}

bool GameObjBlueprint::canWalkOnWater() const { return floatsOnWater || bpClass != Tags::GAMEOBJCLASS_CHARACTER; }

float GameObjBlueprint::getStartingItemValue(int itemIndex) const
{
	auto it = startItemValues.find(itemIndex);
	if (it == startItemValues.end()) {
		return 0.0f;
	}
	return it->second;
}

int GameObjBlueprint::getStartingFlags() const
{
	int flags = 0;
	if (objectIsRenderable)
		flags |= CommonGameObject::fRenderable;
	if (objectIsSelectable)
		flags |= CommonGameObject::fSelectable;
	if (objectIsTargetable)
		flags |= CommonGameObject::fTargetable;
	return flags;
}
