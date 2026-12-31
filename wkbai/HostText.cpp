// wkbai - the host's, the spectator relay's and the map compiler's sentences in the player's language
// Licensed under the GNU General Public License 3

#include "HostText.h"
#include "Localization.h"
#include <algorithm>

// The host, the relay and the lockstep write their sentences in English, into packets, the log
// and the recordings, and keep doing so: another version's host, a relay and a player with
// another language all understand them. Only the screen shows them translated: a sentence is
// known by its pattern here, its {places} are taken out and put into the translation. One not
// known (a newer host's) shows as it came. tools/lang/status.py checks that each pattern's words
// are still in the sources that write them.
namespace {
	struct Line { const char* key; const char* english; };
	constexpr Line TrLine(const char* key, const char* english) { return { key, english }; }

	// the chat's lines from the host itself; what a player typed starts with "Name: " and matches none
	constexpr Line CHAT[] = {
		TrLine("host.joined", "{name} joined the game"),
		TrLine("host.watches", "{name} watches the game"),
		TrLine("host.ai-took-over", "{name}: an AI General took over"),
		TrLine("host.left-while-paused", "{name} left while the game was paused: the game goes on"),
		TrLine("host.pause-used-up", "{name}'s pause time is used up ({minutes} min in every {window}): the game goes on"),
		TrLine("host.agent-on", "[AGENT] {name}: agent control ON"),
		TrLine("host.agent-off", "[AGENT] {name}: agent control OFF"),
		TrLine("host.too-many-lines", "(Too many lines at once: wait a moment.)"),
		TrLine("host.out-of-sync-left", "{name} went out of sync with this game and left it"),
		TrLine("host.too-slow-left", "{name} held the game back too long and left it"),
		TrLine("host.game-stops", "The game stops: {reason}"),
		TrLine("host.spectators", "Spectators: {reason}"),
		TrLine("host.relay-shown-later", "(The game is shown {seconds} s late: it appears here once that long has passed.)"),
		TrLine("host.relay-game-ended", "The game ended: {reason}."),
	};

	// why a game stopped or a host or relay turned a player away, and what the game waits for (the
	// longer ones first where one starts as another)
	constexpr Line REASONS[] = {
		TrLine("host.join-again", "{reason}; join it again from the Multiplayer menu"),
		TrLine("host.join-again-colon", "{reason}: join it again from the Multiplayer menu"),
		TrLine("host.a-player", "A player"),
		TrLine("host.a-guest", "A guest"),
		TrLine("host.a-guest-waiting", "a guest"),
		TrLine("host.no-free-place", "The game is running and has no free place"),
		TrLine("host.no-place", "No place in the game"),
		TrLine("host.server-locked", "The server is locked"),
		TrLine("host.wrong-password", "Wrong password"),
		TrLine("host.no-agents", "This game allows no agent-controlled players; turn Options > Agent control off to join"),
		TrLine("host.unreadable", "Your game sent the host a message it can't read"),
		TrLine("host.no-mods", "This game allows no mods; disable {mods}"),
		TrLine("host.only-hosts-mods", "This game allows only the host's mods; disable {mods}"),
		TrLine("host.mods-differ", "Your mods differ from the host's: {reason}"),
		TrLine("host.mods-unusable", "The host's mods can't be used: {reason}"),
		TrLine("host.mods-not-compared", "the mods couldn't be compared (an older wkbai?)"),
		TrLine("host.mods-base-differs", "the game's own data (data.bcp) differs"),
		TrLine("host.mods-both", "the host's mods you lack (or have another version of): {mods}; your mods the host doesn't have: {extra}"),
		TrLine("host.mods-lacking", "the host's mods you lack (or have another version of): {mods}"),
		TrLine("host.mods-extra", "your mods the host doesn't have: {extra}"),
		TrLine("host.mods-order", "the mods are in another order"),
		TrLine("host.mods-none-allowed", "the host allows no mods"),
		TrLine("host.mods-too-many", "they have more than {n} files"),
		TrLine("host.mods-too-large", "they are over 4 GB"),
		TrLine("host.mods-disk", "{file} can't be written (is the disk full?)"),
		TrLine("host.build-older", "Your wkbai is older than the host's (it doesn't say which build it is); the host runs {version}"),
		TrLine("host.build-network", "Your wkbai can't play with the host's (network version {yours}, the host's {hosts})"),
		TrLine("host.build-version", "This game needs the host's wkbai version: yours is {yours}, the host's {hosts}"),
		TrLine("host.build-code", "This game needs the host's wkbai version: yours is built from the same source ({yours}) but its program code differs from the host's"),
		TrLine("host.build-identical", "This game needs a build identical to the host's ({hosts}); your copy's program code differs"),
		TrLine("host.map-too-large", "The host's map is too large to download ({n} MB)."),
		TrLine("host.map-cant-use", "The map that came can't be used."),
		TrLine("host.map-folder-name", "the host's map has a name that can't be a folder here"),
		TrLine("host.map-differs", "the map that came isn't the one the host offered (its files differ)"),
		TrLine("host.map-foreign-file", "the host's map has a file a map doesn't ({file})"),
		TrLine("host.map-not-compiled", "the host's map lacks its compiled files"),
		TrLine("host.map-cant-write-to", "can't write to {file}"),
		TrLine("host.map-cant-write", "can't write {file}"),
		TrLine("host.map-cant-move", "can't move the map into {file}: {why}"),
		TrLine("host.map-cant-take", "the host sent a map this computer can't take"),
		TrLine("host.map-parts", "the host's map came in parts that don't fit"),
		TrLine("host.map-compiling", "The map is still being compiled for the guests"),
		TrLine("host.map-waiting", "Waiting for the map at {names}"),
		TrLine("host.waiting-leaves", "Waiting for {names}... {seconds} s (leaves the game in {left} s)"),
		TrLine("host.waiting", "Waiting for {names}... {seconds} s"),
		TrLine("host.the-host", "the host"),
		TrLine("host.stopped", "the game stopped"),
		TrLine("host.desync-host", "out of sync at step {step} ({seconds} s): guest {guest}'s state {state}, the host's {hosts}"),
		TrLine("host.desync-guest", "out of sync with the host at step {step} (this computer's state {state}, the host's {hosts})"),
		TrLine("host.desync-left-ai", "out of sync with the host at step {step}: this computer left the game, an AI General plays its side"),
		TrLine("host.desync-left", "out of sync with the host at step {step}: this computer left the game"),
		TrLine("host.slow-left-ai", "this computer held the game back too long ({seconds} s, at step {step}): it left the game, an AI General plays its side"),
		TrLine("host.slow-left", "this computer held the game back too long ({seconds} s, at step {step}): it left the game"),
		TrLine("host.fingerprint", "guest {guest}'s {part} differs from the host's"),
		TrLine("host.turns-too-large", "the turns sent ahead are past {n} MB, more than a game holds (a relay or host not the game's)"),
		TrLine("host.taken-out", "the host took this computer out of the game"),
		TrLine("host.over", "the game is over and the host left it"),
		TrLine("host.saved", "{reason}; it is saved as \"{file}\": host it from the Multiplayer menu to play on"),
		TrLine("host.not-saved", "{reason}; it could not be saved (is the disk full?)"),
		TrLine("host.relay-connection-lost", "the spectator relay's connection was lost"),
		TrLine("host.host-left", "the host left the game, or this computer lost its connection to it"),
		TrLine("host.other-key", "not the host's game: the spectator relay names another key than the host's (the one this computer was given)"),
		TrLine("host.signatures-differ", "not the host's game: the host's signed state hashes of steps {from} to {to} differ from this computer's (the spectator relay's game is changed, or out of sync)"),
		TrLine("host.signatures-missing", "the spectator relay passes on no signed state hashes of the host's since step {step}: the game it shows can't be trusted"),
		TrLine("host.unsigned", "the host signs no state hashes: this game can't be checked against the host's."),
		TrLine("host.no-key", "no host key given (relay/game/key): the relay is trusted to show the host's game."),
		TrLine("host.relay-retry", "{reason}; trying again in {seconds} s"),
		TrLine("host.relay-on", "the game is on the spectator relay {address} as \"{game}\" ({seconds} s late): watch it as {link}"),
		TrLine("host.relay-this-computer", "{address} is the relay's address on this computer only: spectators elsewhere can't watch with it (Options > Online)"),
		TrLine("host.relay-own-network", "{address} is an address in your own network: spectators elsewhere can't watch with it (Options > Online)"),
		TrLine("host.relay-lost", "lost the spectator relay"),
		TrLine("host.relay-not-found", "the spectator relay's address {address} isn't found"),
		TrLine("host.relay-no-answer", "the spectator relay {address} doesn't answer"),
		TrLine("host.relay-not-taken", "the spectator relay {address} didn't take the game"),
		TrLine("host.relay-silent", "the spectator relay said nothing for too long"),
		TrLine("host.relay-no-id-not-wkbai", "the spectator relay {address} named the game with no game id: not a wkbai relay?"),
		TrLine("host.relay-no-id", "the spectator relay {address} named the game with no game id"),
		TrLine("host.relay-refused-for-now", "the spectator relay {address} refused the game for now: {reason}"),
		TrLine("host.relay-refused", "the spectator relay {address} refused the game: {reason}"),
		TrLine("host.relay-connections", "Too many connections from this address"),
		TrLine("host.relay-bad-request", "Bad request"),
		TrLine("host.relay-failed-tries", "Too many failed tries: wait a minute"),
		TrLine("host.relay-wrong-key", "Wrong relay key"),
		TrLine("host.relay-bad-registration", "Bad registration"),
		TrLine("host.relay-bad-id", "Bad game id"),
		TrLine("host.relay-id-in-use", "That game id is in use on this relay"),
		TrLine("host.relay-full", "The relay is full"),
		TrLine("host.relay-too-many-games", "Too many games from this address"),
		TrLine("host.relay-bad-mods", "Bad list of mods"),
		TrLine("host.relay-mods-too-long", "The host's list of mods is longer than the relay takes ({n} kB)"),
		TrLine("host.relay-no-game", "No such game on this relay (it may not have started yet)"),
		TrLine("host.relay-host-away", "The game's host is away for a moment: try again in a minute"),
		TrLine("host.relay-protocol", "This relay speaks {version}, the game another version"),
		TrLine("host.relay-version", "Your game's version ({yours}) is not the host's ({hosts})"),
		TrLine("host.relay-passwords", "Too many wrong passwords: wait a minute"),
		TrLine("host.relay-no-place", "No spectator place left"),
		TrLine("host.relay-ended", "The game ended"),
		TrLine("host.relay-game-host-left", "the game's host left"),
		TrLine("host.relay-lost-host", "the spectator relay lost the host for a moment: join it again from the Multiplayer menu"),
		TrLine("host.relay-you-too-slow", "your connection to the spectator relay was too slow for this game"),
		TrLine("host.relay-play-too-large", "the game sent more than the spectator relay keeps"),
		TrLine("host.relay-game-too-large", "The game sent more than this relay keeps of a game ({n} MB)"),
		TrLine("host.relay-games-too-large", "The game sent more than this relay keeps (it holds {n} MB of all games)"),
		TrLine("host.relay-no-room", "The relay had no room for the map (it holds {n} MB of all games): watch with the map installed"),
		TrLine("host.relay-map-too-large", "The map is larger than this relay keeps ({n} MB): watch with the map installed"),
		// the matchmaking server's (NakamaService, HttpClient)
		TrLine("host.mm-no-server", "no server set (wkconfig.json: \"matchmaking\": { \"nakama\": { \"server\": \"http://host:7350\" } })"),
		TrLine("host.mm-signing-in", "signing in to {server}"),
		TrLine("host.mm-refused", "the server refused the sign-in ({status})"),
		TrLine("host.mm-no-answer-why", "no answer from {server}: {why}"),
		TrLine("host.mm-no-answer", "no answer from {server}"),
		TrLine("host.mm-not-understood", "the server's answer to the sign-in wasn't understood"),
		TrLine("host.mm-socket", "the realtime socket: {why}"),
		TrLine("host.mm-lost", "the connection to the server was lost"),
		TrLine("host.mm-match-gone", "the game's match is gone"),
		TrLine("host.mm-host-gone", "the host isn't there"),
		TrLine("host.mm-relay-off", "no direct connection, and the relay is off (\"relay\": \"never\")"),
		TrLine("host.mm-host-left", "the host left"),
		TrLine("host.mm-relay-silent", "the host didn't answer through the relay"),
		TrLine("host.mm-server-silent", "the server didn't answer"),
		TrLine("host.mm-status", "the server answered {status}"),
		TrLine("host.mm-too-large", "the answer is too large"),
		TrLine("host.mm-bad-address-of", "bad address {server}"),
		TrLine("host.mm-bad-address", "bad address"),
		TrLine("host.mm-step-failed", "{step} failed ({code})"),
		// (its steps)
		TrLine("host.mm-step-connecting", "connecting"),
		TrLine("host.mm-step-request", "the request"),
		TrLine("host.mm-step-reading", "reading the answer"),
		TrLine("host.mm-step-socket", "the WebSocket"),
		TrLine("host.mm-step-upgrade", "the WebSocket upgrade"),
		// (Epic Online Services, plugins/eos)
		TrLine("host.eos-no-sdk", "built without the Epic Online Services SDK (see docs/engine/matchmaking.md)"),
		TrLine("host.eos-needs-ids", "needs the product's ids from Epic's Developer Portal (wkconfig.json \"matchmaking\": { \"eos\": { \"productId\", \"sandboxId\", \"deploymentId\", \"clientId\", \"clientSecret\" } })"),
		TrLine("host.eos-sdk-start", "the SDK didn't start: {code}"),
		TrLine("host.eos-no-platform", "the platform wasn't created (are the product's ids right?)"),
		TrLine("host.eos-signing-in", "signing in"),
		TrLine("host.eos-no-device", "no device id: {code}"),
		TrLine("host.eos-no-user", "creating the user failed: {code}"),
		TrLine("host.eos-sign-in-failed", "sign-in failed: {code}"),
	};

	// what the map compiler (MapFolder, MapMaterials, MapObjects, MapWater) says of a map: English in
	// report.json and the log, translated where a window shows it. The first that fits counts, so
	// those starting with a place ("{rule}: ...") come after the ones with words of their own there
	constexpr Line MAP[] = {
		TrLine("mapc.drowned", "water: lake {lake} at {place} (level {level}) is drowned by {by} at level {height}: the higher lake leaks into its basin"),
		TrLine("mapc.leaks-edge", "{what} leaks off the map's edge at {place}: its rim is lower there (or make it the sea)"),
		TrLine("mapc.floods-beyond", "{what} floods {n} tiles beyond the lake the design paints, first at {place}: it leaks into the next valley there"),
		TrLine("mapc.floods-share", "{what} floods {percent}% of the map: its basin leaks (or it is meant as the sea: paint it as one)"),
		TrLine("mapc.puddle", "{what} is a puddle on flat ground: {n} tiles, {mean} m deep on the mean, {most} m at most (dig a basin, or lower its level)"),
		TrLine("mapc.stays-dry-longest", "{what} stays dry over {percent}% of its course, the longest dry stretch from {place}: a painted river with no water (give it water: a sloped course, a lake, or \"water\": true in the terrain plan)"),
		TrLine("mapc.stays-dry", "{what} stays dry over {percent}% of its course: a painted river with no water (give it water: a sloped course, a lake, or \"water\": true in the terrain plan)"),
		TrLine("mapc.runs-dry", "{what} runs dry for {n} tiles from {place}"),
		TrLine("mapc.ends-short", "{what} ends on dry land at {place}, {metres} m short of the water ahead: run its line on into it"),
		TrLine("mapc.ends-dry", "{what} ends on dry land at {place}: no lake, sea or river at its mouth"),
		TrLine("mapc.rises", "{what} rises {metres} m downstream at {place}: its bed climbs there (a dam across it, or it runs the wrong way)"),
		TrLine("mapc.river-tiles-dry", "water: {dry} of the {n} tiles the design paints as river stay dry, between {from} and {to}"),
		TrLine("mapc.placed-fall", "water: placed fall {fall} at {place} draws nothing: no lower ground beside its lip"),
		TrLine("mapc.hint-from", "water: far-land hint {hint} (a river {direction} from {place}) finds no river leaving the map there"),
		TrLine("mapc.hint", "water: far-land hint {hint} (a river {direction}) finds no river leaving the map there"),
		TrLine("mapc.lake", "water: lake {lake} at {place} (level {level})"),
		TrLine("mapc.waterway-by", "water: waterway {way} ({name})"),
		TrLine("mapc.waterway", "water: waterway {way}"),
		TrLine("mapc.lake-off", "lake {lake} is off the map"),
		TrLine("mapc.lake-floods-nothing", "lake {lake} at {place} floods nothing: the ground there is above its level"),
		TrLine("mapc.by-lake", "lake {lake}"),
		TrLine("mapc.by-higher", "higher water"),
		TrLine("mapc.no-map-json", "no map.json"),
		TrLine("mapc.map-not-json", "map.json is not JSON"),
		TrLine("mapc.map-format", "map.json: not a wkbai map (\"format\": \"wkbai map\")"),
		TrLine("mapc.map-version", "map.json is version {version}, this build reads {own}"),
		TrLine("mapc.map-size", "map.json: size.tiles must be 16-1024 playable tiles a side plus the edge on both sides"),
		TrLine("mapc.map-no-textures", "map.json: textures.database is missing"),
		TrLine("mapc.heights-unreadable", "heights.png can't be read"),
		TrLine("mapc.heights-resampled", "heights.png is {w} x {h}, resampled to the {gw} x {gh} vertices"),
		TrLine("mapc.hand-heights", "heights.hand.png can't be read or isn't {w} x {h}: left out"),
		TrLine("mapc.hand-tiles-format", "tiles.hand.json is not a wkbai hand tiles file: left out"),
		TrLine("mapc.hand-tiles-texture", "tiles.hand.json row {row}: texture {texture} isn't listed"),
		TrLine("mapc.hand-tiles-error", "tiles.hand.json: {reason}: left out"),
		TrLine("mapc.water-lakes", "water.json lakes: {reason}"),
		TrLine("mapc.water-size", "water.json design is for {w} x {h} tiles: left out"),
		TrLine("mapc.water-design", "water.json design: {reason}: left out"),
		TrLine("mapc.water-not-json", "not JSON"),
		TrLine("mapc.water-format", "not a wkbai water file"),
		TrLine("mapc.no-neutral", "scatter: the level has no Neutral Player"),
		TrLine("mapc.no-objects", "{rule}: no objects"),
		TrLine("mapc.no-mask-height", "{rule}: no mask layers/{mask}.png (the height decides)"),
		TrLine("mapc.no-mask-never", "ground rule {rule}: no mask layers/{mask}.png (the rule never holds)"),
		TrLine("mapc.no-mask", "{rule}: no mask layers/{mask}.png (left out)"),
		TrLine("mapc.no-container", "{rule}: the game set has no container, prop or building \"{object}\" (written as a container)"),
		TrLine("mapc.along", "{rule}: along: a \"line\" of two points or more"),
		TrLine("mapc.no-group-room", "{rule}: base {base} has no room for group {group} ({metres} m out)"),
		TrLine("mapc.no-player", "{rule}: player {player} isn't in the level"),
		TrLine("mapc.start-off", "{rule}: the start {place} is off the map"),
		TrLine("mapc.start-water", "{rule}: the start {place} is under water"),
		TrLine("mapc.no-building", "{rule}: the game set has no building \"{object}\""),
		TrLine("mapc.no-site-start", "{rule}: no site for the {object} within {metres} m of the start {place} passes the server's rules ({status}); put at the start, the placement check reports it"),
		TrLine("mapc.no-site", "{rule}: no site for {object} {distance} m from the {base} passes the server's rules (the first refusal: {status}, {tried} tried)"),
		TrLine("mapc.no-peasant-ground", "{rule}: no free ground for peasant {peasant} before the {base}"),
		TrLine("mapc.no-peasant", "{rule}: the game set has no character \"Peasant\""),
		TrLine("mapc.level-no-world", "level.txt has no world section"),
		TrLine("mapc.level-no-map", "level.txt has no MAP line"),
		TrLine("mapc.level-error", "level.txt: {reason}"),
		TrLine("mapc.no-game-set", "objects: the game set \"{file}\" can't be loaded: bases placed without the server's rules, no placement checks"),
		TrLine("mapc.textures-not-there", "the texture database {file} isn't there"),
		TrLine("mapc.textures-empty", "the texture database {file} has no textures"),
		TrLine("mapc.textures-no-groups", "the texture database {file} has no groups to paint with"),
		TrLine("mapc.fill-no-group", "ground.fill: no texture group {group} in {file}"),
		TrLine("mapc.hand-tile", "hand tile {place}: no texture {texture}"),
		TrLine("mapc.tiles-unset", "{n} tiles have no hand tile and no material (ground.fill): {texture}"),
		TrLine("mapc.json-type", "the map's JSON has a value of the wrong type: {reason}"),
		TrLine("mapc.no-folder", "no map folder {file}"),
		TrLine("mapc.no-cache", "the cache can't be written"),
		TrLine("mapc.no-level", "no level {file}"),
		TrLine("mapc.not-original", "the level's map {file} isn't an original map that is there"),
		TrLine("mapc.writing-failed", "writing {file} failed"),
		TrLine("mapc.saving-failed", "saving into {file} failed"),
		TrLine("mapc.no-terrain", "no terrain"),
		TrLine("mapc.no-edge-rules", "ground: {file} has no edge rules: tiles are chosen by their corners only"),
		TrLine("mapc.material-no-group", "material {material}: no texture group {group} in {file} (a transition or a group with no pictures can't be a material's)"),
		TrLine("mapc.no-material", "{rule}: no material {material}"),
		TrLine("mapc.no-preset", "ground.preset: no preset {preset} ({n} in {file})"),
		TrLine("mapc.ground-unknown-key", "ground rule {rule}: unknown key {key} (left out)"),
		TrLine("mapc.unmatched", "ground: {n} unmatched tile(s) ({corners} corners, {edges} edges); report.json materials.unmatched has their places"),
		TrLine("mapc.ground-region", "ground rule {rule}: {key}: {reason} (left out)"),
		TrLine("mapc.region-left-out", "{rule}: {key}: {reason} (left out)"),
		TrLine("mapc.region-object", "a region is an object"),
		TrLine("mapc.start-too-near", "bases: a chosen start {place} is {metres} m from the next, under minApartM {least}"),
		TrLine("mapc.no-start-site", "bases: no site left for a start (flat, {edge} m from the edge, {water} m from water, room {room})"),
		TrLine("mapc.placement-fails", "placement: {object} at {place} fails the server's rules: {status}"),
		TrLine("mapc.stands-in-water", "placement: {object} at {place} stands in water"),
		TrLine("mapc.stands-in", "placement: {object} at {place} stands in {building}"),
		TrLine("mapc.stands-on", "placement: {object} at {place} stands on {building}"),
		TrLine("mapc.fairness", "fairness: {what} within {metres} m of the bases runs from {least} to {most} (ratio {ratio})"),
		TrLine("mapc.file-not-json", "{file} is not JSON: left out"),
		TrLine("mapc.east", "east"),
		TrLine("mapc.north-east", "north-east"),
		TrLine("mapc.north", "north"),
		TrLine("mapc.north-west", "north-west"),
		TrLine("mapc.west", "west"),
		TrLine("mapc.south-west", "south-west"),
		TrLine("mapc.south", "south"),
		TrLine("mapc.south-east", "south-east"),
		TrLine("mapc.refused", "InvalidNoExplanation"),
		TrLine("mapc.refused-terrain", "InvalidTerrain (off the map)"),
		TrLine("mapc.refused-not-in-city", "InvalidNotInCity"),
		TrLine("mapc.refused-occupied", "InvalidOccupied"),
		TrLine("mapc.refused-terrain-type", "InvalidTerrainType"),
		TrLine("mapc.refused-too-steep", "InvalidTooSteep"),
		TrLine("mapc.refused-neighbour", "InvalidNeighbour"),
		TrLine("mapc.refused-not-connected", "InvalidNotConnected"),
		TrLine("mapc.refused-not-detached", "InvalidNotDetached"),
		TrLine("mapc.refused-gatehouse", "InvalidGatehouseOverlap"),
		TrLine("mapc.refused-rural", "InvalidRuralInside"),
		TrLine("mapc.stage-water", "the water"),
		TrLine("mapc.stage-ground", "the ground"),
		TrLine("mapc.stage-reading", "reading the map"),
		TrLine("mapc.stage-done", "done"),
		TrLine("mapc.stage-heights", "the heights"),
		TrLine("mapc.stage-objects", "the objects"),
		TrLine("mapc.stage-cache", "writing the cache"),
		TrLine("mapc.stage-land", "the ground: the land"),
		TrLine("mapc.stage-materials", "the ground: materials and corners"),
		TrLine("mapc.stage-mending", "the ground: mending where three grounds meet"),
		TrLine("mapc.stage-placing", "the ground: placing tiles"),
		TrLine("mapc.stage-edges", "the ground: fitting the edges"),
		TrLine("mapc.stage-report", "the ground: the report"),
	};

	// why the game stops at once (ferr): the log's in English, the box's translated. A fault inside
	// the program not listed here keeps its English words in the box: they are for its report
	constexpr Line ERRORS[] = {
		TrLine("err.file-missing", "The file \"{file}\" is missing. It is neither in the game (data.bcp) nor in a mod.\n\nIf you use mods, one of them may need a file it doesn't bring: take the mods out of the game folder and try again. Without mods, let Steam check the game's files, and check \"gamePath\" in wkconfig.json."),
		TrLine("err.save-no-level", "The save game \"{file}\" is damaged or not a save game: it has no level."),
		TrLine("err.save-no-game-set", "The save game \"{file}\" is damaged or not a save game: it has no game set."),
		TrLine("err.map-folder", "The map folder \"{file}\" could not be found or compiled (its build\\report.json says why)."),
		TrLine("err.terrain-short", "The terrain file \"{file}\" is damaged: it ends too soon."),
		TrLine("err.terrain-size", "The terrain file \"{file}\" is damaged: a size of {size} tiles with an edge of {edge}."),
		TrLine("err.terrain-step", "The terrain file \"{file}\" is damaged: a height step of {step}."),
		TrLine("err.terrain-tiles", "The terrain file \"{file}\" is damaged: its tiles don't match its texture tables."),
		TrLine("err.terrain-kinds", "The terrain file \"{file}\" is damaged: {n} tile kinds listed after its tiles."),
		TrLine("err.terrain-texture", "The terrain file \"{file}\" uses a texture its group \"{group}\" doesn't have ({id})."),
		TrLine("err.data-bcp", "Cannot load BCP file."),
		TrLine("err.no-memory", "No mem. left for reading the file \"{file}\"."),
		TrLine("err.model-vertices", "glTF model {file} has {n} vertices; at most 65535 are supported."),
		TrLine("err.image", "Could not read an image: {detail}"),
		TrLine("err.image-short", "{file}: the file is too short."),
		TrLine("err.vulkan", "Diligent: could not create the Vulkan device."),
		TrLine("err.d3d12-dll", "Diligent: could not load d3d12.dll."),
		TrLine("err.d3d12", "Diligent: could not create the Direct3D 12 device."),
		TrLine("err.graphics-create", "Diligent: could not create {detail}"),
		TrLine("err.graphics-compile", "Diligent: failed to compile {detail}"),
		TrLine("err.exception", "Unhandled exception: {detail}"),
	};

	// the frame's passes in the timings window (Ctrl+F12): PROFILE_SCOPE's names
	constexpr Line PASSES[] = {
		TrLine("pass.ambient-occlusion", "Ambient occlusion"),
		TrLine("pass.clouds", "Clouds"),
		TrLine("pass.contact-shadows", "Contact shadows"),
		TrLine("pass.depth-pre-pass", "Depth pre-pass"),
		TrLine("pass.dynamic-gi", "Dynamic GI"),
		TrLine("pass.emissive-lights", "Emissive lights"),
		TrLine("pass.far-rings", "Far rings"),
		TrLine("pass.far-trees", "Far trees"),
		TrLine("pass.fire", "Fire"),
		TrLine("pass.forest", "Forest"),
		TrLine("pass.grass", "Grass"),
		TrLine("pass.ground-depth", "Ground depth"),
		TrLine("pass.ground-weather", "Ground weather"),
		TrLine("pass.ground", "Ground"),
		TrLine("pass.instances", "Instances"),
		TrLine("pass.models", "Models"),
		TrLine("pass.models-depth", "Models' depth"),
		TrLine("pass.motion-vectors", "Motion vectors"),
		TrLine("pass.near-water", "Near water"),
		TrLine("pass.objects", "Objects"),
		TrLine("pass.particles-and-weather", "Particles and weather"),
		TrLine("pass.post-processing", "Post-processing"),
		TrLine("pass.rt-model-reflections", "RT model reflections"),
		TrLine("pass.rt-shadow-mask", "RT shadow mask"),
		TrLine("pass.rt-structures", "RT structures"),
		TrLine("pass.scene", "Scene"),
		TrLine("pass.shadow-map", "Shadow map"),
		TrLine("pass.shimmer-copy", "Shimmer copy"),
		TrLine("pass.sky-and-clouds", "Sky and clouds"),
		TrLine("pass.sky-light-map", "Sky light map"),
		TrLine("pass.sky", "Sky"),
		TrLine("pass.terrain-sprites", "Terrain sprites"),
		TrLine("pass.terrain", "Terrain"),
		TrLine("pass.top-level", "Top level"),
		TrLine("pass.tree-ground-shadows", "Tree ground shadows"),
		TrLine("pass.ui", "UI"),
		TrLine("pass.unit-portrait", "Unit portrait"),
		TrLine("pass.water-depth", "Water depth"),
		TrLine("pass.water-reflections", "Water reflections"),
		TrLine("pass.water", "Water"),
		TrLine("pass.waterfalls", "Waterfalls"),
		TrLine("pass.wind", "Wind"),
		// (the post-processing's parts: its shaders' names; Taa, Fxaa, Easu, Rcas and FSR stay as they are)
		TrLine("pass.ao", "Ao"),
		TrLine("pass.blur", "Blur"),
		TrLine("pass.bright", "Bright"),
		TrLine("pass.cloud-shadows", "Cloud shadows"),
		TrLine("pass.composite", "Composite"),
		TrLine("pass.contact", "Contact"),
		TrLine("pass.copy", "Copy"),
		TrLine("pass.lum", "Lum"),
		TrLine("pass.motion", "Motion"),
		TrLine("pass.reactive", "Reactive"),
		TrLine("pass.shafts", "Shafts"),
	};

	// text by the pattern from p on: the places' values into args
	bool Match(std::string_view pattern, std::string_view text, Loc::Args& args)
	{
		const size_t open = pattern.find('{');
		if (open == std::string_view::npos)
			return pattern == text;
		if (text.substr(0, open) != pattern.substr(0, open))
			return false;
		const size_t close = pattern.find('}', open);
		const std::string_view name = pattern.substr(open + 1, close - open - 1);
		const std::string_view rest = pattern.substr(close + 1);
		text.remove_prefix(open);
		const size_t next = std::min(rest.find('{'), rest.size());
		const std::string_view after = rest.substr(0, next);
		auto take = [&](size_t length) {
			const std::string_view value = text.substr(0, length);
			// (a name with ": " is a typed line's start)
			if (value.empty() || (name == "name" && value.find(": ") != std::string_view::npos))
				return false;
			const size_t had = args.size();
			args.emplace_back(name, std::string(value));
			if (Match(rest, text.substr(length), args))
				return true;
			args.resize(had);
			return false;
		};
		if (rest.empty())
			return take(text.size());
		for (size_t at = text.find(after, 1); at != std::string_view::npos; at = text.find(after, at + 1))
			if (take(at))
				return true;
		return false;
	}

	template<size_t N> bool Translate(const Line (&lines)[N], const std::string& text, std::string& out)
	{
		for (const Line& line : lines) {
			Loc::Args args;
			if (!Match(line.english, text, args))
				continue;
			for (auto& [name, value] : args)
				if (name == "reason" || name == "why" || name == "step" || value == "A player" || value == "A guest" || value == "a guest" || value == "the host")
					value = MapCompilerText(HostReasonText(value));
				else if (name == "what" || name == "by" || name == "direction" || name == "status")
					value = MapCompilerText(value);
			out = Tr(line.key, line.english, args);
			return true;
		}
		return false;
	}
}

std::string HostChatText(const std::string& text)
{
	std::string out;
	return Loc::CurrentLanguage() != "en" && Translate(CHAT, text, out) ? out : text;
}

std::string HostReasonText(const std::string& text)
{
	std::string out;
	return Loc::CurrentLanguage() != "en" && Translate(REASONS, text, out) ? out : text;
}

std::string MapCompilerText(const std::string& text)
{
	std::string out;
	return Loc::CurrentLanguage() != "en" && Translate(MAP, text, out) ? out : text;
}

std::string FatalErrorText(const std::string& text)
{
	std::string out;
	return Loc::CurrentLanguage() != "en" && Translate(ERRORS, text, out) ? out : text;
}

std::string PassText(const std::string& name)
{
	std::string out;
	return Loc::CurrentLanguage() != "en" && Translate(PASSES, name, out) ? out : name;
}
