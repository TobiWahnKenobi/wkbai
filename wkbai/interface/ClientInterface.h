// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once
#include <optional>
#include "FrontEnd.h"

#include "../AgentUi.h"
#include "ClientDebugger.h"
#include "../scene.h"
#include <ctime>
#include "../GameObjectRef.h"
#include "../Language.h"
#include "FogOfWar.h"
#include "GameChronicle.h"
#include "ReplayView.h"
#include "../gfx/Forest.h"
#include "../client.h"
#include <deque>
#include <list>
#include <functional>
#include <memory>

struct Server;
#include <unordered_set>

struct Client;
struct TerrainRenderer;
struct IRenderer;
struct SceneRenderer;
struct ClientGameObject;
struct CommonGameObject;

// What the lower left panel shows for a selected object. PanelSubjects: the figures in its picture,
// the object itself, or for a formation one member of each type (the first of each, by id, so they
// don't flicker), in the order their types came in. PanelSubject: whose hit points, name and stats
// it shows, the object itself or the member of a formation of one type; a formation of several
// types itself (no stats or names apply to it, the user's wish). A formation's own blueprint has no
// model and no hit points, and the panel stayed empty (the user's report, 2026-11-22, after clicks
// on members came to select the formation).
std::vector<const CommonGameObject*> PanelSubjects(const CommonGameObject* obj);
const CommonGameObject* PanelSubject(const CommonGameObject* obj);
struct GameObjBlueprint;
struct Command;
struct ParticleContainer;
struct WndCursor;

// The commands the selected objects offer on a target (the hovered object, nullptr: the ground)
// whose cursor shows, in the order they are offered, each with its cursor. The first is the
// hover cursor's and the right-click's (Tab steps through the others).
std::vector<std::pair<WndCursor*, Command*>> FindCursorCommands(Client* client, const std::vector<ClientGameObject*>& selection, ClientGameObject* target);
struct PSCache;
struct ParticleRenderer;
struct TerrainSpriteContainer;
struct TerrainSpriteRenderer;

struct ClientInterface {
	Client *client;
	IRenderer *gfx;
	TerrainRenderer *terrainRenderer;
	SceneRenderer *sceneRenderer;
	struct DiligentSkyRenderer* skyRenderer = nullptr;
	ClientDebugger debugger;
	Scene *scene;
	ParticleContainer* particlesContainer;
	PSCache* psCache;
	ParticleRenderer* particleRenderer;
	TerrainSpriteContainer* terrainSpriteContainer;
	TerrainSpriteRenderer* terrainSpriteRenderer;

	void iter();
	// A frame with the loading screen alone (LoadingProgress's pump, and while the local server
	// loads): drawn from the work that blocks the main thread, between frames
	void loadingFrame();
	void render();

	void updateTerrain();
	// playing a recording: everything shown (no fog of war), the commands ignored by the server,
	// no command panels; its playback controls and its events on the screen and the minimap.
	// replayServer: the server playing it (in this program), for the controls
	bool replayMode = false;
	Server* replayServer = nullptr;
	ReplayView replayView;
	// heights changed by the server (buildings levelling the ground): the terrain renderer is
	// refreshed, at most every 250 ms
	bool terrainHeightsChanged = false;
	// and which of the map's vertices since, by blocks of HEIGHT_BLOCK x HEIGHT_BLOCK (the
	// buildings far apart: each block drawn anew on its own, not all between them)
	static constexpr int HEIGHT_BLOCK = 16;
	std::vector<uint8_t> heightBlockMarked;
	std::vector<uint32_t> heightBlocks;
	int heightBlocksAcross = 0;
	void heightChanged(int x, int z, int verticesAcross, int verticesDown) {
		terrainHeightsChanged = true;
		const int across = (verticesAcross + HEIGHT_BLOCK - 1) / HEIGHT_BLOCK, down = (verticesDown + HEIGHT_BLOCK - 1) / HEIGHT_BLOCK;
		if (heightBlocksAcross != across || heightBlockMarked.size() != (size_t)across * down) {
			heightBlocksAcross = across;
			heightBlockMarked.assign((size_t)across * down, 0);
			heightBlocks.clear();
		}
		const uint32_t b = (uint32_t)((z / HEIGHT_BLOCK) * across + x / HEIGHT_BLOCK);
		if (b < heightBlockMarked.size() && !heightBlockMarked[b]) {
			heightBlockMarked[b] = 1;
			heightBlocks.push_back(b);
		}
	}
	// the host's water design came (Client, NETCLIMSG_HOST_DATA): the water made again
	bool waterDesignChanged = false;
	uint64_t terrainHeightsRefreshed = 0;

	ClientInterface(Client *client, IRenderer *gfx) : client(client), gfx(gfx), terrainRenderer(nullptr),
		sceneRenderer(nullptr), debugger(client, this), scene(nullptr), particlesContainer(nullptr), psCache(nullptr),
		particleRenderer(nullptr), uiTexCache(gfx), terrainSpriteContainer(nullptr), terrainSpriteRenderer(nullptr) {}
	~ClientInterface(); // (the key bindings' cheat gate let go)

	const GameObjBlueprint *stampdownBlueprint = nullptr;
	// the walls the building being placed would take down (its plan's toRemove, last frame's):
	// not drawn while it is placed, as in WKB.exe
	std::vector<uint32_t> stampdownHidden;
	// the refusal shown at the cursor while placing (the original's red box), empty: none
	std::string stampdownRefusal;
	void drawStampdownRefusal();
	CliGORef stampdownPlayer;
	// the building being placed turned by quarters (0 to 3), with [ and ] as in WKB.exe; back to
	// 0 on every pick, the same building again too, as in WKB.exe (0x6535da); stampdownTurnedFor
	// (the one it was turned for) also catches a pick made elsewhere
	int stampdownQuarter = 0;
	const GameObjBlueprint* stampdownTurnedFor = nullptr;
	Vector3 stampdownOrientation() const;
	bool sendStampdownEvent = false;
	bool stampdownFromCommand = false;
	std::unordered_set<CliGORef> selection;
	TextureCache uiTexCache;

	// Set by the game's owner: the in-game menu pauses a single-player game
	bool singlePlayer = false;
	// The player chose to leave the game from the in-game menu: "exit_to_menu", "restart" or
	// "start" (load the save game leaveArg); the game loop then ends
	std::string leaveAction, leaveArg;
	bool wantsToLeave() const { return !leaveAction.empty(); }
	// Set by the game's owner when it can save the game (single player): saves it under a name
	// ("Save_Games\\<name>.sav" in the user folder), returns whether it worked
	std::function<bool(const std::string& name)> saveGame;
	// The map editor (interface/MapEditor.cpp): F8 in single player, or on from the start when the
	// menu's Map Editor opens a level
	bool editorOn = false;
	// F8 turns the map editor on and off: only when the game was started as the map editor (the
	// menu's Map Editor), not in a game or a replay
	bool editorAllowed = false;
	// Runs code on the server while its thread is held (set by the game's owner; without it, e.g.
	// as a multiplayer guest, there is no editor)
	std::function<void(const std::function<void(Server&)>&)> withServer;
	// a lockstep game: what it waits for ("Waiting for Bob... 5 s"), drawn at the top; empty: nothing
	std::function<std::string()> lockstepWaiting;
	// a lockstep game that stopped: why (empty while it plays), and whether this computer can
	// join it again (the host dropped it); a window offers "Join again" (leaveAction "rejoin")
	std::function<std::string(bool*)> lockstepStopped;
	// The keys that amount to cheating (F1 the server's window, F2 the client's debugger, F9 the
	// environment's panel): in single player with the game setting cheat mode on only (the lobby's,
	// kept by the save game), in the map editor, or in a test run; never in a replay
	bool cheatKeysAllowed() const;
	// the fog of war is drawn: a game with a player, not Clear Fog Of War, the player's game not over
	bool fogOfWarOn() const;
	// the statistics (F6) and the timeline (F7) show every player and every event: a replay, a
	// spectator, and a player whose game is over (won or lost, still in the game)
	bool showsEveryone() const;
	// The game text windows showing and the mission objectives, given to the menu script that
	// draws them (FrontEnd::setGameWindows/setObjectives); a button of a window pressed there
	void updateGameWindows(struct FrontEnd* frontEnd);
	void gameWindowButton(int gtwIndex, int buttonIndex);
	// the diplomacy windows (diplomacyView, the windows' requests) and an AI General's message
	// text with its values
	FrontEnd::Diplomacy diplomacyView();
	void diplomacyRequest(const std::string& action, const std::string& arg);
	std::string chatDisplayText(const std::string& key, const std::vector<float>& values);
	// the selection keys (Hot Keys.cpp) and their pings on the minimap (where, SDL ticks)
	void hotKeySelect(const char* finderName);
	// Home: the camera to the next of the last four warnings' places (Client::warningPlaces)
	void lastWarning();
	std::vector<std::pair<Vector3, uint32_t>> minimapPings;
	std::optional<Vector3> hotKeyCameraTarget;
	// A right-click command to the selection (units spread around the place, buildings' rally
	// points); faceTo: where the units face at the end (x < 0: nowhere). Shift queues it (DO_LAST),
	// Ctrl puts it first (DO_FIRST), as g_modShift/g_modCtrl say.
	void sendRightClickCommand(Command* rightClickCommand, ClientGameObject* nextSelectedObject, const Vector3& peapos, const Vector3& faceTo);
	// The order flags (Flags\Way_Point1 and the others): one per ground point a unit is still
	// sent to, queued points too. updateOrderFlags drops the points the units reached (each
	// frame, before drawing); orderFlagCount: the flags standing now.
	void updateOrderFlags();
	int orderFlagCount() const { return (int)orderFlags.size(); }
private:
	bool firstFrame = true;
	// the map editor: its state, its mouse input (before the game's; true when it used the
	// click), its window, and the terrain shown again after its heights changed
	struct EditorState;
	std::shared_ptr<EditorState> editor;
	bool editorInput(const Vector3& cursor);
	// test runs: "benchmark": { ..., "editorTest": true } paints, places and saves by itself
	void editorTestStep(Vector3& cursor);
	// "benchmark": { "editorMode": "players" }: the editor open in that mode (for screenshots)
	void editorOpenMode(const std::string& mode);
	// Save map: wkbai's map folder saved\Maps\<name>.wkbai (MapFolder.h: the strokes into its
	// hand layers), or with the setting "editorSaveFormat": "original" the original's files
	// (editorSaveOriginal: Maps\<name>\<name>.bcm and Save_Games\<name>.lvl)
	// the map's latitude in the editor: a slider, the sun's path and the day's length (MapEditor.cpp)
	void editorLatitude();
	// the map's climate in the editor: the class, what the tiles say, the year (MapEditor.cpp)
	void editorClimate();
	bool editorSave(const std::string& name);
	bool editorSaveOriginal(const std::string& name);
	// test runs: "benchmark": { ..., "editorFolderTest": { "at": [x, z], "save": name } }: a raise
	// stroke there, saved into the map folder, the hand layer read back and compiled again
	void editorFolderTestStep(Vector3& cursor);
	// for the original game: the map saved, then saved\Export\<name>.bcp (the map, and the level
	// as replaceLevel, a built-in skirmish level's file, unless empty) and <name>.sav (Load Game)
	bool editorExport(const std::string& name, const std::string& replaceLevel);
	void editorUndo();
	void editorRedo();
	// one step taken back (or done again): the state it replaces goes onto the other list
	void editorStep(bool redo);
	// the Objects mode's Select tool: the selection grabbed to follow the cursor, turned, or
	// removed (undoably)
	void editorGrab();
	void editorTurn(float degrees);
	void editorDeleteSelection();
	// one selected object's name, owner and items, changed on the server (undoably)
	void editorProperties();
	// the Scripts mode: the level's game set file (its scripts) and the objects in each alias
	void editorScripts();
	// what may keep the level from playing: players without a start camera or without objects
	std::vector<std::string> editorCheck();
	// Live map authoring over the agent-control socket (step 17.8, interface/MapEditorAuthor.cpp):
	// author.heights, paint, water, place, remove, move, check, save, undo, redo, view, state; each
	// change one undo step of the editor's. Where cheats work (the map editor, single player with
	// cheat mode, test runs).
	nlohmann::json authorOp(const nlohmann::json& req);
	// author.view: a camera held until released ([x, y, z], [pitch, yaw])
	bool authorViewHeld = false;
	Vector3 authorViewPosition, authorViewOrientation;
	void editorWindow();
	void editorZones();
	// the Water mode's water design (WaterDesign.h): its panel, and the renderers' water made
	// again from it
	void editorWaterDesign();
	void applyWaterDesign();
	// the Regions mode: the timeline's named map regions (chronicle.regions)
	void editorRegions();
	void editorBlankMap();
	// a new map of another size (playable tiles), saved under the name and opened in the editor
	bool editorNewMap(const std::string& name, int width, int height);
	// the terrain renderer updated after an edit of the heights (or of the tiles), or made again
	void rebuildTerrainRenderer(bool tiles = false);
	// a new terrain renderer for client->terrain, with Extend map as set (not in the map editor)
	TerrainRenderer* makeTerrainRenderer();
	int wantedExtendTiles() const;
	int wantedFarRings() const;
	// the lakes set on the client and the server, their water filled again and shown (the map editor)
	void setLakes(const std::vector<Vector3>& lakes, const std::vector<uint8_t>& bits);
	// The menu's "save" request: saves (saveGame) and tells the menu
	void saveRequested(const std::string& name);
	bool toggleObjectivesRequested = false; // the objectives button or key, for updateGameWindows
	int toggleDiplomacyRequested = -1;      // a diplomacy window's top-bar button (0-2)
	// a formation's right-drag: the move waits for the button's release, facing the drag
	struct FormationDrag {
		bool active = false;
		Vector3 start;
		Command* command = nullptr;
	} formationDrag;
	// a wall's right-drag: a line of pieces from where it was pressed to where it is released,
	// as the original lays a run of wall in one go (the play test: only one by one)
	struct WallDrag {
		bool active = false;
		Vector3 start;
	} wallDrag;
	bool benchWallHeld = false; // test runs ("wallDrag"): the right button held
	// the pieces of a wall line from the press's tile to the cursor's: a run along the longer
	// axis, then, when the cursor is off that line, the family's Corner Out where it turns and a
	// second run to the cursor's tile (an L, its corner's arms along both runs and the runs'
	// outsides away from the L's inside, as a city's ring lays them). In a straight run each
	// piece runs along the line (one tile: the [ ] turn).
	struct WallPiece {
		const GameObjBlueprint* blueprint;
		Vector3 position;
		Vector3 orientation;
	};
	std::vector<WallPiece> wallLine(const Vector3& from, const Vector3& to) const;
	// what the player's units see (darker elsewhere, enemy characters hidden there)
	FogOfWar fogOfWar;
	// the peasant activity interface over the minimap: -1 closed, 0 the idle bar, 1 all five
	// (benchmark "peasantActivity" sets it for screenshots)
	int peasantActivityMode = -1;
	// the top bar's Settings button asked for the in-game menu (opened the next frame)
	bool openMenuRequested = false;
	// the original's loading screen over everything until the level has been drawn for a while:
	// one of Loading Screen 1-9 (random, as WKB.exe 0x706300), the player's stage of 8 with its
	// bar, and a tip ("Words of Wisdom")
	// (countFrame: a game frame, counted toward the first frames; not a loadingFrame)
	void drawLoadingScreen(bool countFrame = true);
	// the loading screen's test screenshots ("benchmark": { "loadingScreenshots": [percent, ...] })
	void loadingScreenshots();
	size_t loadingShotsTaken = 0;
	bool languageLoaded = false; // (the first frame's, or the first loading frame's)
	// the level's models and their renderer made before the frame (with the loading screen
	// moving): the model shaders, the game set's models, textures and GPU buffers
	void prepareLevelBeforeFrame();
	// the game's statistics (F6) and its timeline of events (F7)
	GameChronicle chronicle;
	bool statisticsOpen = false, timelineOpen = false;
	// the wind's gauge on the HUD (Wind.h; the option "windGauge", on by default; only while the
	// lobby's wind blows): where it blows from and to, turned with the camera, and how strong
	void drawWindGauge();
	int timelineShownCount = 0; // the chronicle's entries last frame (it follows new ones)
	// the environment's debug panel (F9, single player): day and night, seasons, weather by hand
	bool environmentDebugOpen = false;
	void drawEnvironmentDebug();
	// the F2 debugger's ambience tests: their tool (0 none, 1 a small wildfire, 2 a big one, 3 a
	// lightning strike) acts where the map is clicked
	int ambienceTool = 0;
	void drawAmbienceDebug();
	bool frameTimingsOpen = false; // the frame-time window (Ctrl+F12)
	void drawFrameTimings();
	int statisticsShown = 0; // the graph: food, wood, gold, peasants, soldiers, buildings
	void drawChronicle();
	int selectPeasantsByActivity(int row);
	// control groups 0-9 (Ctrl+digit stores, digit selects, twice centres the camera); per game
	std::unordered_set<CliGORef> controlGroups[10];
	int lastGroupRecalled = -1;
	uint64_t lastGroupRecallTicks = 0;
	void controlGroupKeys();
	// the selected (or hovered) character in the selection window, turning (after the HUD)
	void drawSelectionPortrait();
	// a selected formation's shape pad fills the selection window (ClientUIScript.lua)
	bool formationPadShown() const;
	// the lower left panel, its stained-glass window as refracting glass with enhanced graphics
	void drawStainedGlassPanel(int x, int y, int w, int h);
	std::vector<void*> glassFrames;
	const void* loadingFor = nullptr; // the level it was shown for (nullptr: before any)
	int loadingScreenIndex = 0, loadingTip = 0, framesWithLevel = 0;
	int loadingStage = 0;
	int loadingPercentSent = -1; // (to the server, for the other players' loading screens)
	uint64_t loadingWaitStarted = 0; // (SDL ticks: loaded, waiting for the other players)
	bool loadingDone = false;
	bool clockReported = false; // the clock printed at the first frame played (CLOCK)
	// a right-drag faces the units once the mouse is this far from the press (WKB.exe 0x64db18: 2.5 m)
	static constexpr float FORMATION_DRAG_MIN = 2.5f;
	// Multiplayer chat: Enter opens a line to type, Enter sends it (to everyone, or with Tab to the
	// allies only), Esc closes it; the messages show for a while at the top left
	void chatFrame(); // the keys and the messages
	void chatDraw();
	bool chatOpen = false, chatFocus = false;
	bool chatAllies = false; // the line goes to the allies only (Tab switches; kept for the next line)
	char chatInput[200] = {};
	size_t chatSeen = (size_t)-1; // client->chatMessages shown so far (at first: the lobby's, not shown)
	std::vector<std::pair<std::string, uint32_t>> chatLines; // a message, when it came (SDL ticks)
	std::string chatScreenshot; // test runs ("lobbyTest" "gameScreenshot"): saved at this frame's end
	bool menuPausedGame = false;
	// a multiplayer game's pause (Client::PauseInfo): the line under the top panel ("Paused by
	// Bob: 3:12 of their pause time left"; a refused key's notice for 5 s), "" none
	std::string pauseLineText();
	std::string pauseNotice;
	uint32_t pauseNoticeAt = 0;
	int camrotoffx, camrotoffy;
	float camrotorix, camrotoriy;
	bool camroton = false;
	int numObjectsDrawn = 0;
	int framesPerSecond = 0, nextFps = 0;
	time_t lastfpscheck = 0;
	Vector3 rayDirection;
	CliGORef nextSelectedObject;
	// agent control's view of this game (AgentUi::World), set up at the first frame
	AgentUi::World agentWorld;
	struct WndCursor* shownCursor = nullptr; // the cursor shown last
	void setUpAgentWorld();
	// wkbai's unit history: the heroes drawn this frame, their names to be shown over their heads
	// (the setting "showHeroNames"), and where (the top of the model)
	struct HeroLabel { uint32_t id; Vector3 top; };
	std::vector<HeroLabel> heroLabels;
	// a minimap click without Camera Snapping: the camera's way still to go, the last step's tick
	Vector3 minimapGlide;
	uint32_t minimapGlideTick = 0;
	// the names over the heroes' heads, the tooltip of the unit under the mouse
	void drawUnitHistoryOverlay();
	CliGORef nextSelectedObjectByMesh, nextSelectedObjectBySphere;
	float nextSelObjDistanceByMesh = 0.0f, nextSelObjDistanceBySphere = 0.0f;
	Language lang;
	std::deque<SceneEntity> attachSceneEntities;
	// Extend map's trees (ExtendMap.h): the level's own tree models as seen (with their size and
	// season flags), and an entity per tree, made once those are known
	// (broadleaf: bare in winter as the map's own, height: its model's, for the leafless one's size)
	struct ExtTreeModel { Model* model; float scale; uint32_t flags; bool broadleaf; float height; bool leafKind = false; };
	std::vector<ExtTreeModel> extTreeModels;
	std::vector<SceneEntity> extTreeEntities;
	// per entity: its leafy and its bare look (a broadleaf tree's), its id for when it drops its
	// leaves, and its snowy look (the fir Pine04's, SnowyFirModel; null for the others)
	struct ExtTreeLook { Model* leafy; Matrix leafyTransform; Model* bare; Matrix bareTransform; uint32_t flags; uint32_t id; Model* snowy = nullptr; bool leafKind = false; };
	std::vector<ExtTreeLook> extTreeLooks;
	const void* extTreesFor = nullptr; // the tree list and model count the entities were made for
	size_t extTreesModels = 0;
	// the map's trees as counted (each once): where each stands and its model (an index into
	// extTreeModels); the far trees take their models by the mix of the map's trees nearest to
	// them, once the count has stayed the same for a while (extTreesSamples: as made for)
	struct ExtTreeSample { float x, z; uint32_t model; };
	std::vector<ExtTreeSample> extTreeSamples;
	std::unordered_set<uint32_t> extTreeCounted;
	size_t extTreesSamples = 0, extTreesSamplesSeen = 0;
	int extTreesQuiet = 0;
	// with the forest: their slots (their owners EXT_TREE_ID_BASE + their index; forestEnd leaves
	// them), and the forest, tree list and model count they were taken for
	static constexpr uint32_t EXT_TREE_ID_BASE = 0xA0000000u, EXT_TREE_ID_LIMIT = 0x10000000u;
	std::vector<uint32_t> extForestSlots;
	uint32_t extForestGen = 0;
	const void* extForestFor = nullptr;
	size_t extForestModels = 0;
	bool extTreesCounted = false;
	void drawExtendedTrees();
	void dropExtendedTrees();
	void freeExtendedTreeSlots();
	// The forest (gfx/Forest.h): the still trees, their look worked out once and checked each
	// frame, drawn by the enhanced renderer from GPU buffers (it gets it in its ShadowEnvironment).
	// On with the enhanced renderers on Diligent, off in dev mode.
	Forest forest;
	bool forestOn = false;
	uint32_t forestGen = 1;            // ClientGameObject::forestGen: slots of this forest
	uint64_t forestFrame = 0;          // counts the frames the forest was kept
	uint64_t forestSettings = 0;       // what the looks depend on (a change starts a new forest)
	std::vector<uint64_t> forestSeen;  // per slot: the frame its tree was last visited
	std::vector<uint32_t> forestOwner; // per slot: its tree's id (0: free)
	std::vector<uint32_t> forestFree;  // empty slots
	std::vector<uint32_t> forestLifted; // slots taken out for this frame (hovered: drawn unshaded)
	int forestWorkedItem = -1;         // "I'm Being Worked at": a worked tree shakes (animated)
	const void* forestWorkedOf = nullptr;
	// the frame's start (a new forest when its settings changed) and its end (slots of trees
	// that weren't visited are freed; hovered trees are lifted out)
	void forestBegin();
	void forestEnd();
	// drawObject: a tree in the forest (or a fog of war's tree ghost) that hasn't changed (true:
	// nothing else to do for it but its picking); its slot given back
	bool forestStill(ClientGameObject* obj, bool remembered);
	void forestRelease(ClientGameObject* obj);
	uint32_t forestAlloc(uint32_t owner); // a free slot (or a new one) for this owner
	// the trees to look at again this frame (ClientGameObject::forestDirty set for them in
	// forestBegin: the selected ones and those under a building being placed, last frame's too);
	// all of them after a colour change (Client::forestEpoch)
	std::vector<uint32_t> forestMarked;
	bool forestAllDue = false;
	uint32_t forestDueMask = 0, forestDuePhase = 0; // this frame's share looked at in full
	uint32_t forestEpochSeen = 0;
	// Groups of still trees (a parent's children of one blueprint, e.g. the level's 10,000
	// Deciduous Trees): when every one of them is in the forest and unchanged, or hidden by the
	// fog of war's tree memory, but for a few (loose: being cut, not renderable), and nothing of
	// the group changed since (its blueprint's clientChanges, the forest's members, the
	// settings), the drawing and the minimap don't go through its objects: their slots are
	// marked seen from this list (and this frame's due share drawn one by one), the minimap's
	// dots are in the forest's picture; the loose ones drawn and dotted one by one.
	struct ForestGroup {
		const GameObjBlueprint* bp = nullptr;
		uint32_t changes = 0, gen = 0;
		uint64_t members = 0;
		size_t size = 0;
		bool fog = false, still = false;
		std::vector<ClientGameObject*> loose; // (at most LOOSE_MAX)
		uint64_t skippedFrame = 0; // the drawing passed over it in this frame
		std::vector<uint32_t> slots;
		std::vector<ClientGameObject*> objs;
	};
	static constexpr size_t LOOSE_MAX = 64;
	std::unordered_map<const void*, ForestGroup> forestGroups;
	uint64_t forestMembers = 1; // raised when a tree leaves the forest (forestRelease, forestEnd, a new forest)
	uint64_t forestPassedGroups = 0, forestPassedTrees = 0, forestPassFrames = 0; // test runs' log
	ForestGroup* forestGroupStill(const std::vector<CommonGameObject*>& group);
	void forestGroupLearn(const std::vector<CommonGameObject*>& group);
	// after the drawing's walk: the objects marked (Client::forestMarks) in groups it passed over,
	// drawn one by one; a group with one no longer still learned again next frame
	void forestDrawMarked();
	void forestGroupCheck(ClientGameObject* obj) {
		if (!(forestHas(obj) && !obj->forestDirty))
			obj->blueprint->clientChanges++;
	}
	// The picking of the forest's trees (forestPick, after the drawing): a grid of the slots by
	// their spheres' centres, FOREST_CELL m a cell (the last cell: the trees too big for one),
	// gone through along the mouse's ray. Per slot: its object (as last put in), its cell, the
	// frame it was last looked at; per cell the same frame.
	static constexpr float FOREST_CELL = 32.0f;
	static constexpr int FOREST_GRID = 512; // (16 km: more than the largest map)
	std::vector<std::vector<uint32_t>> forestGrid;
	size_t forestGridEntries = 0;
	std::vector<ClientGameObject*> forestObj;
	std::vector<int32_t> forestSlotCell;
	std::vector<uint64_t> forestPickStamp, forestCellStamp;
	void forestGridPut(uint32_t slot, ClientGameObject* obj);
	void forestPick();
	ClientGameObject::ForestKey forestKeyOf(ClientGameObject* obj);
	// the mouse ray's and the selection box's tests of an object drawn (by its bounding sphere,
	// then its mesh)
	void pickObject(ClientGameObject* obj, Model* model, const Vector3* screen);
	bool forestHas(const ClientGameObject* obj) const {
		return obj->forestGen == forestGen && obj->forestSlot >= 0 && (size_t)obj->forestSlot < forest.trees.size()
			&& forestOwner[obj->forestSlot] == obj->id && !forest.trees[obj->forestSlot].hidden;
	}
	// test runs: "benchmark": { "burnBuildings": n } sets the n drawn buildings nearest the camera on fire (FireEffects.h)
	void drawBenchmarkFires();
	// the trees a fire reached while watched: the buildings' flames in their crowns (Client::treeBurnStart)
	void drawBurningTrees();
	std::unordered_map<const AttachmentPoint*, Model*> attachmentModels; // the models of attachment points with a path
	std::vector<float>* gpuBlobShadows = nullptr; // this frame's blob shadows for the enhanced terrain renderer
	bool selBoxOn = false;
	int selBoxStartX, selBoxStartY, selBoxEndX, selBoxEndY;
	std::vector<CliGORef> nextSelFromBox;
	bool devMode = false;
	std::unordered_set<ClientGameObject*> highlightedObjects;

	// Minimap: terrain image of the current map, created on first use
	void* minimapTexture = nullptr;
	const void* minimapTerrain = nullptr;
	// the fog of war over the minimap, and the FogOfWar::version in it
	void* minimapFogTexture = nullptr;
	uint32_t minimapFogVersion = ~0u, minimapFogWidth = 0, minimapFogHeight = 0;
	// the forest's trees on the minimap: one picture of their dots, made again when the forest or
	// the shown categories changed (at most twice a second)
	void* minimapForestTexture = nullptr;
	uint64_t minimapForestVersion = 0;
	uint32_t minimapForestTick = 0, minimapForestCats = ~0u;
	int minimapForestSnow = 0; // (MinimapTreeSnow when its picture was made)
	int minimapForestW = 0, minimapForestH = 0;
	// Draws the minimap into the given screen rectangle (called from the HUD script);
	// returns true while the mouse is over it, a left click/drag moves the camera there
	bool drawMinimap(int x, int y, int w, int h);
	void drawSettingsWindow(bool* open);
	// The original's marker at the ground target of a right-click order: a new flag, its id
	uint32_t showOrderFlag(const Vector3& position, bool rallyPoint);
	struct OrderFlag {
		uint32_t id = 0;
		SceneEntity entity;
		uint64_t startTicks = 0; // SDL ticks (ms): a UI marker, independent of the game clock
		bool timed = true;       // no units sent there (a rally point, a patrol): 3 s
		bool held = false;       // a right-drag's flag: stands until the button is released
	};
	std::list<OrderFlag> orderFlags; // (a list: the scene keeps pointers to their entities)
	uint32_t nextOrderFlagId = 1;
	uint32_t dragFlagId = 0;         // the right-drag's flag, which its order then takes over
	// each unit's ground points still to reach, in order: the flag and its own destination there
	struct UnitWaypoint {
		uint32_t flagId;
		Vector3 destination;
	};
	struct UnitWaypoints {
		CliGORef unit;
		std::deque<UnitWaypoint> points;
		// its order as the server reports it: one seen since the points were given (a cancelled
		// order's "none" before the new one does not count), and since when it has had none
		bool sawOrder = false;
		uint64_t idleTicks = 0;
	};
	std::unordered_map<uint32_t, UnitWaypoints> unitWaypoints; // by unit id
	SceneEntity dragLineEntity; // a right-drag's Schematics\White_Line, from the flag towards the mouse
	std::deque<SceneEntity> rallyFlagEntities; // of the selected buildings, this frame
	// This frame's range circles: a band texture repeated around a circle on the ground
	struct RangeBand {
		void* tex;
		Vector3 centre;
		float radius;
	};
	std::vector<RangeBand> rangeBands;
	RBatch* rangeBandBatch = nullptr;
	void drawRangeBands();
	// This frame's footprint of the building being placed: each tile (playable tile coordinates)
	// red where it can't be built on, green where it can, on the ground as in the original
	struct FootprintTile {
		int x, z;
		bool ok;
	};
	std::vector<FootprintTile> footprintTiles;
	RBatch* footprintBatch = nullptr;
	void drawFootprintTiles();
	void applyCameraLimits();
	// The four mode buttons around the minimap, at the top-left corner of Bottom_Right_Panel.tga
	bool drawMinimapButtons(int panelX, int panelY);
	uint8_t minimapHiddenCategories = 0; // GameObjBlueprint::MINIMAP_* toggled off

	// remembered: a copy from FogOfWar::remembered, drawn as the building was last seen
	void drawObject(ClientGameObject* obj, bool remembered = false);
	// Loads every object's models and textures and creates their GPU resources once per level,
	// so that the first look at a part of the map doesn't stutter.
	void prewarmLevel();
	const void* prewarmedLevel = nullptr;
	std::unordered_set<Model*> prewarmedModels;
	int prewarmCountdown = 0;
	// (emitAlways: its particle points emit all through the model's loop, not only where its
	// animation turns them on; a burning tree's flames)
	void drawAttachmentPoints(SceneEntity* sceneEntity, uint32_t objid = 0, bool emitAlways = false);
};