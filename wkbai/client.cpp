// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#define _USE_MATH_DEFINES
#include "AgentInput.h"
#include "BuildIdentity.h"
#include "client.h"
#include "RelayProtocol.h"
#include "matchmaking/Matchmaking.h"
#include <nlohmann/json.hpp>
#include "util/NetJson.h"
#include "util/LoadingProgress.h"
#include "WaterDesign.h"
#include <filesystem>
#include <fstream>
#include "file.h"
#include "server.h"
#include "network.h"
#include "gameset/gameset.h"
#include <cassert>
#include <algorithm>
#include "terrain.h"
#include "FogKinds.h"
#include "interface/ClientInterface.h"
#include "interface/FogOfWar.h"
#include <SDL3/SDL_timer.h>
#include "gameset/ScriptContext.h"
#include <cmath>
#include "SoundPlayer.h"
#include <tracy/Tracy.hpp>

// a text window's narration (ACTIVATION_SOUND) belongs to this owner: stopped when the page
// turns or the window closes, as WKB.exe's
static uint32_t GameTextWindowSoundOwner(int gtwIndex) { return 0xFFF00000u + (uint32_t)gtwIndex; }

Client * Client::instance = nullptr;

void Client::loadFromServerObject(Server & server)
{
}

int Client::ownOutcome() const
{
	const CommonGameObject* own = clientPlayer.get();
	if (!own)
		return 0;
	if (auto it = finishedPlayers.find(own->id); it != finishedPlayers.end())
		return it->second;
	return 0;
}

int Client::shelteredOf(const ClientGameObject* building) const
{
	if (!building)
		return 0;
	const auto it = sheltered.find(building->id);
	if (it == sheltered.end())
		return 0;
	const CommonGameObject* own = clientPlayer.get();
	if (own && building->getPlayer() != own)
		return 0;
	return it->second;
}

void Client::tick()
{
	// agent control: our server is told whether it is on, after the hello and when it changes
	// (a new connection is told again)
	if (serverLink) {
		if (serverLink != agentStateLink) {
			agentStateLink = serverLink;
			agentStateSent = -1;
		}
		const int on = AgentInput::Enabled() ? 1 : 0;
		if (on != agentStateSent) {
			NetPacketWriter packet(NETSRVMSG_AGENT_STATE);
			packet.writeUint8((uint8_t)on);
			serverLink->send(packet);
			agentStateSent = on;
		}
	}
	ZoneScoped;
	timeManager.tick();
	// the minimap alerts whose time is up
	if (!minimapAlerts.empty()) {
		const uint32_t now = (uint32_t)SDL_GetTicks();
		std::erase_if(minimapAlerts, [now](const MinimapAlert& a) { return now - a.start > (uint32_t)(a.seconds * 1000.0f); });
	}

	// the objects that move, fly, lie on the ground or sound from their animations (tickActive):
	// not every object of the level (with 20,000 trees on the Great Britain maps the walk was
	// a share of every frame)
	const auto stepObj = [this](ClientGameObject *obj) -> void {
		if (obj->movement.isMoving()) {
			Vector3 newPosition = obj->movement.getNewPosition(timeManager.currentTime);
			newPosition.y = terrain->getHeightEx(newPosition.x, newPosition.z, obj->blueprint->canWalkOnWater());
			obj->updatePosition(newPosition);
			Vector3 dir = obj->movement.getDirection();
			obj->orientation.y = atan2f(dir.x, -dir.z);
		}
		// laid on the ground (PERPENDICULAR_TO_LANDSCAPE): the slope over 4 m round it, every frame
		// (four heights; it follows walks, teleports and the ground's changes)
		if (obj->blueprint->perpendicularToLandscape && terrain) {
			const float x = obj->position.x, z = obj->position.z;
			const float dx = terrain->getHeight(x - 2.0f, z) - terrain->getHeight(x + 2.0f, z);
			const float dz = terrain->getHeight(x, z - 2.0f) - terrain->getHeight(x, z + 2.0f);
			const float len = std::sqrt(dx * dx + 16.0f + dz * dz);
			obj->groundUp = Vector3(dx / len, 4.0f / len, dz / len);
			obj->tilted = true;
		}
		// TS_ attachment points of the animations that sound (TRIGGER_SOUND_FROM_ANIMATION)
		if (!obj->blueprint->soundFromAnimations.empty() && timeManager.currentTime > timeManager.previousTime) {
			const auto& anims = obj->blueprint->soundFromAnimations;
			if (std::find(anims.begin(), anims.end(), obj->animationIndex) != anims.end())
				if (Model* model = obj->blueprint->getModel(obj->subtype, obj->appearance, obj->animationIndex, obj->animationVariant)) {
					const float prevT = std::max(0.0f, (float)timeManager.previousTime - obj->animStartTime) * obj->animSpeed;
					const float nextT = std::max(0.0f, (float)timeManager.currentTime - obj->animStartTime) * obj->animSpeed;
					const float duration = model->getDuration();
					if (!(obj->animClamped && prevT >= duration)) {
						const uint32_t prevMs = (uint32_t)(prevT * 1000.0f), nextMs = (uint32_t)(std::min(nextT, obj->animClamped ? duration * 0.999f : nextT) * 1000.0f);
						for (size_t i = 0; i < model->getNumAPs(); i++) {
							const std::string& tag = model->getAPInfo(i).tag;
							if (tag.size() <= 3 || _strnicmp(tag.c_str(), "TS_", 3) != 0)
								continue;
							const auto sw = model->hasAPFlagSwitched(i, prevMs, nextMs);
							if (!sw.first || !sw.second)
								continue;
							// the sound tag: the point's name after TS_ (its trailing digits too, if no tag has them)
							std::string name = tag.substr(3);
							int soundTag = gameSet->soundTags.names.getIndex(name);
							while (soundTag < 0 && !name.empty() && (std::isdigit((unsigned char)name.back()) || name.back() == '_')) {
								name.pop_back();
								soundTag = gameSet->soundTags.names.getIndex(name);
							}
							if (soundTag < 0)
								continue;
							std::string path; float refDist, maxDist;
							std::tie(path, refDist, maxDist) = obj->blueprint->getSound(soundTag, obj->subtype, (obj->position - camera.position).len3());
							if (!path.empty()) {
								SoundPlayer::getSoundPlayer()->soundOwner = obj->id;
								SoundPlayer::getSoundPlayer()->playSound3D("Warrior Kings Game Set\\Sounds\\" + path, obj->position, refDist, maxDist);
								SoundPlayer::getSoundPlayer()->soundOwner = 0;
							}
						}
					}
				}
		}
		if (obj->trajectory.isMoving()) {
			obj->updatePosition(obj->trajectory.getPosition(timeManager.currentTime));
			obj->orientation = obj->trajectory.getRotationAngles(timeManager.currentTime);
		}
	};
	if (getLevel()) {
		size_t kept = 0;
		for (size_t i = 0; i < tickActive.size(); i++) {
			const uint32_t id = tickActive[i];
			ClientGameObject* obj = findObject(id);
			bool keep = false;
			if (obj) {
				stepObj(obj);
				keep = obj->movement.isMoving() || obj->trajectory.isMoving() || needsTick(obj->blueprint);
			}
			if (keep)
				tickActive[kept++] = id;
			else
				tickActiveIds.erase(id);
		}
		tickActive.resize(kept);
	}

	// Camera paths
	auto resetCameraMode = [this](bool skipActions = false) {
		if (cameraCurrentPath && !skipActions) {
			sendCameraPathEnded(cameraPathIndex);
		}
		cameraMode = 0;
		cameraCurrentPath = nullptr;
	};
	// As WKB.exe's (0x606b40..0x608402): the positions on a Catmull-Rom curve through the inner
	// segments (with 4 nodes or more; the first and last segments straight), the view turned the
	// short way round between the nodes' pitch and yaw (no roll); the node's time from the one
	// before it (the first one's not counted); game time, or the real clock when the time was
	// locked as the path started (the campaign's intros); held on the last node at the end, or
	// looping from the first INTERPOLATE_TO
	if (cameraMode == 1) {
		const size_t n = cameraPathPos.size();
		float camTime = cameraRealClock ? (float)(SDL_GetTicks() - cameraStartTime) / 1000.0f : timeManager.currentTime - cameraStartGameTime;
		std::vector<float> at(n, 0.0f); // each node's time
		for (size_t k = 1; k < n; k++)
			at[k] = at[k - 1] + cameraPathDur[k];
		const float total = n ? at[n - 1] : 0.0f;
		if (cameraPathLoop && n >= 2 && camTime >= total) {
			const size_t from = std::min(cameraLoopFrom, n - 1);
			const float span = total - at[from];
			camTime = span > 0.0f ? at[from] + std::fmod(camTime - at[from], span) : total;
		}
		if (n < 2 || (!cameraPathLoop && camTime >= total)) {
			if (n)
				std::tie(camera.position, camera.orientation) = cameraPathPos.back();
			resetCameraMode();
		}
		else {
			size_t k = 1;
			while (k < n - 1 && camTime >= at[k])
				k++;
			const float seg = at[k] - at[k - 1];
			const float t = seg > 0.0f ? std::clamp((camTime - at[k - 1]) / seg, 0.0f, 1.0f) : 1.0f;
			const Vector3& p1 = cameraPathPos[k - 1].first;
			const Vector3& p2 = cameraPathPos[k].first;
			Vector3 pos = p1 + (p2 - p1) * t;
			if (n >= 4 && k >= 2 && k + 1 < n) {
				const Vector3& p0 = cameraPathPos[k - 2].first;
				const Vector3& p3 = cameraPathPos[k + 1].first;
				const float t2 = t * t, t3 = t2 * t;
				pos = (p1 * 2.0f + (p2 - p0) * t + (p0 * 2.0f - p1 * 5.0f + p2 * 4.0f - p3) * t2 + (p1 * 3.0f - p0 - p2 * 3.0f + p3) * t3) * 0.5f;
			}
			// the view: the two directions turned into each other along the great circle
			auto dirOf = [](const Vector3& o) { return Vector3(-std::sin(o.y) * std::cos(o.x), std::sin(o.x), std::cos(o.y) * std::cos(o.x)); };
			const Vector3 d0 = dirOf(cameraPathPos[k - 1].second), d1 = dirOf(cameraPathPos[k].second);
			const float cosA = std::clamp(d0.dot(d1), -1.0f, 1.0f);
			const float angle = std::acos(cosA);
			Vector3 d = angle < 1e-4f ? d0 + (d1 - d0) * t
				: (d0 * std::sin((1.0f - t) * angle) + d1 * std::sin(t * angle)) * (1.0f / std::sin(angle));
			d = d.normal();
			camera.position = pos;
			camera.orientation = Vector3(std::asin(std::clamp(d.y, -1.0f, 1.0f)), std::atan2(-d.x, d.z), 0.0f);
		}
	}

	// Sound & music
	SoundPlayer* soundPlayer = SoundPlayer::getSoundPlayer();
	soundPlayer->setListenerPosition(camera.position, camera.direction.normal());
	soundPlayer->update();
	if (isMusicPlaying) {
		if (!soundPlayer->isMusicPlaying()) {
			isMusicPlaying = false;
			NetPacketWriter msg{ NETSRVMSG_MUSIC_COMPLETED };
			serverLink->send(msg);
		}
	}

	// Special effects
	specialEffects.remove_if([this](SpecialEffect& sfx) {return timeManager.currentTime >= sfx.startTime + sfx.entity.model->getDuration(); });
	for (auto nextIt = loopingSpecialEffects.begin(); nextIt != loopingSpecialEffects.end();) {
		auto it = nextIt++;
		auto& lsfx = *it;
		if (!lsfx.first.first.get())
			loopingSpecialEffects.erase(it);
	}

	if (serverLink) {
		uint32_t pstime = SDL_GetTicks();
		if ((pstime - dbgLastMessageCountTime) >= 1000) {
			dbgLastMessageCountTime = pstime;
			dbgNumMessagesPerSec = dbgNumMessagesInCurrentSec;
			dbgNumMessagesInCurrentSec = 0;
		}
		dbgNumMessagesPerTick = 0;

		int pcnt = 1000000; //100;
		while (serverLink->available() && (pcnt--) && lockstepBegin.empty() && lockstepPrepare.empty()) {
			NetPacket packet = serverLink->receive();
			BinaryReader br(packet.data);
			uint8_t type = br.readUint8();
			// a lockstep game's start: this computer runs the game (QuickStartMenu); what comes
			// after it is for its server
			// the spectator relay: its challenge (the password's proof answers it), its welcome
			if (type == NETCLIMSG_RELAY) {
				const char kind = packet.data.size() > 1 ? packet.data[1] : 0;
				if (kind == 'c' && packet.data.size() >= 2 + Relay::NONCE_BYTES && !relayWelcomed && !relayAnswered) {
					relayAnswered = true;
					const std::string nonce = packet.data.substr(2, Relay::NONCE_BYTES);
					const std::string salt = Relay::FromHex(packet.data.c_str() + 2 + Relay::NONCE_BYTES);
					std::string proof(Relay::PROOF_BYTES, '\0');
					if (!salt.empty())
						proof = Relay::PasswordProof(Relay::PasswordVerifier(relayPassword, salt), nonce, relayGame);
					serverLink->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'p') + proof));
				}
				// the host's mods: those this computer lacks asked for, their files, then mounted
				// (QuickStartMenu: sessionModsReady)
				// (from the relay, of any shape: NetJson)
				else if (kind == 'l') try {
					const nlohmann::json list = NetJson::Parse(std::string_view(packet.data).substr(2));
					const nlohmann::json own = NetJson::Parse(ModManifest());
					nlohmann::json session, mods = nlohmann::json::array(), wanted = nlohmann::json::array();
					session["customOrder"] = NetJson::Flag(list, "customOrder");
					for (const auto& m : NetJson::Array(list, "list")) {
						// (each a folder looked through when they are mounted: a relay naming a million)
						if (mods.size() >= MAX_HOST_MODS) {
							printf("Client: the host's logic mods past %zu left out\n", MAX_HOST_MODS);
							break;
						}
						std::string local;
						for (const auto& o : NetJson::Array(own, "mods"))
							if (NetJson::Number(o, "files", 0, 0, INT32_MAX) > 0 && NetJson::Text(o, "logic") == NetJson::Text(m, "logic", "-"))
								local = NetJson::Text(o, "id");
						const int64_t index = NetJson::Number(m, "index", 0, 0, INT32_MAX);
						if (!local.empty())
							mods.push_back({ { "local", local } });
						else {
							mods.push_back({ { "sent", index }, { "name", HostLine(NetJson::Text(m, "name", "host mod"), 200) } });
							wanted.push_back(index);
						}
					}
					session["mods"] = mods;
					relayModSession = session.dump();
					std::error_code ec;
					std::filesystem::remove_all(g_userPath / "HostMods", ec);
					printf("Client: the host's %zu logic mods, %zu to fetch from the spectator relay\n", mods.size(), wanted.size());
					serverLink->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'M') + wanted.dump()));
				}
				catch (const nlohmann::json::exception& e) {
					printf("Client: the relay's list of the host's mods can't be read: %s\n", e.what());
				}
				else if (kind == 'f' && packet.data.size() > 14) {
					const size_t end = packet.data.find('\0', 14);
					if (end != std::string::npos)
						writeHostModFile(std::to_string(Relay::GetU32(packet.data, 2)), packet.data.substr(14, end - 14), Relay::GetU64(packet.data, 6),
							std::string_view(packet.data).substr(end + 1));
				}
				else if (kind == 'z') {
					sessionMods = relayModSession;
					sessionModsReady = true;
				}
				else if (kind == 'w') try {
					const nlohmann::json w = NetJson::Parse(std::string_view(packet.data).substr(2));
					relayWelcomed = true;
					relayDelay = (uint32_t)NetJson::Number(w, "delay", 0, 0, Server::MAX_SPECTATOR_DELAY);
					printf("Client: watching %s through the spectator relay, %u s late\n", relayGame.c_str(), relayDelay);
					// the game as its host lists it now
					const nlohmann::json& l = NetJson::Object(w, "listing");
					std::string what;
					if (!NetJson::Text(l, "name").empty())
						what = " " + HostLine(NetJson::Text(l, "name"), 100) + " (" + HostLine(NetJson::Text(l, "host", "?"), 100) + ", "
							+ HostLine(NetJson::Text(l, "map", "?"), 100) + ", "
							+ std::to_string(NetJson::Number(l, "players", 0, 0, 999)) + " players)";
					if (!what.empty())
						printf("Client: the relay's game:%s\n", what.c_str());
					addChat("Watching" + what + " through the spectator relay: the game is shown " + std::to_string(relayDelay) + " s late.");
				}
				catch (const nlohmann::json::exception& e) {
					relayWelcomed = true;
					printf("Client: the relay's welcome can't be read: %s\n", e.what());
				}
				continue;
			}
			if (type == NETCLIMSG_LOCKSTEP) {
				if (packet.data.size() > 2 && packet.data[1] == 'B')
					lockstepBegin = packet.data.substr(2);
				else if (packet.data.size() > 2 && packet.data[1] == 'P')
					lockstepPrepare = packet.data.substr(2);
				else if (packet.data.size() >= 2 && packet.data[1] == 'F')
					lockstepFile = packet.data.substr(2);
				continue;
			}
			// the spectator relay, which anyone may run: only what a relay sends (its lobby text,
			// a refusal, the AI General files, the map), not the host's game messages (an object
			// of a blueprint this computer lacks, a terrain file the relay names, ...); the game
			// itself comes in lockstep, to this computer's own server
			if (relayLink && serverLink == relayLink && type != NETCLIMSG_TEST && type != NETCLIMSG_JOIN_REFUSED && type != NETCLIMSG_GAME_SET_FILE
				&& type != NETCLIMSG_MAP_OFFER && type != NETCLIMSG_MAP_FILE)
				continue;
			++dbgNumMessagesPerTick;

			switch (type) {
			case NETCLIMSG_TEST: {
				// (a packet of NetPacketWriter's holds less: a changed host's or relay's line of
				// megabytes was kept and drawn whole)
				const std::string msg = HostLine(br.readStringZ(), 500);
				addChat(msg);
				if (chatLogged.take((uint32_t)SDL_GetTicks()))
					printf("Client chat: %s\n", msg.c_str()); // (the log: what this screen was told)
				else if (chatLogged.refused % 10000 == 1)
					printf("Client chat: more lines at once than the log takes (%llu left out)\n", (unsigned long long)chatLogged.refused);
				fflush(stdout);
				break;
			}
			case NETCLIMSG_GAME_SET:
			{
				std::string gsFileName = br.readStringZ();
				// a new game: nobody's game over yet
				finishedPlayers.clear();
				disguises.clear();
				fogReveals.clear();
				if (treeMemory)
					treeMemory->resetTrees();
				minimapAlerts.clear();
				warningPlaces.clear();
				gameInterfaceEnabled = true;
				objectiveMarkers.clear();
				warningCycle = 0;
				// a new game: no day and night or weather until the server says so
				environmentActive = false;
				environmentSkyKnown = false;
				environment = EnvironmentState();
				windActive = false;
				wind = WindState();
				nightSight = NightSight();
				unitInfo.clear();
				newHeroes.clear();
				chronicleIn.clear();
				chronicleParts.clear();
				heroThreshold = 0;
				int gsVersion = br.readUint8();
				if (localServer) {
					info("Client takes gameset from local server.\n");
					gameSet = Server::instance->gameSet;
				}
				else {
					info("Loading game set: %s\n", gsFileName.c_str());
					// a guest's load starts here (a host's before its server's thread)
					LoadingBegin();
					LoadingEnterStep(LOADING_GAME_SET);
					gameSet = std::make_shared<GameSet>(gsFileName.c_str(), gsVersion);
					LoadingEnterStep(LOADING_LEVEL);
				}
				break;
			}
			case NETCLIMSG_CONTROL_PLAYER: {
				const uint32_t playerId = br.readUint32();
				clientPlayer = playerId;
				awaitingSeat = false;
				printf("Client: controlling player %u\n", playerId);
				break;
			}
			case NETCLIMSG_OBJECT_CREATED: {
				uint32_t objid = br.readUint32();
				uint32_t bpid = br.readUint32();
				uint32_t subtype = br.readUint32();
				uint32_t appear = br.readUint32();
				const GameObjBlueprint *blueprint = gameSet->getBlueprint(bpid);
				info("Object %u of type %s is created.\n", objid, blueprint->getFullName().c_str());
				ClientGameObject *obj = createObject(blueprint, objid);
				obj->subtype = subtype;
				obj->appearance = appear;
				blueprint->clientChanges++; // (a group of its blueprint has one more)
				if (needsTick(blueprint))
					tickMark(obj);
				if (blueprint->bpClass == Tags::GAMEOBJCLASS_LEVEL)
					level = obj;
				// a tree that comes into being out of the player's sight: unknown to it until seen
				if (treeMemory)
					treeMemory->treeCreated(this, obj);
				break;
			}
			case NETCLIMSG_OBJECT_ITEM_SET: {
				uint32_t objid = br.readUint32();
				uint32_t index = br.readUint32();
				float value = br.readFloat();
				info("Object %u changed its item \"%s\" to the value %f.\n", objid, gameSet->items.names.getString(index).c_str(), value);
				auto* obj = findObject(objid);
				if (!obj) printf("CLI-WARN: Obj %i from message does not exist\n", objid);
				if (obj && treeMemory)
					treeMemory->beforeTreeChange(this, obj);
				if (obj) {
					obj->items[index] = value;
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_OBJECT_PARENT_SET: {
				uint32_t objid = br.readUint32();
				uint32_t parentid = br.readUint32();
				info("Object %u is parented to object %u.\n", objid, parentid);
				ClientGameObject *obj = findObject(objid), *newParent = findObject(parentid);
				if (obj->parent) {
					auto &vec = obj->parent->children[obj->blueprint];
					vec.erase(std::remove(vec.begin(), vec.end(), obj), vec.end()); // is order important?
				}
				obj->parent = newParent;
				obj->markForest();
				obj->blueprint->clientChanges++; // (out of one group, into another)
				if (newParent)
					newParent->children[obj->blueprint].push_back(obj);
				break;
			}
			case NETCLIMSG_TERRAIN_SET: {
				std::string mapfp = br.readStringZ();
				LoadingEnterStep(LOADING_TERRAIN);
				LoadingDetail("the map");
				terrain = new Terrain;
				terrain->readFromFile(mapfp.c_str());
				if (cliInterface)
					cliInterface->updateTerrain();
				auto area = this->terrain->getNumPlayableTiles();
				this->tiles = std::make_unique<Tile[]>(area.first * area.second);
				break;
			}
			case NETCLIMSG_TERRAIN_HEIGHTS: {
				const uint32_t count = br.readUint32();
				const float steps = br.readFloat();
				for (uint32_t k = 0; k < count; k++) {
					const uint32_t i = br.readUint32();
					// a local server's terrain is the client's own only if it is the same object
					if (terrain && i < terrain->vertices.size() && !(Server::instance && Server::instance->terrain == terrain)) {
						// (as the server keeps them: the fog's blocks are the map's as it was read, FogKinds.h)
						terrain->levelledFrom.try_emplace((int)i, terrain->heightSteps((int)i));
						terrain->setHeightSteps((int)i, steps);
					}
					// (the vertices that changed: only their tiles drawn anew)
					if (cliInterface && terrain && i < terrain->vertices.size())
						cliInterface->heightChanged((int)(i % (terrain->width + 1)), (int)(i / (terrain->width + 1)), terrain->width + 1, terrain->height + 1);
				}
				if (cliInterface)
					cliInterface->terrainHeightsChanged = true;
				break;
			}
			case NETCLIMSG_OBJECT_POSITION_SET: {
				uint32_t objid = br.readUint32();
				Vector3 pos = br.readVector3();
				info("Object %u teleported to (%f,%f,%f)\n", objid, pos.x, pos.y, pos.z);
				if (ClientGameObject *obj = findObject(objid)) {
					if (treeMemory)
						treeMemory->beforeTreeChange(this, obj);
					obj->updatePosition(pos);
				}
				break;
			}
			case NETCLIMSG_OBJECT_ORIENTATION_SET: {
				uint32_t objid = br.readUint32();
				Vector3 ori = br.readVector3();
				info("Object %u oriented to (%f,%f,%f)\n", objid, ori.x, ori.y, ori.z);
				if (ClientGameObject *obj = findObject(objid)) {
					if (treeMemory)
						treeMemory->beforeTreeChange(this, obj);
					obj->orientation = ori;
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_OBJECT_SUBTYPE_APPEARANCE_SET: {
				uint32_t objid = br.readUint32();
				uint32_t subtype = br.readUint32();
				uint32_t appear = br.readUint32();
				if (ClientGameObject *obj = findObject(objid)) {
					if (treeMemory)
						treeMemory->beforeTreeChange(this, obj);
					obj->subtype = subtype;
					obj->appearance = appear;
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_OBJECT_COLOR_SET: {
				uint32_t objid = br.readUint32();
				uint8_t color = br.readUint8();
				info("Object %u changed its color to %u\n", objid, color);
				if (ClientGameObject *obj = findObject(objid)) {
					obj->color = color;
					obj->markForest();
					forestEpoch++; // (a player's: its trees' colour)
				}
				break;
			}
			case NETCLIMSG_TIME_SYNC: {
				timeManager.psCurrentTime = br.readUint32();
				timeManager.currentTime = (float)timeManager.psCurrentTime / 1000.0f;
				timeManager.paused = br.readUint8();
				const uint8_t locks = br.readUint8();
				timeManager.scriptLocks = locks & 1;
				startHeld = (locks & 2) != 0;
				// the pause allowance (a multiplayer game's; absent from older hosts')
				pauseInfo = PauseInfo();
				if (packet.data.size() >= (size_t)(br.pnt - packet.data.c_str()) + 14) {
					pauseInfo.limited = br.readUint8() != 0;
					pauseInfo.owner = br.readUint32();
					pauseInfo.allowanceMs = br.readUint32();
					pauseInfo.windowMs = br.readUint32();
					pauseInfo.at = (uint32_t)SDL_GetTicks();
					const uint8_t count = br.readUint8();
					for (uint8_t i = 0; i < count && packet.data.size() >= (size_t)(br.pnt - packet.data.c_str()) + 8; i++) {
						const uint32_t id = br.readUint32();
						pauseInfo.usedMs[id] = br.readUint32();
					}
				}
				break;
			}
			case NETCLIMSG_OBJECT_ANIM_SET: {
				uint32_t objid = br.readUint32();
				if (ClientGameObject *obj = findObject(objid)) {
					if (treeMemory)
						treeMemory->beforeTreeChange(this, obj);
					obj->animationIndex = br.readUint32();
					obj->animationVariant = br.readUint32();
					obj->animStartTime = br.readFloat();
					obj->animClamped = br.readUint8();
					obj->animSynchronizedTask = br.readUint32();
					obj->animSpeed = br.readFloat();
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_OBJECT_MOVEMENT_STARTED: {
				uint32_t objid = br.readUint32();
				Vector3 src = br.readVector3();
				Vector3 dst = br.readVector3();
				float startTime = br.readFloat();
				float speed = br.readFloat();
				if (ClientGameObject *obj = findObject(objid)) {
					obj->movement.startMovement(src, dst, startTime, speed);
					obj->markForest();
					tickMark(obj);
				}
				break;
			}
			case NETCLIMSG_OBJECT_MOVEMENT_STOPPED: {
				uint32_t objid = br.readUint32();
				if (ClientGameObject *obj = findObject(objid)) {
					obj->movement.stopMovement();
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_OBJECT_REMOVED: {
				uint32_t objid = br.readUint32();
				if (ClientGameObject *obj = findObject(objid)) {
					// a tree out of sight: remembered standing
					if (treeMemory)
						treeMemory->beforeTreeChange(this, obj);
					// remove from parent's children
					auto &vec = obj->parent->children.at(obj->blueprint);
					vec.erase(std::find(vec.begin(), vec.end(), obj));
					obj->blueprint->clientChanges++; // (its group has one less)
					// remove from ID map
					idmapErase(obj->id);
					// delete the object, bye!
					delete obj;
				}
				break;
			}
			case NETCLIMSG_OBJECT_CONVERTED: {
				uint32_t objid = br.readUint32();
				uint32_t postbpid = br.readUint32();
				if (ClientGameObject *obj = findObject(objid)) {
					const GameObjBlueprint *postbp = gameSet->getBlueprint(postbpid);
					// a tree felled out of sight (into its fallen version): remembered standing
					const bool wasTree = treeMemory && treeMemory->isTree(this, obj);
					if (treeMemory)
						treeMemory->beforeTreeChange(this, obj);
					// remove from parent's children
					auto &vec = obj->parent->children.at(obj->blueprint);
					vec.erase(std::find(vec.begin(), vec.end(), obj));
					// add it back at the correct blueprint key
					obj->parent->children[postbp].push_back(obj);
					obj->blueprint->clientChanges++; // (the old group has one less; markForest below: the new)
					// now converted!
					const GameObjBlueprint* prevbp = obj->blueprint;
					obj->blueprint = postbp;
					obj->markForest();
					postbp->clientChanges++;
					if (needsTick(postbp))
						tickMark(obj);
					// the footprint: the old one freed, the new one taken (as the server's)
					updateOccupiedTiles(obj, obj->position, obj->orientation, obj->position, obj->orientation, prevbp);
					// something else turned into a tree out of sight: unknown until seen
					if (treeMemory && !wasTree && !treeMemory->isSeen(obj->position))
						treeMemory->treeCreated(this, obj);
				}
				break;
			}
			case NETCLIMSG_DIPLOMATIC_STATUS_SET: {
				uint32_t id1 = br.readUint32();
				uint32_t id2 = br.readUint32();
				uint8_t status = br.readUint8();
				const uint32_t initiator = br.readUint32();
				ClientGameObject *a = findObject(id1), *b = findObject(id2);
				if (a && b) {
					int &ref = (a->id <= b->id) ? diplomaticStatuses[{ a->id, b->id }] : diplomaticStatuses[{ b->id, a->id }];
					ref = status;
					// the notices (WKB.exe's client 0x52fde0): to the other of the two "Received",
					// to everyone else "Global" when its Global Diplomacy button is on (a Tavern)
					const uint32_t me = clientPlayer ? clientPlayer->id : 0;
					const std::string name = status < gameSet->diplomaticStatuses.names.size() ? gameSet->diplomaticStatuses.names.getString(status) : std::string();
					if (initiator && me && initiator != me && !name.empty()) {
						if (me == a->id || me == b->id) {
							addNotice("Diplomatic_Change_Received_" + name, initiator);
							diplomacyButtons[0].news = true;
						}
						else if (diplomacyButtons[1].enabled) {
							addNotice("Diplomatic_Change_Global_" + name, initiator);
							diplomacyButtons[1].news = true;
						}
					}
				}
				break;
			}
			case NETCLIMSG_DIPLOMATIC_OFFER: {
				const uint32_t from = br.readUint32(), to = br.readUint32();
				const int status = (int)(int8_t)br.readUint8();
				const bool had = diplomaticOffers.count({ from, to }) > 0;
				if (status >= 0)
					diplomaticOffers[{ from, to }] = status;
				else
					diplomaticOffers.erase({ from, to });
				// to this client's player: an offer, or one withdrawn (WKB.exe 0x5301e3, 0x53043e)
				if (clientPlayer && to == clientPlayer->id && getLevel()) {
					if (status >= 0 && status < (int)gameSet->diplomaticStatuses.names.size())
						addNotice("Diplomatic_Offer_Received_" + gameSet->diplomaticStatuses.names.getString(status), from);
					else if (had)
						addNotice("Diplomatic_Offer_Cancelled", from);
					diplomacyButtons[0].news = true;
				}
				break;
			}
			case NETCLIMSG_CHAT_DISPLAY: {
				ChatDisplay chat;
				chat.from = br.readUint32();
				chat.key = br.readStringZ();
				const int count = br.readUint8();
				for (int i = 0; i < count; i++)
					chat.values.push_back(br.readFloat());
				chatDisplays.push_back(std::move(chat));
				break;
			}
			case NETCLIMSG_DISGUISE: {
				const uint32_t objid = br.readUint32();
				const uint32_t bpid = br.readUint32();
				const int subtype = (int)br.readUint32(), appear = (int)br.readUint32();
				if (const GameObjBlueprint* bp = bpid ? gameSet->getBlueprint(bpid) : nullptr)
					disguises[objid] = { bp, subtype, appear, false };
				else
					disguises.erase(objid);
				break;
			}
			case NETCLIMSG_UNMASK: {
				const uint32_t objid = br.readUint32();
				if (auto it = disguises.find(objid); it != disguises.end())
					it->second.unmasked = true;
				break;
			}
			case NETCLIMSG_FOG_REVEAL: {
				const uint32_t objid = br.readUint32();
				const float duration = br.readFloat(), radius = br.readFloat();
				const float until = duration > 0.0f ? timeManager.currentTime + duration : -1.0f;
				bool found = false;
				for (FogReveal& r : fogReveals)
					if (r.object == objid) {
						r.until = (r.until < 0.0f || until < 0.0f) ? -1.0f : std::max(r.until, until);
						r.radius = std::max(r.radius, radius);
						found = true;
					}
				if (!found)
					fogReveals.push_back({ objid, until, radius });
				break;
			}
			case NETCLIMSG_MINIMAP_ALERT: {
				MinimapAlert a;
				a.circle = br.readUint8() != 0;
				a.x = br.readFloat();
				a.z = br.readFloat();
				a.colour = br.readUint32();
				a.seconds = br.readFloat();
				a.circles = br.readUint8();
				a.start = (uint32_t)SDL_GetTicks();
				if (!(a.seconds > 0.0f) || a.seconds > 120.0f)
					a.seconds = a.circle ? 2.0f : 8.0f;
				if (minimapAlerts.size() < 64)
					minimapAlerts.push_back(a);
				// Home's places: this one first
				std::erase_if(warningPlaces, [&](const auto& p) {
					return (p.first - a.x) * (p.first - a.x) + (p.second - a.z) * (p.second - a.z) < 25.0f * 25.0f; });
				warningPlaces.insert(warningPlaces.begin(), { a.x, a.z });
				if (warningPlaces.size() > 4)
					warningPlaces.resize(4);
				warningCycle = 0;
				break;
			}
			case NETCLIMSG_GAME_INTERFACE:
				gameInterfaceEnabled = br.readUint8() != 0;
				break;
			case NETCLIMSG_OBJECTIVE_MARKER: {
				const std::string key = br.readStringZ();
				ObjectiveMarker m;
				m.kind = br.readUint8();
				m.x = br.readFloat();
				m.z = br.readFloat();
				m.object = br.readUint32();
				if (m.kind)
					objectiveMarkers[key] = m;
				else
					objectiveMarkers.erase(key);
				break;
			}
			case NETCLIMSG_LEVEL_UNLOCKED: {
				// noted in the user folder (saved\Unlocked Levels.txt, one name a line), as the
				// original's Global.usr keeps them; wkbai lists every map anyway
				const std::string level = br.readStringZ();
				if (!level.empty() && level.find_first_of("\r\n") == std::string::npos && !g_userPath.empty()) {
					const std::filesystem::path file = g_userPath / "saved" / "Unlocked Levels.txt";
					bool known = false;
					{
						std::ifstream in(file);
						for (std::string line; std::getline(in, line);)
							if (line == level)
								known = true;
					}
					if (!known) {
						std::ofstream out(file, std::ios::app);
						out << level << "\n";
					}
					unlockedLevels.insert(level);
				}
				break;
			}
			case NETCLIMSG_MUSIC_STOP: {
				const bool fade = br.readUint8() != 0;
				// stopped by the script: not "completed" (the server picks no next track)
				isMusicPlaying = false;
				SoundPlayer::getSoundPlayer()->stopMusic(fade ? 2.0f : 0.0f);
				break;
			}
			case NETCLIMSG_STOP_SOUND: {
				const uint32_t owner = br.readUint32();
				SoundPlayer::getSoundPlayer()->stopSoundsOf(owner);
				loopedSounds.erase(std::remove_if(loopedSounds.begin(), loopedSounds.end(),
					[owner](const LoopedSound& l) { return l.source == owner; }), loopedSounds.end());
				break;
			}
			case NETCLIMSG_SHADOW_SWITCH: {
				const uint32_t objid = br.readUint32();
				const bool on = br.readUint8() != 0;
				if (ClientGameObject* obj = findObject(objid)) {
					obj->shadowSwitch = on ? 1 : 0;
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_FOG_RESET: {
				const uint32_t objid = br.readUint32();
				fogReveals.erase(std::remove_if(fogReveals.begin(), fogReveals.end(),
					[objid](const FogReveal& r) { return r.object == objid; }), fogReveals.end());
				break;
			}
			case NETCLIMSG_SAVE_GAME_MENU:
				saveMenuRequested = true;
				break;
			case NETCLIMSG_OBJECTIVES_MAP_GRAPHIC:
				objectivesMapGraphic = br.readStringZ();
				break;
			case NETCLIMSG_LOOPED_SOUND: {
				LoopedSound l;
				l.source = br.readUint32();
				l.soundTag = (int)br.readUint32();
				l.target = br.readUint32();
				loopedSounds.push_back(l);
				break;
			}
			case NETCLIMSG_TILE_STATUS: {
				const int tx = br.readUint16(), tz = br.readUint16();
				const uint8_t status = br.readUint8();
				if (tiles && terrain) {
					const auto [w, h] = terrain->getNumPlayableTiles();
					if (tx < w && tz < h)
						tiles[(size_t)tz * w + tx].scriptStatus = status;
				}
				break;
			}
			case NETCLIMSG_TRIBUTE_RECEIVED: {
				const uint32_t from = br.readUint32();
				br.readUint16();
				br.readFloat();
				addNotice("Tribute_Received", from);
				break;
			}
			case NETCLIMSG_DIPLOMACY_WINDOW: {
				const int window = br.readUint8();
				const bool enabled = br.readUint8() != 0;
				std::string tooltip = br.readStringZ();
				if (window >= 0 && window < 3) {
					DiplomacyButton& button = diplomacyButtons[window];
					// newly on: it flashes (WKB.exe 0xb3, 0xb5)
					if (enabled && !button.enabled && window != 0)
						button.news = true;
					button.enabled = enabled;
					button.set = true;
					button.tooltip = std::move(tooltip);
				}
				break;
			}
			case NETCLIMSG_SHOW_GAME_TEXT_WINDOW: {
				int gtwIndex = br.readUint32();
				// shown again while open: nothing (WKB.exe's)
				if (auto open = gtwStates.find(gtwIndex); open != gtwStates.end() && open->second >= 0)
					break;
				gtwOrder[gtwIndex] = ++gtwSerial;
				gtwReadAll.erase(gtwIndex);
				setGameTextWindowPage(gtwIndex, 0);
				break;
			}
			case NETCLIMSG_OBJECT_SCALE_SET: {
				auto id = br.readUint32();
				Vector3 scale = br.readVector3();
				if (ClientGameObject* obj = findObject(id)) {
					if (treeMemory)
						treeMemory->beforeTreeChange(this, obj);
					obj->scale = scale;
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_HIDE_GAME_TEXT_WINDOW: {
				const int gtwIndex = br.readUint32();
				SoundPlayer::getSoundPlayer()->stopSoundsOf(GameTextWindowSoundOwner(gtwIndex));
				gtwStates.erase(gtwIndex);
				gtwOrder.erase(gtwIndex);
				break;
			}
			case NETCLIMSG_MISSION_OBJECTIVES_SET: {
				const int index = (int)br.readUint32();
				objectiveEntries.clear();
				missionObjectives = (index >= 0 && index < (int)gameSet->missionObjectives.size()) ? index : -1;
				if (missionObjectives >= 0)
					for (const auto& [key, state] : gameSet->missionObjectives[missionObjectives].entries)
						objectiveEntries.emplace_back(key, (uint8_t)state);
				objectivesChanged++;
				break;
			}
			case NETCLIMSG_MISSION_OBJECTIVES_ENTRY: {
				const std::string key = br.readStringZ();
				const uint8_t state = br.readUint8();
				auto it = std::find_if(objectiveEntries.begin(), objectiveEntries.end(), [&](const auto& e) { return e.first == key; });
				if (it == objectiveEntries.end()) {
					objectiveEntries.emplace_back(key, MissionObjectives::HIDDEN);
					it = objectiveEntries.end() - 1;
				}
				// news: an entry shown (or turned inactive), not one hidden
				if (it->second != state && state != MissionObjectives::HIDDEN)
					objectivesChanged++;
				it->second = state;
				break;
			}
			case NETCLIMSG_HIDE_CURRENT_GAME_TEXT_WINDOW: {
				gtwStates.clear();
				gtwOrder.clear();
				break;
			}
			case NETCLIMSG_OBJECT_FLAGS_SET: {
				uint32_t objid = br.readUint32();
				uint8_t flags = br.readUint8();
				if (ClientGameObject* obj = findObject(objid)) {
					if (treeMemory && obj->flags != flags)
						treeMemory->beforeTreeChange(this, obj);
					obj->flags = flags;
					obj->markForest();
				}
				break;
			}
			case NETCLIMSG_OBJECT_ASSOCIATION: {
				const uint8_t change = br.readUint8();
				const uint32_t objid = br.readUint32();
				const int category = (int)br.readUint32();
				const uint32_t otherid = br.readUint32();
				ClientGameObject* obj = findObject(objid);
				if (!obj)
					break;
				if (change == 3) {
					for (const CliGORef& ref : obj->associates[category])
						if (ClientGameObject* other = ref.get())
							other->associators[category].erase(obj);
					obj->associates[category].clear();
				}
				else if (ClientGameObject* other = findObject(otherid)) {
					if (change == 1) {
						obj->associates[category].insert(other);
						other->associators[category].insert(obj);
					}
					else {
						obj->associates[category].erase(other);
						other->associators[category].erase(obj);
					}
				}
				break;
			}
			case NETCLIMSG_SNAP_CAMERA_POSITION: {
				resetCameraMode();
				camera.position = br.readVector3();
				camera.orientation = br.readVector3();
				break;
			}
			case NETCLIMSG_STORE_CAMERA_POSITION: {
				storedCameraPosition = camera.position;
				storedCameraOrientation = camera.orientation;
				break;
			}
			case NETCLIMSG_RESTORE_CAMERA_POSITION: {
				resetCameraMode();
				camera.position = storedCameraPosition;
				camera.orientation = storedCameraOrientation;
				break;
			}
			case NETCLIMSG_PLAY_CAMERA_PATH: {
				resetCameraMode();
				int camPathIndex = br.readUint32();
				const CameraPath& gspath = gameSet->cameraPaths[camPathIndex]; // TODO: boundary check
				cameraMode = 1;
				cameraCurrentPath = &gspath;
				cameraPathIndex = camPathIndex;
				cameraStartTime = SDL_GetTicks();
				cameraStartGameTime = timeManager.currentTime;
				cameraRealClock = timeManager.paused || timeManager.scriptLocks > 0;
				cameraPathLoop = gspath.loopCameraPath;
				cameraLoopFrom = gspath.startAtCurrentCameraPosition ? 1 : 0;
				cameraPathPos.clear();
				cameraPathDur.clear();
				if (gspath.startAtCurrentCameraPosition) {
					cameraPathPos.push_back({ camera.position, camera.orientation });
					cameraPathDur.push_back(0.0f);
				}
				for (auto& node : gspath.pathNodes) {
					CliScriptContext ctx(this);
					OrientedPosition op = node.position->eval(&ctx);
					cameraPathPos.push_back({ op.position, op.rotation });
					// whole milliseconds, as the original's
					cameraPathDur.push_back(std::floor(std::max(0.0f, node.duration->eval(&ctx)) * 1000.0f) / 1000.0f);
				}
				if (!cameraPathPos.empty()) {
					std::tie(camera.position, camera.orientation) = cameraPathPos.front();
				}
				break;
			}
			case NETCLIMSG_STOP_CAMERA_PATH: {
				bool skipActions = br.readUint8();
				resetCameraMode(skipActions);
				break;
			}
			case NETCLIMSG_OBJECT_TRAJECTORY_STARTED: {
				uint32_t objid; Vector3 initPos, initVel; float startTime;
				br.readTo(objid, initPos, initVel, startTime);
				ClientGameObject* obj = findObject(objid);
				obj->trajectory.start(initPos, initVel, startTime);
				obj->markForest();
				tickMark(obj);
				break;
			}
			case NETCLIMSG_GAME_SPEED_CHANGED: {
				timeManager.setSpeed(br.readFloat());
				break;
			}
			case NETCLIMSG_SOUND_AT_OBJECT: {
				uint32_t objid; int soundTag; uint32_t targetid; uint8_t randval;
				br.readTo(objid, soundTag, targetid, randval);
				if (ClientGameObject* from = findObject(objid)) {
					if (ClientGameObject* to = findObject(targetid)) {
						std::string path; float refDist, maxDist;
						const bool toPlayer = to->blueprint->bpClass == Tags::GAMEOBJCLASS_PLAYER;
						std::tie(path, refDist, maxDist) = from->blueprint->getSound(soundTag, from->subtype, toPlayer ? 0.0f : (to->position - camera.position).len3());
						if (!path.empty()) {
							std::string gfspath = "Warrior Kings Game Set\\Sounds\\" + path;
							SoundPlayer::getSoundPlayer()->soundOwner = objid;
							// to the player (the units' acknowledgements, "Issue Attack" from every
							// unit of a group order): one of a tag and type at a time, not a chorus
							if (toPlayer)
								SoundPlayer::getSoundPlayer()->playSound(gfspath, from->blueprint->name + "\n" + std::to_string(soundTag));
							else {
								//float rolloff = (refDist / 0.1f - refDist) / (maxDist - refDist);
								SoundPlayer::getSoundPlayer()->playSound3D(gfspath, to->position, refDist, maxDist);
							}
							SoundPlayer::getSoundPlayer()->soundOwner = 0;
						}
					}
				}
				break;
			}
			case NETCLIMSG_SOUND_AT_POSITION: {
				uint32_t objid; int soundTag; Vector3 targetPos; uint8_t randval;
				br.readTo(objid, soundTag, targetPos, randval);
				// (a tree's out of the player's sight: its fall unheard, FogOfWar)
				if (ClientGameObject* from = findObject(objid); from && !(treeMemory && treeMemory->hidesTreeEffect(this, from))) {
					std::string path; float refDist, maxDist;
					std::tie(path, refDist, maxDist) = from->blueprint->getSound(soundTag, from->subtype, (targetPos - camera.position).len3());
					if (!path.empty()) {
						std::string gfspath = "Warrior Kings Game Set\\Sounds\\" + path;
						SoundPlayer::getSoundPlayer()->soundOwner = objid;
						SoundPlayer::getSoundPlayer()->playSound3D(gfspath, targetPos, refDist, maxDist);
						SoundPlayer::getSoundPlayer()->soundOwner = 0;
					}
				}
				break;
			}
			case NETCLIMSG_MUSIC_CHANGED: {
				int musicTag;
				br.readTo(musicTag);
				if (ClientGameObject* player = clientPlayer) {
					auto it = player->blueprint->musicMap.find(musicTag);
					if (it != player->blueprint->musicMap.end()) {
						size_t var = (size_t)rand() % it->second.size();
						SoundPlayer::getSoundPlayer()->playMusic("Warrior Kings Game Set\\Sounds\\" + it->second[var]);
						isMusicPlaying = true;
					}
				}
				break;
			}
			case NETCLIMSG_SPECIAL_EFFECT_PLAYED_AT_POS: {
				uint32_t objid; int sfxTag; Vector3 pos;
				br.readTo(objid, sfxTag, pos);
				if (auto* obj = findObject(objid); obj && !(treeMemory && treeMemory->hidesTreeEffect(this, obj))) {
					if (Model* sfxmodel = obj->blueprint->getSpecialEffect(sfxTag)) {
						specialEffects.emplace_back();
						auto& sfx = specialEffects.back();
						sfx.entity.transform = Matrix::getTranslationMatrix(pos);
						sfx.entity.model = sfxmodel;
						sfx.entity.color = obj->color;
						sfx.startTime = timeManager.currentTime; // problem: client might start at different time...
					}
				}
				break;
			}
			case NETCLIMSG_SPECIAL_EFFECT_PLAYED_BETWEEN: {
				uint32_t objid; int sfxTag; Vector3 pos1, pos2;
				br.readTo(objid, sfxTag, pos1, pos2);
				if (auto* obj = findObject(objid); obj && !(treeMemory && treeMemory->hidesTreeEffect(this, obj))) {
					if (Model* sfxmodel = obj->blueprint->getSpecialEffect(sfxTag)) {
						Vector3 dir = pos2 - pos1;
						float dist = dir.len3();
						float ang = std::atan2(dir.x, -dir.z);

						specialEffects.emplace_back();
						auto& sfx = specialEffects.back();
						sfx.entity.transform = Matrix::getScaleMatrix({ dist,dist,dist }) * Matrix::getRotationYMatrix(-ang) * Matrix::getTranslationMatrix(pos1);
						sfx.entity.model = sfxmodel;
						sfx.entity.color = obj->color;
						sfx.startTime = timeManager.currentTime; // problem: client might start at different time...
					}
				}
				break;
			}
			case NETCLIMSG_ATTACHED_SPECIAL_EFFECT_PLAYED: {
				uint32_t objid; int sfxTag; uint32_t targetid;
				br.readTo(objid, sfxTag, targetid);
				if (auto* obj = findObject(objid); obj && !(treeMemory && treeMemory->hidesTreeEffect(this, obj))) {
					if (auto* target = findObject(targetid)) {
						if (Model* sfxmodel = obj->blueprint->getSpecialEffect(sfxTag)) {
							specialEffects.emplace_back();
							auto& sfx = specialEffects.back();
							sfx.entity.model = sfxmodel;
							sfx.entity.color = obj->color;
							sfx.attachedObj = target;
							sfx.startTime = timeManager.currentTime; // problem: client might start at different time...
						}
					}
				}
				break;
			}
			case NETCLIMSG_OBJECT_NAME_SET: {
				uint32_t objid = br.readUint32();
				int numChars = br.readUint8();
				if (ClientGameObject* obj = findObject(objid))
					obj->name = br.readString(numChars);
				break;
			}
			case NETCLIMSG_UNIT_KILLS: {
				const uint32_t objid = br.readUint32();
				br.readUint32(); // the victim (for the timeline, later)
				const int kills = (int)br.readUint32();
				const int buildings = (int)br.readUint32();
				if (ClientGameObject* obj = findObject(objid)) {
					obj->kills = kills;
					obj->buildingsDestroyed = buildings;
				}
				break;
			}
			case NETCLIMSG_UNIT_HISTORY: {
				const uint32_t objid = br.readUint32();
				UnitInfo& info = unitInfo[objid];
				info.birth = br.readFloat();
				info.kind = br.readUint8();
				const uint8_t flags = br.readUint8();
				info.flags = flags & ~4; // F_NEW_HERO: an event, not a state
				info.name = br.readStringZ();
				info.birthName = br.readStringZ();
				if (flags & 4)
					newHeroes.push_back(objid);
				break;
			}
			case NETCLIMSG_UNIT_UNTRACKED: {
				unitInfo.erase(br.readUint32());
				break;
			}
			case NETCLIMSG_PLAYER_FINISHED: {
				const uint32_t id = br.readUint32();
				const uint8_t outcome = br.readUint8();
				if (id == 0)
					finishedPlayers.clear();
				else
					finishedPlayers[id] = outcome;
				break;
			}
			case NETCLIMSG_EXIT_TO_MENU: {
				exitToMenu = true;
				break;
			}
			case NETCLIMSG_HERO_THRESHOLD: {
				heroThreshold = (int)br.readUint32();
				break;
			}
			case NETCLIMSG_CHRONICLE: {
				const uint16_t part = br.readUint16(), parts = br.readUint16();
				const uint8_t length = br.readUint8();
				if (part == 0)
					chronicleParts.clear();
				chronicleParts += br.readString(length);
				if (part + 1 == parts) {
					chronicleIn.push_back(std::move(chronicleParts));
					chronicleParts.clear();
				}
				break;
			}
			case NETCLIMSG_CURRENT_ORDER_REPORT: {
				uint32_t objid = br.readUint32();
				if (ClientGameObject* obj = findObject(objid))
					obj->reportedCurrentOrder = (int)br.readUint32();
				break;
			}
			case NETCLIMSG_LOOPING_SPECIAL_EFFECT_ATTACHED: {
				uint32_t objid; int sfxTag; Vector3 pos;
				br.readTo(objid, sfxTag, pos);
				if (ClientGameObject* obj = findObject(objid)) {
					if (Model* sfxmodel = obj->blueprint->getSpecialEffect(sfxTag)) {
						std::pair<std::pair<CliGORef, int>, SceneEntity> p;
						p.first = { objid, sfxTag };
						p.second.transform = Matrix::getTranslationMatrix(pos);
						p.second.model = sfxmodel;
						p.second.color = obj->color;
						loopingSpecialEffects.insert(std::move(p));
					}
				}
				break;
			}
			case NETCLIMSG_LOOPING_SPECIAL_EFFECT_DETACHED: {
				uint32_t objid; int sfxTag;
				br.readTo(objid, sfxTag);
				if (ClientGameObject* obj = findObject(objid)) {
					auto it = loopingSpecialEffects.find({ objid, sfxTag });
					if (it != loopingSpecialEffects.end()) {
						loopingSpecialEffects.erase(it);
					}
				}
				break;
			}
			case NETCLIMSG_SKIP_CAMERA_PATH: {
				const bool skipActions = br.readUint8() != 0;
				if (cameraCurrentPath && !cameraPathPos.empty()) {
					std::tie(camera.position, camera.orientation) = cameraPathPos.back();
				}
				resetCameraMode(skipActions);
				break;
			}
			case NETCLIMSG_ALIAS_ASSIGNED: {
				auto [aliasIndex, objectId] = br.readValues<int, uint32_t>();
				aliases[aliasIndex].insert(objectId);
				break;
			}
			case NETCLIMSG_ALIAS_UNASSIGNED: {
				auto [aliasIndex, objectId] = br.readValues<int, uint32_t>();
				aliases[aliasIndex].erase(objectId);
				break;
			}
			case NETCLIMSG_ALIAS_CLEARED: {
				auto [aliasIndex] = br.readValues<int>();
				aliases[aliasIndex].clear();
				break;
			}
			case NETCLIMSG_INTERPOLATE_CAMERA_TO_POSITION: {
				resetCameraMode();
				auto [targetPosition, targetOrientation, duration] = br.readValues<Vector3, Vector3, float>();
				cameraMode = 1;
				cameraCurrentPath = nullptr;
				cameraPathIndex = -1;
				cameraStartTime = SDL_GetTicks();
				cameraPathPos = { {camera.position, camera.orientation}, {targetPosition, targetOrientation} };
				cameraPathDur = { 1.0f, duration };
				break;
			}
			case NETCLIMSG_INTERPOLATE_CAMERA_TO_STORED_POSITION: {
				resetCameraMode();
				auto [duration] = br.readValues<float>();
				cameraMode = 1;
				cameraCurrentPath = nullptr;
				cameraPathIndex = -1;
				cameraStartTime = SDL_GetTicks();
				cameraPathPos = { {camera.position, camera.orientation}, {storedCameraPosition, storedCameraOrientation} };
				cameraPathDur = { 1.0f, duration };
				break;
			}
			case NETCLIMSG_UPDATE_BUILDING_ORDER_COUNT_MAP: {
				auto [objectId, orderBlueprintId, updatedCount] = br.readValues<uint32_t, int, int>();
				if (ClientGameObject* obj = findObject(objectId))
					obj->buildingOrderCountMap[orderBlueprintId] = updatedCount;
				break;
			}
			case NETCLIMSG_CITY_RECTANGLE_ADDED: {
				auto [objectId, xStart, yStart, xEnd, yEnd] = br.readValues<uint32_t, int, int, int, int>();
				ClientGameObject::CityRectangle rect;
				rect.xStart = xStart;
				rect.yStart = yStart;
				rect.xEnd = xEnd;
				rect.yEnd = yEnd;
				if (ClientGameObject* obj = findObject(objectId))
					obj->cityRectangles.push_back(rect);
				break;
			}
			case NETCLIMSG_GAME_SET_FILE: {
				const uint16_t file = br.readUint16(), files = br.readUint16();
				const uint8_t part = br.readUint8(), parts = br.readUint8();
				const std::string name = br.readStringZ();
				std::string text = br.readStringZ();
				if (file == 0 && part == 0) {
					hostFiles.clear();
					hostFilesComplete.clear();
					hostFilesOver = false;
				}
				// (at most 4096 files and 64 MB in all, a few kB each from a real host: a changed host's,
				// or a relay anyone may run, sent parts with no end, kept in memory until it ran out.
				// A name is a packet's at most, 256 bytes: one of megabytes wasn't counted)
				if (hostFiles.empty())
					hostFilesBytes = 0;
				const auto had = hostFiles.find(name);
				const size_t kept = had == hostFiles.end() ? 0 : had->second.size();
				if (files > 0 && (name.size() > 256 || (had == hostFiles.end() && hostFiles.size() >= 4096) || hostFilesBytes - (part == 0 ? kept : 0) + text.size() > (64u << 20))) {
					if (!hostFilesOver)
						printf("Client: the host's AI General files left out: more than 4096 files or 64 MB, or a name past 256 bytes\n");
					hostFilesOver = true;
					break;
				}
				if (files > 0) {
					if (part == 0) {
						hostFilesBytes -= kept;
						hostFiles[name].clear();
					}
					hostFiles[name] += text;
					hostFilesBytes += text.size();
					if (part + 1 == parts)
						hostFilesComplete.insert(name);
				}
				if (hostFilesComplete.size() == files) {
					// all of them: the game set will take these instead of this computer's own
					auto& folder = g_gameSetFolderOverrides["Warrior Kings Game Set\\AI Generals"];
					folder.clear();
					for (const auto& [n, t] : hostFiles)
						folder[n] = t;
					printf("Client: %u AI General files from the host\n", (unsigned)files);
				}
				break;
			}
			case NETCLIMSG_LOADING_STAGES: {
				readLoadingRows(br);
				break;
			}
			case NETCLIMSG_ENVIRONMENT: {
				const uint8_t flags = br.readUint8();
				EnvironmentSettings& es = environmentSettings;
				es.dayNight = (flags & 1) != 0;
				es.seasons = (flags & 2) != 0;
				es.dayLengthMin = br.readUint16();
				es.startHour = br.readUint8();
				es.seasonLengthMin = br.readUint16();
				es.startSeason = br.readUint8();
				es.tempScale = br.readUint8();
				es.dayShift = br.readFloat();
				es.yearShift = br.readFloat();
				{
					const uint8_t held = br.readUint8();
					environmentWeatherHeld = held == 255 ? -1 : held;
				}
				for (int s = 0; s < 4; s++)
					es.severity[s] = br.readUint8();
				es.skyWeather = br.readUint8();
				es.skyCover = br.readUint8();
				es.weatherStability = br.readUint8();
				es.weatherMinChange = br.readUint8();
				es.weatherMaxChange = br.readUint8();
				es.weatherTypes = br.readUint16();
				environmentWeatherEnds = br.readFloat();
				es.moonPhase = br.readUint8();
				es.moonStart = br.readFloat();
				es.latitude = br.readFloat();
				clearFogOfWar = br.readUint8() != 0;
				{
					const uint8_t cover = br.readUint8();
					es.weatherCover = cover == 255 ? -1 : cover;
					const uint8_t banks = br.readUint8();
					es.weatherBanks = banks == 255 ? -1 : banks;
					const uint16_t base = br.readUint16();
					es.weatherBase = base == 65535 ? -1 : base;
					const uint8_t growth = br.readUint8();
					es.weatherGrowth = growth == 255 ? -1 : growth;
					const uint8_t next = br.readUint8();
					environmentWeatherNext = next == 255 ? -1 : next;
					const uint8_t veils = br.readUint8();
					es.weatherVeils = veils == 255 ? -1 : veils;
					// a script's clouds from above (ServerEnvironment::scriptCloudsFromAbove): over this
					// client's own setting while it holds
					const uint8_t above = br.readUint8();
					environmentCloudsAbove = above == 255 ? -1 : above != 0 ? 1 : 0;
					// (and test_veils_held these two)
					static int saidNext = -2, saidVeils = -2;
					if (environmentWeatherNext != saidNext || es.weatherVeils != saidVeils) {
						saidNext = environmentWeatherNext;
						saidVeils = es.weatherVeils;
						printf("Client: next weather %d, veils %d (-1: not known, not held)\n", saidNext, saidVeils);
					}
					// (tests/test_lockstep.py's test_banks_held reads this: the held value as a guest got it)
					static int saidBanks = -2;
					if (es.weatherBanks != saidBanks) {
						saidBanks = es.weatherBanks;
						if (saidBanks >= 0) printf("Client: cloud banks held at %d %%\n", saidBanks);
						else printf("Client: cloud banks by the weather\n");
					}
					// (and test_clouds_held this)
					static int saidBase = -2, saidGrowth = -2;
					if (es.weatherBase != saidBase || es.weatherGrowth != saidGrowth) {
						saidBase = es.weatherBase;
						saidGrowth = es.weatherGrowth;
						printf("Client: cloud base %d, growth %d (-1: not held)\n", saidBase, saidGrowth);
					}
				}
				// the climate's calendar (ServerEnvironment::send)
				es.climateClass = br.readUint8();
				for (int s = 0; s < 4; s++)
					es.seasonShare[s] = br.readFloat();
				es.seasonAnchor = br.readFloat();
				environmentSkyKnown = true;
				environment.read(br);
				// the kinds of fog (sent only with them on: ServerEnvironment::send)
				es.fogKinds = (flags & 4) != 0;
				if (es.fogKinds)
					environment.readFogKinds(br, es);
				else
					environment.clearFogKinds();
				environmentActive = es.active();
				nightSight.factor = environment.sightFactor;
				FogToSight(nightSight, environment, terrain);
				if (terrain) {
					const bool frozen = environmentActive && environment.ice >= ICE_WALKABLE;
					const float reach = frozen ? SeaIceReach(environment.severity, environment.ice) : 0.0f;
					if (frozen != terrain->waterFrozen || reach != terrain->seaIceReach) {
						if (frozen)
							PrepareSeaIce(terrain);
						terrain->waterFrozen = frozen;
						terrain->seaIceReach = reach;
						terrain->revision++;
					}
				}
				break;
			}
			case NETCLIMSG_TIDE: {
				// the tides (Tide.h): the settings the level is worked out from (EnvironmentView)
				EnvironmentSettings& es = environmentSettings;
				es.tides = br.readUint8() ? 1 : 0;
				es.dayLengthMin = br.readUint16();
				es.startHour = br.readUint8();
				es.dayShift = br.readFloat();
				es.startSeason = br.readUint8();
				es.moonPhase = br.readUint8();
				es.moonStart = br.readFloat();
				es.tideRange = br.readFloat();
				es.tideLag = br.readFloat();
				for (int r = 0; r < 8; r++) {
					es.tideRegionRange[r] = br.readFloat();
					es.tideRegionLag[r] = br.readFloat();
				}
				tideActive = es.tides != 0;
				tideSerial++;
				break;
			}
			case NETCLIMSG_WIND: {
				const uint8_t flags = br.readUint8();
				EnvironmentSettings& es = environmentSettings;
				es.wind = (flags & 4) ? 0 : 1;
				es.windVeers = (flags & 1) != 0;
				es.windEffects = (flags & 2) != 0;
				es.windFrom = br.readUint8();
				es.windStrength = br.readUint8();
				es.windSeed = (int)br.readUint32();
				wind.read(br);
				windActive = es.wind != 0;
				break;
			}
			case NETCLIMSG_CHARRED_TREES: {
				// (1: all of them anew, to a client joining; 2: more of those, or the ones of a saved
				// game, burned before; 0: new ones, burning now)
				const uint8_t kind = br.readUint8();
				if (kind == 1) {
					charredTrees.clear();
					treeBurnStart.clear();
					treeBurnAges.clear();
				}
				const uint8_t n = br.readUint8();
				for (uint8_t i = 0; i < n; i++) {
					const uint32_t id = br.readUint32();
					if (charredTrees.insert(id).second && kind == 0) {
						// (trees caught together: each its own moment within 6 s; one alone, or the one
						// lightning struck, at once)
						ClientGameObject* o = findObject(id);
						const bool struck = o && (o->position - environment.lightningPos).sqlen2xz() < 1.0f;
						const float delay = n > 1 && !struck ? 6.0f * (id * 2654435761u >> 22) / 1023.0f : 0.0f;
						treeBurnStart[id] = timeManager.currentTime + delay;
						if (o)
							o->markForest();
					}
				}
				break;
			}
			case NETCLIMSG_ICE_HOLES: {
				// the holes artillery broke in the ice (ServerEnvironment::iceStruck): this terrain's
				// open tiles as the server's (the heights its units are drawn at), drawn
				std::vector<Terrain::IceHole> holes(br.readUint16());
				for (Terrain::IceHole& h : holes) {
					h.x = br.readFloat();
					h.z = br.readFloat();
					h.radius = br.readFloat();
					h.widest = br.readFloat();
				}
				if (terrain)
					terrain->setIceHoles(holes);				break;
			}
			case NETCLIMSG_SHELTERED: {
				const uint8_t why = br.readUint8();
				const uint8_t n = br.readUint8();
				if (why & 128)
					shelteredParts.clear();
				for (uint8_t i = 0; i < n; i++) {
					const uint32_t id = br.readUint32();
					shelteredParts[id] = br.readUint16();
				}
				// (shown once a part with fewer than 40 ends the list)
				if (n < 40) {
					sheltered = shelteredParts;
					shelteredWhy = why & 127;
				}
				break;
			}
			case NETCLIMSG_FIRE_SHARES: {
				fireShares.clear();
				const uint8_t n = br.readUint8();
				for (uint8_t i = 0; i < n; i++) {
					const uint32_t id = br.readUint32();
					fireShares[id] = br.readUint8() / 255.0f;
				}
				break;
			}
			case NETCLIMSG_HOST_DATA: {
				const uint8_t kind = br.readUint8();
				const uint16_t part = br.readUint16(), parts = br.readUint16();
				const uint8_t length = br.readUint8();
				std::string& text = hostDataParts[kind];
				if (part == 0)
					text.clear();
				text += br.readString(length);
				if (part + 1 != parts)
					break;
				if (kind == 1) {
					hostRegions = std::move(text);
					hostRegionsSerial++;
				}
				else if (kind == 4) {
					// one of the host's mod files
					const size_t a = text.find('\n'), b = a == std::string::npos ? a : text.find('\n', a + 1), c = b == std::string::npos ? b : text.find('\n', b + 1);
					if (c != std::string::npos)
						writeHostModFile(text.substr(0, a), text.substr(a + 1, b - a - 1), std::strtoull(text.substr(b + 1, c - b - 1).c_str(), nullptr, 10),
							std::string_view(text).substr(c + 1));
				}
				else if (kind == 3) {
					sessionMods = std::move(text);
					sessionModsReady = true;
				}
				else if (kind == 2 && terrain) {
					// the host's water design: the renderers make the water again if it differs
					const std::string own = terrain->waterDesign ? terrain->waterDesign->toText() : std::string();
					if (text != own) {
						std::string error;
						auto design = std::make_shared<WaterDesign>();
						const bool slopedBefore = terrain->waterDesign && terrain->waterDesign->hasSlopedWater();
						if (text.empty())
							terrain->waterDesign.reset();
						else if (design->fromText(text, error))
							terrain->waterDesign = design;
						else
							printf("Client: the host's water design can't be read: %s\n", error.c_str());
						// its sloped rivers are water the units wade through: as the host's server has it
						if (slopedBefore || (terrain->waterDesign && terrain->waterDesign->hasSlopedWater()))
							terrain->refillWater();
						if (cliInterface)
							cliInterface->waterDesignChanged = true;
						printf("Client: the host's water design differs from ours, taken (%zu bytes)\n", text.size());
					}
				}
				hostDataParts.erase(kind);
				break;
			}
			case NETCLIMSG_AGENT_PLAYERS: {
				const std::string text = br.readStringZ();
				agentPlayers.clear();
				for (size_t at = 0, nl; (nl = text.find('\n', at)) != std::string::npos; at = nl + 1)
					agentPlayers.push_back(text.substr(at, nl - at));
				break;
			}
			case NETCLIMSG_BUILD_CHALLENGE: {
				// the host's build check: our code in memory now, with its challenge (BuildIdentity)
				const std::string challenge = br.readStringZ();
				NetPacketWriter answer(NETSRVMSG_BUILD_ANSWER);
				answer.writeStringZ(BuildIdentity::ChallengeAnswer(challenge.substr(0, 64)));
				if (serverLink)
					serverLink->send(answer);
				printf("Client: the host's build check answered (we are %s)\n", BuildIdentity::Describe().c_str());
				break;
			}
			case NETCLIMSG_JOIN_REFUSED: {
				refusedReason = HostLine(br.readStringZ(), 500);
				printf("Client: the host turned us away: %s\n", refusedReason.c_str());
				break;
			}
			case NETCLIMSG_SEATS: {
				const uint8_t part = br.readUint8(), parts = br.readUint8();
				if (part == 0)
					seatsParts.clear();
				seatsParts += br.readStringZ();
				if (part + 1 == parts) {
					seats = std::move(seatsParts);
					awaitingSeat = true;
				}
				break;
			}
			case NETCLIMSG_SPECTATOR: {
				spectator = br.readUint8() != 0;
				awaitingSeat = false;
				printf("Client: watching the game\n");
				break;
			}
			case NETCLIMSG_MAP_OFFER: {
				// the host's map (NetMaps.h): the menu asks its player, if this computer lacks it
				MapOffer o;
				o.gamePath = br.readStringZ();
				o.title = HostLine(br.readStringZ(), 200);
				o.hash = br.readStringZ();
				const uint32_t low = br.readUint32(), high = br.readUint32();
				o.bytes = (uint64_t)high << 32 | low;
				// (a path and a hash as a host's: a changed one's of megabytes were kept, logged and sent back)
				if (o.gamePath.size() > 1024 || o.hash.size() > 64)
					break;
				o.serial = mapOffer.serial + 1;
				mapOffer = o;
				break;
			}
			case NETCLIMSG_MAP_FILE:
				mapReceiver.add(packet.data.substr(1));
				break;
			case NETCLIMSG_LOBBY_STATE: {
				const uint8_t part = br.readUint8(), parts = br.readUint8();
				if (part == 0)
					lobbyStateParts.clear();
				lobbyStateParts += br.readStringZ();
				if (part + 1 == parts)
					lobbyState = std::move(lobbyStateParts);
				break;
			}
			case NETCLIMSG_BUILDING_SPAWNED_UNIT_ORDER_CHANGED: {
				auto [objectId, commandIndex, targetId, destination, faceTo] = br.readValues<uint32_t, uint32_t, uint32_t, Vector3, Vector3>();
				ClientGameObject* obj = findObject(objectId);
				if (!obj)
					break;
				if (!(commandIndex >= 0 && commandIndex < gameSet->commands.size()))
					break;
				obj->spawnedUnitCommand = commandIndex;
				obj->spawnedUnitTarget = targetId;
				obj->spawnedUnitDestination = destination;
				obj->spawnedUnitFaceTo = faceTo;
				break;
			}
			}
		}
		dbgNumMessagesInCurrentSec += dbgNumMessagesPerTick;
	}
}

bool Client::HostModPathOk(const std::string& path) {
	std::string rel = path;
	std::replace(rel.begin(), rel.end(), '\\', '/');
	if (rel.empty() || rel.size() > 1024 || rel.find("..") != std::string::npos)
		return false;
	// (each part a name Windows takes as a file's: FileNameOk)
	size_t from = 0;
	while (from <= rel.size()) {
		const size_t to = std::min(rel.find('/', from), rel.size());
		if (!FileNameOk(rel.substr(from, to - from)))
			return false;
		from = to + 1;
	}
	return true;
}

void Client::writeHostModFile(const std::string& index, const std::string& path, uint64_t time, std::string_view data) {
	// under HostMods\<mod index>\, with its timestamp; never outside it
	std::string rel = path;
	std::replace(rel.begin(), rel.end(), '\\', '/');
	if (!HostModPathOk(rel) || index.empty() || index.size() > 10 || index.find_first_not_of("0123456789") != std::string::npos) {
		if (!hostModNamesBad)
			printf("Client: a host's mod file left out: its name is not one a mod's file may have (the log says so once)\n");
		hostModNamesBad = true;
		return;
	}
	// (each file a write and a folder perhaps: a relay sending a million files of a byte each)
	if (hostModFiles >= MAX_HOST_MOD_FILES) {
		if (hostModFiles == MAX_HOST_MOD_FILES)
			printf("Client: the host's mod files past %u left out\n", MAX_HOST_MOD_FILES);
		hostModFiles = MAX_HOST_MOD_FILES + 1;
		hostModsFailed = "they have more than " + std::to_string(MAX_HOST_MOD_FILES) + " files";
		return;
	}
	std::error_code ec;
	// (another game's, left by a program that stopped in it, would be mounted with these)
	if (hostModFiles++ == 0)
		std::filesystem::remove_all(g_userPath / "HostMods", ec);
	// (4 GB in all, the most a relay keeps of a host's mods (maxModMB): no more of a host, or a
	// relay anyone may run, filling this computer's disk)
	if (hostModBytes + data.size() > (4096ull << 20)) {
		printf("Client: the host's mod file %s left out: over 4 GB of the host's mods\n", rel.c_str());
		hostModsFailed = "they are over 4 GB";
		return;
	}
	hostModBytes += data.size();
	const std::filesystem::path file = g_userPath / "HostMods" / PathFromUtf8(index) / PathFromUtf8(rel);
	std::filesystem::create_directories(file.parent_path(), ec);
	std::ofstream out(file, std::ios::binary);
	out.write(data.data(), (std::streamsize)data.size());
	out.close(); // (the last of it leaves the buffer here: a full disk shows)
	if (!out) {
		if (hostModsFailed.empty())
			printf("Client: the host's mod file %s can't be written\n", rel.c_str());
		hostModsFailed = rel + " can't be written (is the disk full?)";
		return;
	}
	SetFileTimeOf(file, time);
}

void Client::addChat(std::string line) {
	if (chatMessages.size() >= MAX_CHAT) {
		const size_t drop = MAX_CHAT / 2;
		chatMessages.erase(chatMessages.begin(), chatMessages.begin() + drop);
		chatTrimmed += drop;
	}
	chatMessages.push_back(std::move(line));
}

void Client::sendRelayHello(const std::string& game, const std::string& name) {
	nlohmann::json j;
	j["protocol"] = Relay::PROTOCOL;
	j["net"] = MatchmakingGameVersion();
	j["game"] = game;
	// (cut where a letter begins: a long name cut inside one was not UTF-8, and dump threw)
	j["name"] = NetPacketWriter::cutUtf8(name, 72);
	relayGame = game;
	relayWelcomed = false;
	relayAnswered = false;
	relayLink = serverLink;
	hostModBytes = 0;
	hostModFiles = 0;
	hostModsFailed.clear();
	hostModNamesBad = false;
	serverLink->send(NetPacket(Relay::Head(NETSRVMSG_RELAY, 'v') + j.dump()));
}

void Client::sendLobbyHello(const std::string& name, const std::string& password) {
	relayLink = nullptr;
	hostModBytes = 0;
	hostModFiles = 0;
	hostModsFailed.clear();
	hostModNamesBad = false;
	NetPacketWriter packet(NETSRVMSG_LOBBY_HELLO);
	packet.writeStringZ(NetPacketWriter::cutUtf8(name, 100));
	if (!password.empty())
		packet.writeStringZ(password.substr(0, 100));
	serverLink->send(packet);
}

void Client::sendModManifest() {
	const std::string text = ModManifest();
	const size_t PART = 240;
	const size_t parts = std::max<size_t>(1, (text.size() + PART - 1) / PART);
	for (size_t i = 0; i < parts && i < 65535; i++) {
		const std::string piece = text.substr(i * PART, PART);
		NetPacketWriter packet(NETSRVMSG_MOD_MANIFEST);
		packet.writeUint16((uint16_t)i);
		packet.writeUint16((uint16_t)parts);
		packet.writeUint8((uint8_t)piece.size());
		packet.writeString(piece);
		serverLink->send(packet);
	}
}

void Client::sendTakeSeat(uint32_t playerId) {
	NetPacketWriter packet(NETSRVMSG_TAKE_SEAT);
	packet.writeUint32(playerId);
	serverLink->send(packet);
}

void Client::sendMapState(uint8_t state, const std::string& hash) {
	serverLink->send(NetPacket(NetMaps::StatePacket(state, hash)));
}

void Client::sendLobbyRequest(const std::string& request) {
	NetPacketWriter packet(NETSRVMSG_LOBBY_REQUEST);
	packet.writeStringZ(request);
	serverLink->send(packet);
}

void Client::sendMessage(const std::string &msg) {
	NetPacketWriter packet(NETSRVMSG_TEST);
	// (a packet's room: the type and the zero besides; not cut in a character's middle)
	packet.writeStringZ(NetPacketWriter::cutUtf8(msg, NetPacketWriter::NET_MAX_PACKET_SIZE - 2));
	serverLink->send(packet);
}

void Client::sendCommand(ClientGameObject * obj, const Command * cmd, int assignmentMode, ClientGameObject *target, const Vector3 & destination, const Vector3& faceTo)
{
	NetPacketWriter packet(NETSRVMSG_COMMAND);
	packet.writeUint32(cmd->id);
	packet.writeUint32(obj->id);
	packet.writeUint8(assignmentMode);
	packet.writeUint32(target ? target->id : 0);
	packet.writeVector3(destination);
	packet.writeVector3(faceTo);
	serverLink->send(packet);
}

// NETCLIMSG_LOADING_STAGES after its type: the count (its top bit: the host waits for the players'
// loads), then each client's percentage, colour, whether it is this one, name
void Client::readLoadingRows(BinaryReader& br)
{
	const uint8_t countByte = br.readUint8();
	const uint8_t count = countByte & 0x7f;
	loadingWaitForOthers = (countByte & 0x80) != 0;
	loadingRows.clear();
	for (uint8_t k = 0; k < count; k++) {
		LoadingRow row;
		row.stage = br.readUint8();
		row.colour = br.readUint8();
		row.own = br.readUint8() != 0;
		row.name = br.readStringZ();
		loadingRows.push_back(std::move(row));
	}
	// (each row's percentage: printed when one crosses a quarter, or the rows change)
	std::string rows, quarters;
	for (const LoadingRow& r : loadingRows) {
		rows += " [" + r.name + (r.own ? " (own)" : "") + " colour " + std::to_string(r.colour) + " percent " + std::to_string(r.stage) + "]";
		quarters += r.name + std::to_string(r.colour) + ":" + std::to_string(r.stage / 25) + ";";
	}
	static std::string printedQuarters;
	if (quarters != printedQuarters) {
		printedQuarters = quarters;
		printf("LOADING rows:%s\n", rows.c_str());
	}
}

// The newest rows waiting in the queue, read now (the loading frames, while this client is busy
// loading and doesn't read its messages); the queue keeps them, read again in order later
void Client::peekLoadingRows()
{
	std::string data;
	if (!serverLink || !serverLink->peekLast(NETCLIMSG_LOADING_STAGES, data))
		return;
	BinaryReader br(data);
	br.readUint8(); // (the type)
	readLoadingRows(br);
}

void Client::sendLoadingStage(int stage)
{
	if (!serverLink)
		return;
	NetPacketWriter packet(NETSRVMSG_LOADING_STAGE);
	packet.writeUint8((uint8_t)stage);
	serverLink->send(packet);
}

void Client::sendPauseRequest(uint8_t pauseState)
{
	NetPacketWriter packet(NETSRVMSG_PAUSE);
	packet.writeUint8(pauseState);
	serverLink->send(packet);
}

void Client::sendStampdown(const GameObjBlueprint * blueprint, ClientGameObject * player, const Vector3 & position, bool sendEvent, bool inGameplay,
	const Vector3 & orientation)
{
	NetPacketWriter msg(NETSRVMSG_STAMPDOWN);
	msg.writeUint32(blueprint->getFullId());
	msg.writeUint32(player->id);
	msg.writeVector3(position);
	uint8_t flags = 0;
	flags |= sendEvent ? 1 : 0;
	flags |= inGameplay ? 2 : 0;
	msg.writeUint8(flags);
	// last, so that recordings from before (without it) still read
	msg.writeVector3(orientation);
	serverLink->send(msg);
}

void Client::sendStartLevelRequest()
{
	serverLink->send(NetPacketWriter(NETSRVMSG_START_LEVEL));
}

const Client::Disguise* Client::disguiseFor(CommonGameObject* obj)
{
	if (disguises.empty() || !obj)
		return nullptr;
	auto it = disguises.find(obj->id);
	if (it == disguises.end() || it->second.unmasked)
		return nullptr;
	CommonGameObject* me = clientPlayer.get();
	CommonGameObject* owner = obj->getPlayer();
	// spectators and the object's own side see it as it is
	if (!me || !owner || owner == me || getDiplomaticStatus(owner, me) == 0)
		return nullptr;
	return &it->second;
}

void Client::addNotice(const std::string& key, uint32_t player)
{
	notices.push_back({ key, player, (uint32_t)SDL_GetTicks() });
	if (notices.size() > 6)
		notices.erase(notices.begin());
}

void Client::sendDiplomaticStatus(uint32_t player, int status)
{
	NetPacketWriter msg(NETSRVMSG_DIPLOMATIC_STATUS);
	msg.writeUint32(player);
	msg.writeUint8((uint8_t)(int8_t)status);
	serverLink->send(msg);
}

void Client::sendDiplomaticOffer(uint32_t player, int status)
{
	NetPacketWriter msg(NETSRVMSG_DIPLOMATIC_OFFER);
	msg.writeUint32(player);
	msg.writeUint8((uint8_t)(int8_t)status);
	serverLink->send(msg);
}

void Client::sendPatrol(CommonGameObject* obj, bool more, const Vector3& point)
{
	NetPacketWriter msg(NETSRVMSG_PATROL);
	msg.writeUint32(obj->id);
	msg.writeUint8(more ? 1 : 0);
	msg.writeVector3(point);
	serverLink->send(msg);
}

void Client::sendTribute(uint32_t player, int item, float amount)
{
	NetPacketWriter msg(NETSRVMSG_TRIBUTE);
	msg.writeUint32(player);
	msg.writeUint16((uint16_t)item);
	msg.writeFloat(amount);
	serverLink->send(msg);
}

void Client::setGameTextWindowPage(int gtwIndex, int page)
{
	SoundPlayer::getSoundPlayer()->stopSoundsOf(GameTextWindowSoundOwner(gtwIndex));
	const auto& pages = gameSet->gameTextWindows[gtwIndex].pages;
	if (page < 0 || page >= (int)pages.size()) {
		gtwStates[gtwIndex] = -1;
		return;
	}
	gtwStates[gtwIndex] = page;
	if (page + 1 >= (int)pages.size())
		gtwReadAll.insert(gtwIndex);
	const auto& snd = pages[page].activationSound;
	if (!snd.empty()) {
		SoundPlayer::getSoundPlayer()->soundOwner = GameTextWindowSoundOwner(gtwIndex);
		SoundPlayer::getSoundPlayer()->playSound(snd);
		SoundPlayer::getSoundPlayer()->soundOwner = 0;
	}
}

void Client::sendGameTextWindowButtonClicked(int gtwIndex, int buttonIndex)
{
	NetPacketWriter msg(NETSRVMSG_GAME_TEXT_WINDOW_BUTTON_CLICKED);
	msg.writeUint32(gtwIndex);
	msg.writeUint32(buttonIndex);
	serverLink->send(msg);
}

void Client::sendCameraPathEnded(int camPathIndex)
{
	NetPacketWriter msg{ NETSRVMSG_CAMERA_PATH_ENDED };
	msg.writeUint32(camPathIndex);
	serverLink->send(msg);
}

void Client::sendGameSpeedChange(float nextSpeed)
{
	NetPacketWriter msg{ NETSRVMSG_CHANGE_GAME_SPEED };
	msg.writeFloat(nextSpeed);
	serverLink->send(msg);
}

void Client::sendTerminateObject(ClientGameObject* obj)
{
	NetPacketWriter msg{ NETSRVMSG_TERMINATE_OBJECT };
	msg.writeUint32(obj->id);
	serverLink->send(msg);
}

void Client::sendBuildLastStampdownedObject(ClientGameObject* obj, int assignmentMode)
{
	NetPacketWriter msg{ NETSRVMSG_BUILD_LAST_STAMPDOWNED_OBJECT };
	msg.writeUint32(obj->id);
	msg.writeUint32(assignmentMode);
	serverLink->send(msg);
}

void Client::sendCancelCommand(ClientGameObject* obj, const Command* cmd)
{
	NetPacketWriter msg{ NETSRVMSG_CANCEL_COMMAND };
	msg.writeValues(obj->id, cmd->id);
	serverLink->send(msg);
}

void Client::sendEnvironmentDebug(const std::string& name, float value)
{
	NetPacketWriter msg{ NETSRVMSG_ENVIRONMENT_DEBUG };
	msg.writeFloat(value);
	msg.writeStringZ(name);
	serverLink->send(msg);
}

void Client::sendEnvironmentDebugAt(const std::string& name, const Vector3& at)
{
	NetPacketWriter msg{ NETSRVMSG_ENVIRONMENT_DEBUG };
	msg.writeFloat(0.0f);
	msg.writeStringZ(name);
	msg.writeFloat(at.x);
	msg.writeFloat(at.y);
	msg.writeFloat(at.z);
	serverLink->send(msg);
}

void Client::sendPutUnitIntoNewFormation(ClientGameObject* obj)
{
	NetPacketWriter msg{ NETSRVMSG_PUT_UNIT_INTO_NEW_FORMATION };
	msg.writeValues(obj->id);
	serverLink->send(msg);
}

void Client::sendCreateNewFormation()
{
	NetPacketWriter msg{ NETSRVMSG_CREATE_NEW_FORMATION };
	serverLink->send(msg);
}

void Client::sendSetBuildingSpawnedUnitOrderToTarget(ClientGameObject* obj, int commandIndex, ClientGameObject* target)
{
	NetPacketWriter msg{ NETSRVMSG_SET_BUILDING_SPAWNED_UNIT_ORDER_TO_TARGET };
	msg.writeValues(obj->id, commandIndex, target->id);
	serverLink->send(msg);
}

void Client::sendSetBuildingSpawnedUnitOrderToDestination(ClientGameObject* obj, int commandIndex, Vector3 destination, Vector3 faceTo)
{
	NetPacketWriter msg{ NETSRVMSG_SET_BUILDING_SPAWNED_UNIT_ORDER_TO_DESTINATION };
	msg.writeValues(obj->id, commandIndex, destination, faceTo);
	serverLink->send(msg);
}

ClientGameObject * Client::createObject(const GameObjBlueprint * blueprint, uint32_t id)
{
	ClientGameObject *obj = new ClientGameObject(id, blueprint);
	assert(idmap[id] == nullptr);
	idmapSet(id, obj);
	return obj;
}

void ClientGameObject::markForest()
{
	forestDirty = true;
	if (blueprint && blueprint->clientStillGroups && Client::instance)
		Client::instance->forestMarks.push_back(id);
}

bool Client::needsTick(const GameObjBlueprint* bp)
{
	return bp && (bp->perpendicularToLandscape || !bp->soundFromAnimations.empty());
}

void ClientGameObject::updatePosition(const Vector3& newposition)
{
	// TODO: Generalize with server equivalent instead of duplicating code
	Client* prog = Client::instance;
	markForest();
	Vector3 oldposition = position;
	position = newposition;
	if (prog->tiles) {
		int trnNumX, trnNumZ;
		std::tie(trnNumX, trnNumZ) = prog->terrain->getNumPlayableTiles();
		int tx = static_cast<int>(position.x / 5.0f), tz = static_cast<int>(position.z / 5.0f);
		int newtileIndex;
		if (tx >= 0 && tx < trnNumX && tz >= 0 && tz < trnNumZ)
			newtileIndex = tz * trnNumX + tx;
		else
			newtileIndex = -1;
		if (newtileIndex != tileIndex) {
			int prevtileIndex = tileIndex;
			tileIndex = newtileIndex;
			if (prevtileIndex != -1) {
				auto& vec = prog->tiles[prevtileIndex].objList;
				vec.erase(std::find(vec.begin(), vec.end(), this->id));
			}
			if (newtileIndex != -1) {
				prog->tiles[newtileIndex].objList.push_back(this->id);
			}
			updateOccupiedTiles(oldposition, orientation, newposition, orientation);
		}
	}
}

void ClientGameObject::updateOccupiedTiles(const Vector3& oldposition, const Vector3& oldorientation, const Vector3& newposition, const Vector3& neworientation)
{
	Client::instance->updateOccupiedTiles(this, oldposition, oldorientation, newposition, neworientation);
}
