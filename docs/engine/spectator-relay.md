# Spectator relay

Timeline phase 19. The concept was agreed with the user on 2026-12-05 and then built:
`relay/` (the relay program and the protocol the game shares with it), `wkbai/ServerRelay.cpp`
(the host's side), the spectator's side in `ServerLockstep.cpp`, `client.cpp` and
`interface/QuickStartMenu.cpp`, the lobby in `redata/FrontEndUI.lua`, and the help page
`redata/help/en/multiplayer/spectator-relay.md`. Test: `tests/test_spectator_relay.py`.

What differs from the concept: libsodium instead of Monocypher (vcpkg has no Monocypher port;
libsodium has the same primitives and builds on Windows, Linux and macOS arm64/x86_64), the
spectator password's verifier is Argon2id, and a relay whose connection drops joins the game
again (its spectators join again) instead of resuming. Those changes are marked below.

## Why

Before this, a lockstep game's spectators were guests of the host like the players
(`allowSpectators`, `maxSpectators`, `ClientInfo::spectator`, `NETCLIMSG_SPECTATOR`). Each one is
a peer: it joins by a `'J'` turn, gets the start or a snapshot (`lockstepSendJoins`) and then
every turn (`'T'`) from the host. So:

- every spectator costs the host upload (the turn stream, and 0.2 to 2 MB for a snapshot join) and
  a save of the game (about 80 ms with the game standing still) when it comes late;
- every spectator's join and leave is a `'J'` / `'L'` turn that every player's computer plays;
- spectators see the game live and without fog: a player who opens a second copy of the game as a
  spectator sees everything the enemy does;
- the host's address has to be reachable by every spectator.

The relay takes all of that off the host. The host sends its turns to one relay, as if the relay
were its one spectator; the relay passes them on to any number of spectators.

```
             players (lockstep peers, unchanged)
   guest A ----+
   guest B ----+---- host ---- (one ENet connection, out from the host) ----> relay
   guest C ----+       |                                                       |  |  |
                       +-- the game goes to the relay only after the delay     |  |  |
                                                                    spectator 1  2  ... n
```

Goals:

1. The host's cost does not grow with the number of spectators.
2. The relay cannot change the players' game, hold it back or stop it.
3. Spectators cannot send anything that reaches a player's game.
4. Spectators, and the relay itself, never see the game less than the delay behind.
5. The relay is a small headless program without the game's data: it can run on any small server.

## The pieces

**The relay** (`relay/RelayServer.cpp`, the program `wkbai-relay`): headless, ENet like the rest
of wkbai's networking, portable C++17 with ENet, libsodium and nlohmann-json only. It builds with
the game or on its own (`cmake -S relay -B build-relay`). It runs no game and needs none of the
game's files: it stores and forwards packets. One relay carries many games, each under a game id
(the host may ask for one: wkconfig.json `spectatorRelayGame`; else the relay makes an 8-letter
one). It listens on one UDP port, 1235 by default (the game's 1234 + 1). Settings: `relay.json`
or `--port`, `--bind`, `--key`, `--config` (`--help` lists them, and each relay.json setting with what it is, its range and its default from `NUMBER_SETTINGS`, so the list can't fall behind the settings). Without `--config` it reads
`relay.json` from the working folder, or else from its own folder (`ExeDir`: a service or a
double-click starts it elsewhere); it says which file it read. An unknown option, an option without
its value, a port outside 1-65535, a `--config` file it can't read and a setting of the wrong type
(`"port": "1235"`) or out of its range (`NUMBER_SETTINGS`: the port 1-65535, the limits 1-4095 as
ENet takes at most 4095 connections, the MB 1-4096 (`maxGameMB` 1-4095, `maxTotalMB` 1-1048576, `logLinesPerMinute` 1-1000000), the seconds up to 86400; a negative `maxGames`
used to wrap to a huge number, `"port": 70000` to 4464) stop it with a message instead of being
ignored or ending it with an exception. A name in relay.json it doesn't know is logged and left out
(not refused, so a relay.json for a newer relay still starts it). Its first line says which relay
it is, "wkbai-relay b36fec80bbaf, protocol wkbai-relay-1" (`--version` prints that alone): the
commit it was built from and "(modified)" for a source with uncommitted changes, from the game's
`wkbai/cmake/buildinfo.cmake`, run at every build into the relay's own `generated/buildinfo.h`
("unknown" without git). Its start lines then show every setting it runs with
(the spectators a game as at most `maxSpectators`), and say so when `maxGames + maxSpectators + 64`
passes 4095 (ENet's cap, so fewer may be in at once). A port it can't open below 1024 on Linux and
macOS adds that it needs root or `CAP_NET_BIND_SERVICE`.

Linux and macOS: `.github/workflows/build-relay.yml` builds it on its own
(`-DWKBAI_RELAY_STATIC=ON`: ENet, libsodium and on Linux the C++ runtime linked in) for Linux
x86_64 and arm64 and for macOS as one universal program (arm64 and x86_64, macOS 11 and later),
checks it links to the system's libraries only and starts, and keeps each as a download (the run's
artifacts `wkbai-relay-linux-<arch>` and `wkbai-relay-macos-universal`, with LICENSE,
THIRD-PARTY-NOTICES.md and the three libraries' licences). ENet 1.3.18 and libsodium 1.0.22, the
versions vcpkg gives the Windows build, come from their own sources, hash-checked (Ubuntu's
libenet-dev has no static library, Homebrew's libraries are for one architecture, and every
download should carry the same versions). Linux is built on Ubuntu 22.04 (`ubuntu-22.04`,
`ubuntu-22.04-arm`), and the job checks the program needs glibc 2.35 at most, so it runs on Ubuntu
22.04, Debian 12 and newer (built on 24.04 it would need 2.38). macOS is built on `macos-15-intel`,
libsodium once per architecture and joined with lipo: GitHub's Apple-silicon runners were often out
of capacity (the jobs were cancelled after 15 min without a runner, on `macos-latest` and
`macos-15` alike), and `macos-13` is retired. The job checks both architectures are in it but can
start only the x86_64 one.

Windows: the same workflow builds it on its own for Windows x64 and ARM64 (`windows-11-arm`), with
vcpkg at the game's baseline in classic mode, the static triplets (`x64-windows-static`,
`arm64-windows-static`) and the static C runtime, so `wkbai-relay.exe` needs Windows' own DLLs
only; dumpbin checks the processor and the DLLs, it starts, and the zip
(`wkbai-relay-windows-<arch>`) carries the same licences. The game's own build (x64) has the
relay with it as before.

**The host** (`ServerRelay.cpp`): with **Allow spectators** on and **Spectators: through the
relay** (`spectatorMode` 1), the host of a lockstep game connects out to the relay
(wkconfig.json `spectatorRelay`, Options > Online) when the game starts, so it needs no open port
for spectators, and registers the game. To the lockstep code the relay is then one more peer,
`LockNet::Peer::relay`, in a client place that is a spectator's. Direct spectators are off in
relay mode: the places screen sends a guest who wants to watch to the relay (`NETCLIMSG_SEATS`'
`R|<address>|<game>` line), and unplaced guests are turned away at a lobby start.

**A spectator**: the normal game, in the lockstep guest's code path (`lockstepGuestClients`,
`lockstepGuestBegin`, `lockstepGuestStart`, `lockstepGuestNetwork`), with the relay as its
`hostLink`. It gets the same `'F'`, `'B'`, `'K'`, `'T'`, `'W'`, `'D'`, `'X'` packets a late
guest gets from the host, in the same format. Every spectator of a relay plays the relay's client
index (the `"you"` of the relay's start, with `"watch": true`): a spectator's place, so the game
treats each of them as a direct spectator (no player, no fog, everyone's statistics).

## The host and the relay

### Connecting

1. The host opens an ENet connection to the relay and sends `'o'` with the protocol name
   (`wkbai-relay-1`).
2. The relay answers `'c'` with a 32-byte random nonce.
3. The host registers (`'g'`): the proof of the relay key, then JSON with the network version
   (`MatchmakingGameVersion`, now `wkbai-net-6`), the game id it wants, the listing (name, host, map, version), the spectator
   password's salt and verifier (hex; none: no password), the spectator limit and the delay.
4. The relay answers welcome (`'w'`, the game id) or refused (`'r'`, the reason: wrong key, relay
   full, game id in use). An address with 5 failed tries in a minute is refused for the next
   minute ("Too many failed tries"), hosts and spectators apart: a wrong relay key or take-back
   signature locks out hosts from it, a wrong spectator password its spectators (spectators
   behind the host's address who mistype a password don't lock the host out; a spectator's
   answer to the password of a game that ended, a rematch with its id there now, is told the
   game ended, not counted: `Game::serial`). The relay lets
   go of the tries that count no more once a minute, so it doesn't keep every address that
   ever failed. A refusal for now (the relay full, too many tries, too many connections from
   the address, the game id in use) carries after its reason the seconds until it may pass
   (60; for the id, until that game is over, `IdFreeIn`); the host tries again that much later
   ("refused the game for now: The relay is full; trying again in 60 s"), where before it gave
   up for the whole game. (The id in use was for good: a host that keeps its id, its rematch
   started while the last game still played out its delay on the relay, or the game started
   again after a crash, with a new key, while the relay waited for the old one, went
   unwatched.) Other refusals (a wrong key, a bad registration) are for good. A host's
   connection may be one more than `connectionsPerAddress` when it takes its game back (its
   old connection may not have dropped on the relay yet, and its spectators may share its
   address); any other is refused. The host's chat shows either ("Spectators: the game is on the spectator
   relay ... as "k7mq2xpa": watch it as relay.example.org:1235/k7mq2xpa").

Then the host sends at once, as they are no part of the game's time: the packets every spectator
gets first (`'e'`: the host's AI General files, `QuickStartMenu::sendGameSetFiles`, and the map's
offer) and the map's parts (`'m'`, 96 kB a tick). The relay joins the game in the next turn
(`'J'`), as a spectator, without a lobby. A spectator who asks for the map while its parts are
still coming gets those there and then the rest as they come (until then it got only the first
ones and waited for ever). The relay keeps at most `maxModMB` of `'e'` packets and `maxMapMB` of
the map: a map larger is let go ("the host's map is larger than 256 MB: not kept"), and a
spectator who asks for it, or is getting it, is refused "The map is larger than this relay keeps
(256 MB): watch with the map installed".

A relay that doesn't answer in 20 s, or whose connection drops, leaves the game (`'L'`), and the
host tries again every 10 s; the new connection joins as a new spectator. (Concept: resume from
the turn the relay had. Built: the relay notices the new start's other `"you"` and tells its
spectators to join again.) A refused host doesn't try again.

If only the host's connection drops and the relay stays up, the relay keeps the game: a host that
leaves its game says so first (`RELAY 'x'`), so a host gone without it may come back. Its
spectators wait (no new ones come meanwhile: "the game's host is away"), up to
`hostReturnSeconds` (60; `--host-return`), then the game ends as if the host had left. The host
asks for the same game id again (`RelayHost::gameId`) with its public key (`"hostKey"`) and
`"hostAgain"`: its signature, with the game's own key, of `HostAgainMessage(nonce, game)` (the
relay's challenge for this connection). The relay checks it against the key the game registered
with, so nobody else with the relay key takes the game; a game id in use is refused otherwise. If
the relay hadn't noticed the drop yet, it drops the old connection then. What the host sends
first again (its mods, the extras, the map) replaces what the relay kept; its new start, with
another `"you"`, starts the spectators over.

### What the host does differently for the relay peer

- **It never waits for it.** `lockstepLeadAllowed` is unlimited for it; the start does not wait
  for it (it is `ready` from the first); it has no fingerprint to compare; `lockstepWaitCheck`
  never names it. A relay that stalls or dies costs the players nothing. Its name is looked up on a
  thread of its own (`EnetGuestConnection::Lookup`, a guest's or spectator's too), and a connection left is let go in the background
  (`RelayHost::Leaving`, 1 s for the relay's word): both held the game's own thread, the lookup as
  long as a name server took and the leaving up to 1 s, at each new try.
- **It takes nothing from it into a turn.** `lockstepHostNetwork` reads only the relay's
  keep-alive (`'A'`, the turns it has); every other packet of it, a `'C'` above all, is dropped
  unread. Even if one got through, the relay's place is a spectator's and `acceptsMessage`
  ignores its orders.
- **Its hashes are never compared**, so it cannot make anyone leave the game as out of sync.
- **It gets the game only after the delay** (next section).
- **Its join and leave are turns once**, not once per spectator. Spectators coming and going on
  the relay are invisible to the players' computers and to recordings.

## The delay

A spectator sees the game `spectatorDelay` seconds behind the players: 120 by default; the lobby's
**Delay** steps through 0, 30, 60, 120, 180, 300 and 600 (0 with a red warning: a spectator then
sees the game live).

**The host holds the delay, not the relay.** `RelayHost::Link`, the lockstep game's link to the
relay, keeps every packet with the time it was made and sends it only when it is
`spectatorDelay` old. So the relay never has anything newer than the delay: a relay run by
someone else (or broken into) cannot be used to watch the game live. The queue is small: a turn
is about 6 bytes empty and a few hundred with orders; 120 s at 50 steps a second is 6000 turns,
a few hundred kB at most, plus a snapshot when one is waiting.

Everything of the game for the relay goes through that queue, in order: the start, the turns,
the snapshots, the host's state hashes (`RELAY 'H'`), the "Waiting for..." line (`'W'`), the
stop (`'D'`) and the lines for the spectators' screens. The spectators' own chat does not (it
goes from spectator to relay to spectators, all of them behind by the same delay).

- The delay is wall-clock time at the host. A paused game's steps are turns too, so the spectators
  see the pause where it was. Players' chat is in the turns and comes with the delay.
- At the game's end, when the host's lockstep game goes (`~RelayHost`), the host sends what is
  still in the queue at once, each packet after a `'Q'` with the milliseconds it has left, and the
  relay holds each one that long. The spectators see the end of the game too. The relay sees the
  last minutes early, but the game is over by then. The host waits up to 10 s for the relay to
  take it all, or 4 s once the relay confirms nothing.
- If the host's program ends without that (a crash), the spectators lose the last `delay`
  seconds and see "the game's host left".
- Spectators' pace: they keep a buffer of turns as guests do (`bufferTarget`); a spectator who
  falls behind plays flat out to catch up, as a late guest does.

Direct spectators still have no delay: the host would have to hold every turn back for each of
them, and they would still be peers whose joins are turns. Relay mode is the one for public games.

## Late spectators: the snapshot

A spectator who comes during the game needs the game as it was `delay` seconds ago. The relay
cannot make a save (it runs no game), so it keeps one the host made:

- The relay keeps, per game: the base (a save game's file or a snapshot, `'F'`, and its start
  `'B'`, with `"snapshot"`, `"snapshotStep"` and the clients as they were then) and every turn
  since the base.
- A new spectator gets the base and the turns after it at once (`'F'`, `'B'` with `"catchUp"`,
  `'K'` in 60 kB packets, as `lockstepSendJoins` does), then the turns as they come. It plays
  flat out until it is at the stream's head (a guest's catch-up), then at the game's pace. No
  waiting for the host.
- The relay's own join is a late guest's: a snapshot when one is possible (`lockstepSnapshot`,
  split out of `lockstepSendJoins`), else the start and every turn.
- Fresh snapshots: when a spectator joins and the base is more than 5 minutes of turns old, the
  relay asks the host for a new one (`'q'`, at most once a minute). The host makes it at the next
  turn's start, as `lockstepSendJoins` does (`relaySendJoins`; it waits for spread orders the same
  way), and puts it into the delayed queue at that step: it reaches the relay in order, after the
  delay. The host makes at most one per `relaySnapshotEvery` minutes (5) whatever the relay asks,
  so the cost to the players is bounded: one save (80 ms on 6 Player Tribes Unite at 5 minutes,
  1.3 MB) every 5 minutes at most, only while spectators come. A spectator who joins meanwhile
  takes the older base and catches up for longer.
- When the game cannot be saved the same (a Lua AI without saveState: `luaStateText`'s
  `saveable`), the host answers `RELAY 's' 0` and the relay stops asking; the relay keeps the
  start and every turn (about 10 MB an hour of a busy game), as a late guest gets today.
- A spectator out of sync (below) stops with "join it again"; **Join again** connects to the relay
  again and gets the newest base.

Considered and not built:

- **The relay runs the game headless** and saves its own snapshots: no save on the host at all,
  but the relay would need the game's files, the same build and CPU per game, and the Lua AI state
  problem stays. The relay would stop being a small program anyone can run.
- **The host sends a snapshot per spectator** (what it does for direct spectators): the cost
  grows with the spectators again.

## Messages

All packets are ENet reliable on channel 0, as the game's are. The game's lockstep packets go
through unchanged (`NETCLIMSG_LOCKSTEP` + kind, `NETSRVMSG_LOCKSTEP` + kind). The relay's own
messages have one new type byte each way, `NETCLIMSG_RELAY` (100: relay to host or spectator) and
`NETSRVMSG_RELAY` (32: host or spectator to relay), then a kind letter. `relay/RelayProtocol.h`
has the game's type bytes as numbers (the relay doesn't include `network.h`);
`ServerLockstep.cpp` checks they match.

Host to relay:

| Packet | When | What |
|---|---|---|
| `RELAY 'o'` | connecting | protocol name |
| `RELAY 'g'` | connecting | key proof (32), JSON: net, game, listing, salt, verifier, maxSpectators, delay, mods, hostKey, hostAgain |
| `RELAY 'e'` | at once | a packet every spectator gets first (AI General files, the map's offer) |
| `RELAY 'm'` | at once | a part of the map (`NETCLIMSG_MAP_FILE`) |
| `RELAY 'i'` | at once | the listing changed (the relay takes it; the host doesn't send it yet) |
| `LOCKSTEP 'F' 'B' 'K' 'T' 'W' 'D' 'X'` | delayed | the game, as a late guest gets it |
| `RELAY 'H'` | delayed | the host's state hash: step, hash (every `hashEvery` steps) |
| `RELAY 's'` | delayed | snapshots possible (1) or not (0) |
| `RELAY 'Q'` | the end | the next packet may go out in n ms |
| `RELAY 'x'` | the end | the game ended: the relay doesn't wait for the host to come back |

Relay to host: `RELAY 'c'` (nonce), `'w'` (JSON: game) or `'r'` (reason, zero-ended; then, for a refusal for now, the seconds
until the host may try again as a u32: a game that reads only the reason gives up, as before), `LOCKSTEP 'A'`
(keep-alive, every second, no hash), `RELAY 'n'` (how many spectators, when it changes),
`RELAY 'q'` (a fresh snapshot, please).

Spectator to relay:

| Packet | What |
|---|---|
| `RELAY 'v'` | wants to watch: JSON protocol, net, game, name |
| `RELAY 'p'` | the password's proof (32 bytes; zeros when the game has no password) |
| `NETSRVMSG_MAP_STATE` | its copy of the map: has it (the game follows), wants it (the parts follow), declined |
| `LOCKSTEP 'A' 'R'` | read, never passed on |
| `LOCKSTEP 'C'` / `NETSRVMSG_TEST` | only a chat line is read (in the game / on the lobby screen); everything else is dropped |

Relay to spectator: `RELAY 'c'` (nonce, salt as hex), `'w'` (JSON: game, delay) or
`NETCLIMSG_JOIN_REFUSED` (the lobby shows why; a refused connection is heard no more and let go 3 s
later, not at once: an ENet peer told to disconnect drops what it has received and not yet handed
on, and a busy game lost the refusal), the `'e'` packets, the map's parts when asked, the
game stream, `RELAY 'H'`, and `'X'` (in the game) or `NETCLIMSG_TEST` (on the lobby screen) for
the spectators' chat and the relay's notices. When the game has no base yet (the first `delay`
seconds), the spectator waits on its lobby screen ("The game is shown 120 s late...").

## Security

### Who may connect

- **Hosts: the relay key** (`relay.json` "key" or `--key`, a random text the operator makes;
  `wkbai-relay --new-key` prints one: 32 of `abcdefghijkmnpqrstuvwxyz23456789`, 160 bits, from
  libsodium; a key under 16 characters is warned about at the start, as the lockout counts per
  address and many addresses could guess it).
  Only a host that knows it can register games, so a public relay is not an open forwarder. A
  relay with no key takes any host (a LAN, a private relay). The host keeps the relay's address
  and key in Options > Online (`spectatorRelay`, `spectatorRelayKey`; the key shows as stars).
- **Spectators: the spectators' password**, set by the host per game on the Multiplayer screen
  (**Spectators**), separate from the players' **Password**; empty: the players' password is
  the spectators' too (so a game with a password stays closed to strangers). Both empty: anyone
  with the game id may watch.
- **The spectator limit**: `maxSpectators`, 1 to 12 in direct mode, 1 to 200 through the relay
  (`Server::MAX_DIRECT_SPECTATORS`, `MAX_RELAY_SPECTATORS`); the relay applies the host's limit
  and its own (`maxSpectatorsPerGame` 200, `maxSpectators` 1000 in all).
- **The relay's own limits:** games at once (50), connections per IP address (4); a connection
  with no hello in 10 s is dropped; an address that fails a password or the key 5 times in a
  minute waits a minute.
- **What it can't read ends that connection, not the relay.** The JSON a host or spectator
  sends is read with `Text`, `Flag` and `Number`, which give the default for a missing key or one
  of another type (nlohmann's `j.value()` throws then: a spectator's hello `{"game": 5}`, needing
  no key or password, ended the relay). Each packet is read inside a `try`; an exception is
  logged ("sent a packet the relay can't read") and that connection refused.
- **A spectator gets the map once** (`Conn::mapSent`): each copy is up to `maxMapMB` queued in
  ENet, and a spectator that kept asking (`MAP_STATE_WANT` again and again) made the relay queue
  it again each time. **And each of the host's mods once**: the list a spectator asks for (`'M'`)
  is kept without repeats, as a list naming one mod 256 times had the relay send it 256 times. **The host's listing is at most 8 kB** wherever it comes from
  (`KeptListing`: its registration's had no limit, and went to each spectator in `'w'`; a larger
  one is left out), **its list of mods at most 64 kB** (`MAX_MOD_LIST`, about 100 bytes a mod: a
  host with a longer one is refused), and the log shows at most 80 characters of each listing text. **Text from others is logged with control characters as `?`**
  (`Printable`: a spectator's name, its chat, the host's listing, the game version in a hello
  that the relay refuses as not the host's, at most 64 characters), so a newline in a name can't
  write a line into the relay's log that passes for its own.
- **JSON from others at most 32 levels deep** (`ParseJson`, for every packet's JSON): nlohmann
  writes and compares JSON by recursion, and a host's listing nested 100000 deep (`[[[[...`, under
  a MB) ended the relay with a stack overflow no `try` catches; deeper JSON is read as not JSON.
- **Each packet the relay keeps counts at least 4 kB** against `maxMapMB` and `maxModMB`
  (`Kept`), and each held one 64 bytes beside its own (`HELD_OVERHEAD`): a host that sent
  millions of 1-byte packets for every spectator (`'e'`), map parts or mod files, each counted as
  its byte, took the relay gigabytes, and each spectator who came a send for each. What every
  spectator gets first and the mods share one `maxModMB` (each had its own before); the map's
  offer is kept apart, always, the last one alone (`Game::mapOffer`): the host sends its mods
  first and the offer last, so at the limit the offer was dropped and spectators waited for the
  map for ever. The game
  sends a map as parts of 48 kB in at most 32 files, so the minimum costs a real map nothing.
- **ENet's memory for packets on their way in** (`dropLargeSenders`, `duplicatePeers`): ENet
  keeps a packet whole from its first part, up to 32 MB, and a connection may have 32 MB waiting
  and one more: 64 MB a connection, of a few bytes sent. Only a game's host sends large packets
  (a snapshot); any other connection with more than 1 MB on its way in is let go at once
  (`enet_peer_disconnect_now`; before, a bad hello of 4 MB was refused once all of it had come).
  And ENet itself takes `connectionsPerAddress` + 3 from one address (the relay refuses the one
  past + 1 in its words; two more for those on their way out): it took 4095. Probe checks
  `largepacket` (dropped within 1.5 s) and `peersperaddress` (the sixth waits 1.5 s: the relay lets
  the refused go after 3 s, and ENet keeps asking, so at 3 s it got in as often as not).
- **At most `maxTotalMB` (4096 MB) of all games together** (`totalKept`, `room`, `addUpKept`):
  each game's limits alone were 38 GB at the 50 games of the default, so a few hosts could take a
  small server's memory. What every game keeps is added up every 250 ms, and what comes in between
  adds itself. At 7/8 of it a new host is refused ("The relay is full", 60 s); past it a map or
  mods are not kept (the spectator who asks for the map is told the relay had no room), and the
  game that keeps the most of its play ends (`endPlay`: only play grows it past the limit, as maps
  and mods stop at it). Probe check `totalmemory` (a relay of 3 MB).
- **At most `maxGameMB` (256 MB) of a game besides its map and mods** (`keptTooMuch`): the turns
  since its base and what it holds for the delay. At half of it the relay asks the host for a
  fresh snapshot (the turns before it go); past it the host is refused ("The game sent more than
  this relay keeps of a game") and the game ends, its spectators told why. A real game is a few MB
  an hour; a host that sent large turns, or large packets held 10 minutes each (`'Q'`), had no
  limit but the relay's memory. The `'K'` batches made of the turns for spectators who come
  (`Turns::catchUp`) are the same turns again and aren't counted (`Turns::turnBytes`): counted,
  the first spectator who came to a long game doubled the count and ended the game for all.
- **What goes to a connection waits in its own queue** (`Conn::queue`, `RelayServer::pump`):
  ENet queues everything it is given, a command of about 100 bytes for each 1.4 kB fragment and
  each connection, so the map, the mods and the turns sent at once to 200 spectators were GBs of
  ENet's queue (7% of 256 MB of map for each), and a spectator that acknowledged slowly, never
  timing out, made it grow with all it was sent. Now each connection's packets wait in its queue
  (shared: a place each; a chat line, the game's end and the relay's notices to all are one
  packet for all too, so a spectator slow to take them holds a place for each, not a copy:
  counted 4 kB each against the limit below, a copy each would have been 50 MB a spectator in
  half an hour of the most chat the relay lets through) and ENet gets up to 256 kB of it
  (`SEND_AHEAD`, four of its 64 kB windows) once it has sent and been acknowledged all it had. A
  spectator with more queued than all a game may keep, its map and mods besides (`maxGameMB` +
  `maxMapMB` + `maxModMB`, the start, its file and the map's offer, 32 MB each at most, + 64
  MB), takes the game slower than it goes and is let go ("your connection to the spectator relay
  was too slow for this game"). A connection let go (`Conn::close`) is disconnected once its
  queue went out, or after a minute.
- **A spectator who chats too fast is told so once** (until a line of its goes through again):
  each line over the limit was told it, so a spectator sending 2-byte lines had the relay queue
  a reply for each.
- **The host's list of mods is passed on as the spectators' game reads it** (`KeptMods`: each
  entry an object, its index a number, its name and logic texts; nothing else): it was passed on
  as the host sent it, and `{"list": [1]}` ended each spectator's game. A list of another shape
  is refused ("Bad list of mods").
- **A flood of packets can't hold the rest of the relay's work**: it handles at most 4096 ENet
  events before its tick (held turns released, keep-alives, drops), and a `relay.json` there that
  it can't read stops it (it ran with no key and the default limits).
- **The games one address registered count against it while still on the relay**: at most
  `connectionsPerAddress`, its games whose host left and that play out what is held too ("Too
  many games from this address", with the seconds until the first is over). A host that
  registered, held a packet back 10 minutes (`'Q'`) and left, again and again, held every place on
  a relay with no key. What a host holds back as it leaves is at most its game's delay, which is at
  most 600 s (`MAX_DELAY_SECONDS`, the game's `MAX_SPECTATOR_DELAY`).
- **What spectators and hosts send goes on and into the log as UTF-8** (`ValidUtf8`, `CutUtf8`):
  a byte that begins no whole, shortest, valid character is '?', and a chat line of more than 200
  bytes, a name, a version or a listing's text is cut where a character begins. The bytes went on
  as they came, cut inside a character; the game's JSON (nlohmann's `dump`) throws on them. The
  spectator's own hello cuts its name the same way (a long name cut inside a letter made its
  `dump` throw).
- **What one address's connections do goes into the log `logLinesPerMinute` (30) lines a minute at
  most** (`LOG_OF`, `mayLog`, `logMinute`; probe `logbudget`): refusals, watching and leaving, a
  start, mods or a map sent, no hello, too slow, chat; and as many again of its games
  (`LOG_GAME`): registered, started, a listing, the host gone or back, ended. The rest is counted,
  one line each an address a minute. One address that connected, was refused and came again, or watched and left
  again and again, wrote a line each time, without end; so did a host that sent its game's start
  again and again, for each packet. The relay's own lines and its status are not counted. (test_protocol's main relay: 1000000, as
  all its checks come from 127.0.0.1.)
- **A host's listing goes into the log every 5 s at most, its mods' end once** (`listingLoggedAt`,
  `'z'`; probe `logflood`): one sent with every packet wrote a line each, without end. A listing
  of `MAX_LISTING` or more is not read at all (it was parsed, then left).
- **Fuzzed** (`wkbai-relay-probe <port> fuzz`, 20 s in test_protocol): hosts, spectators and
  strangers send random packets and packets near the real ones with bytes changed, cut or added,
  leave and come back in another role; then a new host is let in and a spectator gets its turns.
  It prints its seed; `WKB_FUZZ_SEED` and `WKB_FUZZ_SECONDS` run one again or longer.

The game's side takes the relay as anyone's program, as it is (a relay of its own a host or
spectator didn't run could send it anything):

- **A spectator reads only a relay's packets from it** until its own server runs the game
  (`Client::relayLink`): its lobby text, a refusal, the AI General files, the map, the relay's
  own and the stream. The host's game messages from it (an object of a blueprint it lacks, a
  terrain file the relay names) were read as from a host. It answers the relay's challenge once
  (each answer is a password hash of 64 MB).
- **The host's Lua AIs a spectator writes have file names only** (`lockstepGuestClients`): a
  name as `../../x` or an absolute one wrote outside `saved/Lockstep/LuaAI` (now kept in memory).
- **A turn played already or 2^22 steps on is not kept** (`MAX_TURNS_AHEAD`): one 2^31 steps on
  had the spectator catch up for ever, and steps behind were never let go. A stop (`'D'`) or a
  name (`'N'`) too short to hold what it says is read as far as it goes.
- **The turns a spectator holds ahead are 1 GB at most** (`LockNet::heldBytes`, `maxHeldBytes`):
  past it the game stops. A turn of 65535 empty messages is 196 kB sent and 2.6 MB kept; millions
  of them were all kept. (A game's own: a few MB for hours.) A turn sent again replaces the one
  held, counted once.
- **The host's mods written under HostMods are 4 GB and 100000 files at most a session**
  (`hostModBytes`, `hostModFiles`): a relay's million files of a byte each were a million writes.
- **A host's file names are ones Windows takes as a file's** (`FileNameOk`; its mod files'
  each part, `Client::HostModPathOk`; its Lua AIs' and its map's folder too): no part
  a device's name (`CON`, `NUL`, `COM1`, `LPT9`, with an extension or a superscript digit too),
  none empty, `.`, ending in a dot or a space, or with `<>:"|?*` or a control character. On Windows
  10 a file a relay named `COM1.lua` went to the serial port, one named `CON` to the console. A mod
  made on Windows has no such name (one made elsewhere with one couldn't be used on Windows).
- **The host's AI General files are 4096 files and 64 MB at most** (`hostFilesBytes`), a name 256
  bytes: parts with no end were kept in memory until it ran out, and names weren't counted.
- **A path from text that isn't UTF-8 has its bad bytes as U+FFFD** (`PathFromUtf8`,
  `Utf8Repaired`): on Windows the path threw, so a host mod file's or a map's name from a relay
  ended the program.
- **The host takes a game id from a relay only as the relay makes them** (`Relay::ValidGameId`:
  1-32 letters, digits, `-` and `_`), else it leaves that relay ("not a wkbai relay?"): the id
  went into the `R|relay|game|key` line guests looking for a place read, and one with `|` or a
  line break added seats of its own. **A relay's refusal is one line of 200 bytes at most**
  (`relayRefusalReason`), UTF-8, its seconds 5-3600: its reason went to the chat as sent. Its
  count of spectators (`'n'`) is 200 at most: 2^31 and more were negative in the listing. Its
  count and its wish for a fresh snapshot (`'q'`) are logged when they change: a relay sending
  them with every packet filled the host's log.
- **A host's or relay's lines for the screen are one line of UTF-8** (`HostLine`): what the game
  waits for (`'W'`) 1000 bytes at most, a stop's reason (`'D'`) 500, a chat line (`'X'`, or before
  the start `NETCLIMSG_TEST`) 500, a refusal (`NETCLIMSG_JOIN_REFUSED`) 500, a map's title 200. A
  megabyte of either was measured and drawn every frame.
- **The client keeps the last 1000 chat lines** (`Client::addChat`, `MAX_CHAT`; past it the
  oldest 500 go, counted in `chatTrimmed` so the game screen's place stays right): a host or relay
  sending lines without end had each kept, and the lobby copied them all every time one came.
- **Fuzzed** (`Test_HostileRelay`, test_builtin: `WKB_FUZZ_SEED`, else 1): 4000 packets a relay
  may send with fields random, cut short or added to, to the client before the start, and 4000
  turns, stops and the relay's hashes to the game's guest; no end of the program, no file outside
  HostMods. (It found the path above on its second seed.)
- **Texts of a relay's welcome, mods and start** (`Test_HostileRelay`): the game's name, host and map
  100 bytes each and a delay of `MAX_SPECTATOR_DELAY` at most; 1000 mods of the host
  (`Client::MAX_HOST_MODS`), names 200 bytes; the players' names 100 bytes, in the start and the
  turns.
- **Packets and lines without end** (`Test_HostileRelay`): the host keeps only the relay's last
  keep-alive for the game (all were kept, faster than the game reads them) and logs its count of
  spectators once a second at most; a spectator shows 300 of the relay's lines at once, then 100 a
  second (`LineRate`), and logs 200, then 20 a second; a map offered with a path past 1024 bytes
  or a hash past 64 is left out.
- **Addresses** (`WithPort`, `LocalAddressKind`): the relay's port is 1235 also after a `:` with no
  port or a wrong one (it was the game's 1234); a host whose relay's address only its computer or
  its network reaches is told so once; `address/game/key` joined with Enter or Join is watched.
- **The host's game waits for no relay** (`Test_HostileRelay`): one that refuses the game for now
  and falls silent, and a name that isn't found; no tick of the host takes 400 ms. The host's chat
  says a failure once, not again at each try (the log has them all).
- **The host, refused by the relay after it took the game** (the game grown past `maxGameMB`),
  takes the relay's peer out of the game and the listing no longer sends spectators there: the
  peer stayed, holding every turn for the rest of the game. A connection lost stops holding
  what the game still sends it (`Link::gone`), and a relay's "try again in" is 5 s at least.

The stream's order holds when the host comes back: what every spectator gets first (`'e'`) goes
at once only to spectators past their mods (one still mounting them gets it once, after); a host
that takes its game back keeps `hasMap`, so a spectator who comes before the map's offer arrives
again waits for the map instead of watching without it; the host back with the same offer
(`mapAgain`: byte for byte, so the same map) keeps the parts the relay has and skips as many of
those it sends again (`mapSkip`), so a spectator getting the map when the host's connection
dropped gets the rest, not the map again from the start and the offer twice; and the spectators
told to join again (the host's new start) are not started on the new one as they leave. A
spectator let in before the host's first map offer (it gets it when it comes) waits for the map
then, as one who comes after (it was started without it); one sent an earlier map asks for the
new one. And the host's stop (`'D'`, the game stopped while the host stays) is kept
(`Game::stopped`): a spectator who comes after it gets it after the turns, where it waited at
the last turn until the game left the relay.

Direct mode (subtask 4): the hello's password is checked against both. The players' password lets
a guest play; the spectators' password alone lets it only watch (`ClientInfo::watchOnly`): no
position in the lobby (its `slot` and `ready` requests dropped), no place in a running game (only
the spectator places are offered, a seat refused).

### Passwords are never sent in the clear

ENet does not encrypt. (The players' password is still sent as text to the host, as before.) For
the relay:

- The host makes a random salt and sends the relay `verifier = Argon2id(password, salt)`
  (libsodium `crypto_pwhash`, interactive limits), never the password. (Concept: BLAKE2b. Argon2id
  is slow on purpose, so a recorded exchange is hard to try passwords against.)
- A spectator gets the salt and a fresh nonce in the challenge, works out the verifier from the
  password its player typed, and sends `proof = BLAKE2b(key = verifier, "wkbai-spectator\n" +
  nonce + "\n" + game id)`. The relay compares it with its own in constant time.
- The relay key works the same way: `BLAKE2b(key = BLAKE2b("wkbai-relay-key\n" + key),
  "wkbai-relay-host\n" + nonce)`.

What this does not do: the game stream itself is readable on the wire, as the players' is. That is
accepted: it is already `delay` old and meant to be watched.

### A spectator cannot send orders

1. The relay never sends anything from a spectator to the host. Of a spectator's packets it reads
   only chat and passes it to that game's spectators (at most 5 lines in 10 s, 200 bytes each).
   A line starts with its spectator's own name, as the game writes it (`Name (spectators): `,
   `Name: ` from the lobby screen); one signed with another's (`Host: I give up`) gets the
   sender's put first, as a host does for its guests.
2. The host takes nothing from the relay peer but its keep-alive.
3. The relay's place is a spectator's, whose orders `acceptsMessage` refuses anyway.

A spectator's own computer plays the turns with its own local client in the relay's place; its
orders go only to its `hostLink`, the relay, which drops them.

### The relay cannot change the game

- The players' game does not depend on the relay: the host takes nothing from it, never waits for
  it, never compares its hashes. A relay that lies, stalls or crashes changes nothing for the
  players.
- It never sees the game live (the delay is held by the host).
- It could show its spectators a different game than the real one. Against that: the host's
  state hashes go to the relay too (`RELAY 'H'`) and every spectator compares them with its own
  (`lockstepCheckHostHash`; "LOCKSTEP spectator at step n: m host hashes compared" in its log). A
  broken or changed stream stops the spectator as "out of sync with the host"; it can join
  again.
- A relay that forged the hashes too is caught by the host's signatures. The host makes an
  Ed25519 key per game (`Relay::HostKeyPair`, libsodium) and every `Relay::SIGN_EVERY` (25)
  hashed steps (250 steps, 5 s) sends `RELAY 'S' <from> <to> <every> <signature>`: the signature
  of `"wkbai-host-hashes\n" + from + to + every + BLAKE2b-256(<step u32> <hash u64> of each hashed
  step from..to)` (`Relay::HashesMessage`, `Server::relaySignHashes`). The start the relay gets
  names the public key (`"hostKey"`, hex).
- The spectator is told the key outside the relay, as its fingerprint (`Relay::HostKeyFingerprint`:
  the first 10 bytes of BLAKE2b of the public key, 20 hex digits): the listing's `"relayKey"`, the
  places screen's `R|<address>|<game>|<fingerprint>` line, or typed as `relay/game/fingerprint`
  (the host's chat shows the whole line). `Server::watchHostFingerprint` holds it; at the start
  (`lockstepGuestBegin`) a `"hostKey"` with another fingerprint stops the spectator at its first
  hashed step ("not the host's game: the spectator relay names another key").
- The spectator checks each `'S'` against its own hashes of those steps, not the host's `'H'`s:
  a good signature means its own state was the host's at every hashed step of the range
  (`lockstepCheckHostSignatures`; "LOCKSTEP spectator at step n: m host signatures checked" in its
  log). A bad one stops it ("not the host's game: the host's signed state hashes ... differ").
  Signatures of steps before its first hash (a snapshot's) are dropped; ones it isn't at yet wait.
- Withholding the signatures doesn't help a relay: once caught up, a spectator stops when no
  signature checked out for 3 ranges (750 steps) plus the turn delay.
- Typed without the fingerprint, the spectator takes the relay's `"hostKey"` as it is (the relay
  is then trusted; its chat says so), and still compares the hashes.
- Each spectator checks the start's fingerprint against its own (game set, map, Lua, settings), as
  every guest does, and logs what differs.

**Tested without the game:** `wkbai-relay-probe` (`relay/RelayProbe.cpp`, built beside the relay,
not released) is a host and spectators as small ENet clients that send the relay what a changed or
broken client might: hellos of the wrong JSON types, a map asked for while it comes and asked for
twice, a map over `maxMapMB`, one mod asked for again and again, a 100 kB listing and a 100 kB list
of mods, a line break in a name, 20000 turns for a spectator who comes later (all, in order, a
turn sent again kept once), a game that sends past `maxGameMB`, JSON nested 100000 deep, a line
break in a hello's game version, 2000 one-byte packets for every spectator, the map's offer
after they filled `maxModMB`, the map sent again by a host back from a drop (its key's signature),
a second host on a full relay, a rematch under the same game id while the last game plays out its
delay (refused for now, then let in), 200 chat lines at once (told "too many lines" once), a list
of mods with an entry not an object and one with a key too many, a game stopped before a spectator
came. `test_protocol`
(tests/test_spectator_relay.py) runs it against two relays it starts, in seconds; each check fails
on a relay from before its fix. By hand, `wkbai-relay-probe <port> soak <games> <spectators a game>
<seconds>` runs many games at once: each host sends a turn every 20 ms, the spectators come at
different times, one a game leaves and comes back every 10 s, and each checks it has every turn
from the start, in order.

**Under load** (`soak`, 20 games of 20 spectators for 10 minutes, a spectator a game leaving and
coming back every 10 s, 248 times in all): every spectator had every turn, in order; the relay
used at most 33 MB and 15-50 % of a core (the relay from before, 22 MB: the shared packets below
are kept). What failed at first was the soak's own client: one socket for 100 connections, whose
256 kB buffer overflowed with the bursts to spectators who came back (a datagram dropped is sent
again only after a round trip's wait, holding back all behind it); it now asks for 8 MB. The relay,
one socket for all its hosts and spectators, asks for 4 MB each way (on Windows it gets them;
Linux caps them at `net.core.rmem_max`/`wmem_max`, and the relay logs at start when it got less).
A spectator who comes gets the turns as shared packets (`Turns::catchUp`), so slow spectators who
came to a long game don't each hold a copy.

### What the relay stores

Per game: the listing, the verifier and salt, the `'e'` packets, the map's parts, the base and the
turns since. The turns are one string, one after another, with each one's step and where it
begins (`Turns`, 8 bytes a turn beside its own 6 or more): a `std::map` of a string each was about
90 bytes for an empty turn, 16 MB an hour of a game, and a game that asks for no snapshot (no
spectator came late) keeps every turn from its start. 9 games of 20000 turns took the relay 16 MB,
now 4 MB. A spectator who comes gets them as `'K'` packets of up to 60000 bytes (`catchUp`): the
full ones are kept and shared by all who come after, one ENet packet each as the map's parts
are, and only the last is made for each; they count against `maxGameMB` with the turns. (A copy
each: 200 slow spectators who came to a long game held 200 copies of its turns until sent.) What goes to many spectators (the `'e'` packets, the map's parts, the mods' files,
the base, the game stream) is one ENet packet shared by all it is queued for (`Shared`: ENet
counts who holds a packet, as `enet_host_broadcast` shares one, and the relay holds a count of its
own while it keeps it), not a copy each: ten slow spectators who asked for a 30 MB map took the
relay 359 MB, now 58 MB. Nothing on disk; a game is dropped once its host left (or didn't come back within
`hostReturnSeconds`) and every held packet went out (its spectators are told "the game's host
left"). It logs to its console: games registered and
ended, spectators who come and go with their address, refusals, the spectators' chat, a status
line a minute (an empty relay, no games and no connections, writes one and then one an hour). The
status's kB sent and received are 64-bit totals: each status adds ENet's `totalSentData` and
`totalReceivedData` (32-bit bytes, which wrapped after 4 GB) and sets them back to 0. It also says
what the relay keeps in all, and for each game its step and what it keeps (`Game::kept`: its map,
mods and base, and of those the turns and held packets, `Game::stream`, that `maxGameMB` counts),
so an operator sees a game near its limit before it ends.

It stops on SIGINT and SIGTERM (`systemctl stop`), and on Windows also on Ctrl+Break, its console
window closed, logging off and shutting down (`OnConsole`: those ended it at once, and its
spectators learned it from a time-out). It tells the streaming spectators "the spectator relay is
shutting down", lets everyone go and waits 2 s for that to be sent; Windows ends a program whose
window closed within 5 s of the handler returning, so the handler waits for `main` to finish.

## The host's mods

A host that sends its logic mods to its guests (`modPolicy` 1, "the host sends its own") sends
them to the relay too, once it registered: the list in its registration (`"mods"`: each mod's
index, name and logic hash, and whether the load order is custom), then every file at once
(`RELAY 'f' <index> <time> <path> <data>`, not held back: they are no part of the game's time),
then `'z'`. The relay keeps them (at most `maxModMB`, 256 MB, a game).

A spectator of such a game gets the list right after the welcome (`'l'`), before anything else.
Its client (`Client`, relay `'l'`) uses its own copy of a mod with the same logic, and asks for
the rest (`'M' [index, ...]`); the relay sends their files (`'f'`, as the host's, written under
`HostMods\<index>\` by `Client::writeHostModFile`), then `'z'`. The menu mounts them for this
game, as for a guest of the host (`SetSessionMods`; this computer's own logic mods are off), and
says `'k'`. Only then does the relay send the AI General files, the map's offer and the game. On
leaving the game they are unmounted and `HostMods` is deleted, as for a guest.

With the other mod policies the host sends no mods: a spectator needs the host's logic mods
already, as a guest does (the start's fingerprint differs otherwise).

## Settings

Kept with the save game (the lobby's, `Server::aiSettingsText`): `spectatorMode` (0 direct, 1
relay), `spectatorDelay` (seconds, 120), `maxSpectators`, `relaySnapshotEvery` (minutes, 5).

Not in the save game, as the players' password is not: the spectators' password. The relay's
address and key are wkbai settings (Options > Online): they belong to the computer and the relay,
not the game.

## Matchmaking

A game in relay mode lists the relay's address, the game id and the host key's fingerprint
(`"relay"`, `"relayGame"`, `"relayKey"` in `GameListing`'s JSON) once the game is on the relay, and the spectator count the relay reports.
Find Games shows "(relay)" beside it and **Watch game** connects to the relay, not to the host.
On the Multiplayer screen, `relay address/game id/fingerprint` in **Host address** and **Watch (relay)** do
the same by hand. The places screen's **Watch through the relay** takes a guest of the host there.

The relay is told the game's listing too (`QuickStartMenu::updateListing`: name, host, map, version,
players and places, running): in the registration, then again (`RELAY 'i'`) whenever it changed,
at most every 5 s (`RelayHost::tick`; at once, as nothing of the game's state is in it). The relay
logs it, lists each game with it in its minute's status, and gives it to each spectator in its
welcome (`'w'`'s `"listing"`: "Watching <name> (<host>, <map>, n players) through the spectator
relay" in its chat).
## Tests

`tests/test_spectator_relay.py`, in processes of their own over ENet on this machine (the relay,
a host and a guest, spectators):

- test_watch: the game on the relay with a key, 5 s late (the relay's base no sooner than 4 s after
  it registered); a spectator with the spectators' password and the host key's fingerprint (from
  the host's chat) catches up from the relay's snapshot, watches (no player), compares the host's
  hashes and checks the host's signatures; one given another fingerprint is stopped; a wrong
  password is refused; the
  spectators' chat reaches the relay and no player; a guest of the host is sent to the relay by
  the places screen and catches up; the players' game goes on in step; the host is told of 2
  spectators;
- test_wrong_key: a wrong relay key is refused, the game goes on;
- test_mods: a host with a logic mod of its own and modPolicy 1 puts it on the relay; a spectator
  without it gets it from the relay, mounts it, catches up and checks the host's signatures;
- test_direct_password: direct mode, a guest with the spectators' password gets no place and
  watches; a wrong password is refused.

- test_snapshot_refresh: the relay run with `--snapshot-age 20` (its `snapshotAgeSeconds`, 300 by
  default): a spectator who comes once the base is older asks the host for a fresh snapshot
  through the relay; the host makes it, the relay keeps it, and a spectator who comes after starts
  from it; both check the host's signatures;
- test_end_flush: with a 20 s delay the host leaves once its spectator watches (`lobbyTest`
  `"leaveFile"`, written by the test: a fixed step came too early when a first start in a new
  user folder spent minutes making the ground's transitions):
  what the relay link held goes out at once with `'Q'`, the relay plays it out on time (at least
  12 s after the host left), and its spectator stops at the last step with "the game's host left".

- test_relay_dropped: the relay killed in the middle of the game: the host notices, its spectator
  stops ("the spectator relay's connection was lost"); a relay started again on the same port
  gets the game again from the host (the same id and key, a fresh snapshot) and a new spectator
  watches it; the players' game never stops.

- test_map_download: the host plays a map folder of its own (made by wkbai's MapFolderNew test, as
  in tests/test_net_maps.py); the host puts it on the relay, a spectator without it downloads it
  there before the game comes, and watches on that copy (its `netmaps`).

- test_host_dropped: only the host's connection to the relay is cut (`lobbyTest`
  `"dropRelayFile"`: when that file appears, the host resets its ENet peer without a word to the
  relay, as a lost network would). The relay keeps the game; the host comes back in 10 s and takes
  it back (`"hostAgain"`), whether or not the relay had noticed the drop yet. Its new start tells
  the old spectator to join again ("the spectator relay lost the host for a moment"); a new
  spectator watches; the players' game never stops, and the relay never ends the game.

Not covered by a test yet: the relay tests on Linux or macOS (they drive wkbai, which is built on
Windows only); there the relay is only built and started (`build-relay.yml`).
