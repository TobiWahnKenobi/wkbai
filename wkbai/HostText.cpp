// wkbai - the host's and the spectator relay's sentences in the player's language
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
		TrLine("host.relay-no-room", "The relay had no room for the map (it holds {n} MB of all games): watch with the map installed"),
		TrLine("host.relay-map-too-large", "The map is larger than this relay keeps ({n} MB): watch with the map installed"),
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
				if (name == "reason" || value == "A player" || value == "A guest" || value == "a guest" || value == "the host")
					value = HostReasonText(value);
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
