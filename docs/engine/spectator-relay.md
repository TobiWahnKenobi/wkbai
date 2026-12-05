# Spectator relay (concept)

Status: concept for timeline phase 19, subtask 1. Nothing here is built yet. The open choices are
listed at the end; the rest is the proposal.

## Why

Today a lockstep game's spectators are guests of the host like the players (`allowSpectators`,
`maxSpectators`, `ClientInfo::spectator`, `NETCLIMSG_SPECTATOR`). Each one is a peer: it joins by
a `'J'` turn, gets the start or a snapshot (`lockstepSendJoins`) and then every turn (`'T'`) from
the host. So:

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
                       +-- the turns go to the relay only after the delay      |  |  |
                                                                    spectator 1  2  ... n
```

Goals:

1. The host's cost does not grow with the number of spectators.
2. The relay cannot change the players' game, hold it back or stop it.
3. Spectators cannot send anything that reaches a player's game.
4. Spectators, and the relay itself, never see the game less than the delay behind.
5. The relay is a small headless program without the game's data: it can run on any small server.

## The pieces

**The relay** (subtask 2): a headless program of its own (`wkbai-relay`, Windows and Linux),
ENet like the rest of wkbai's networking. It does not run the game and does not link the game's
code or need its files: it stores and forwards packets. One relay can carry several games at once,
each under a game id. It listens on one UDP port (default 1235, the game's 1234 + 1, settable).

**The host** (subtask 3): in relay mode it connects out to the relay (so the host needs no open
port for spectators) and registers its game. To the host's lockstep code the relay is one more
peer, marked as the relay (`LockNet::Peer::relay`), in a client place that is a spectator's. Direct
spectators are off in relay mode.

**A spectator**: the normal game, in the lockstep guest's code path (`lockstepGuestClients`,
`lockstepGuestBegin`, `lockstepGuestStart`, `lockstepGuestNetwork`), with the relay as its
`hostLink`. It gets the same `'F'`, `'B'`, `'K'`, `'T'`, `'W'`, `'D'`, `'X'` packets a late
guest gets from the host, in the same format. Every spectator of a relay plays the relay's client
index (the `"you"` of the relay's start): it is a spectator's place, so the game treats each of
them exactly as it treats a direct spectator today (no player, no fog, statistics of everyone).

## The host and the relay

### Connecting

1. The host opens an ENet connection to the relay's address (the lobby's relay setting).
2. The relay sends a challenge: a random 32-byte nonce.
3. The host answers with its hello: the relay protocol version, its network version
   (`wkbai-net-4`), the game id it wants (empty: the relay makes one), the proof of the relay key
   (below), and the game's listing data (name, map, players, places, delay, spectator limit,
   whether a spectator password is set) plus the spectator password's verifier (below).
4. The relay answers welcome (the game id) or refused (the reason: wrong key, relay full, version).

The host does this in the lobby, before the start, so the relay is a guest of the start. If the
relay is switched on in a running game, or the connection drops and comes back, the relay joins
as a late guest would (see "Late spectators"; after a drop it says which turn it has, and the host
sends from there out of its turn log `LockNet::log`, so spectators who stayed on the relay see only
a pause).

### What the host does differently for the relay peer

- **It never waits for it.** `lockstepLeadAllowed` is unlimited for it (as for spectators today);
  the start does not wait for its `'R'`; its fingerprint is not compared (it has none: it runs no
  game); `lockstepDropStalledAfter` does not apply. A relay that stalls or dies costs the players
  nothing.
- **It takes nothing from it into a turn.** The host reads only the relay's keep-alive (`'A'`
  without a hash, the turn it has) and its control messages (spectator count, snapshot request).
  Any `'C'` from the relay is dropped before `ln.pending`, unread. Even if one got through, the
  relay's client index is a spectator's and `acceptsMessage` ignores its orders already.
- **Its hashes are never compared**, so it cannot make anyone leave the game as out of sync.
- **It gets everything only after the delay** (next section).
- **Its join and leave are turns once**, not once per spectator: the relay's own `'J'` at the
  start (or when it connects), `'L'` when it goes. Spectators coming and going on the relay are
  invisible to the players' computers and to recordings.

## The delay

A spectator sees the game `spectatorDelay` seconds behind the players (proposal: 120 s by
default; 0 to 600 in the lobby; 0 only with a warning, since then a spectator is as good as a
second screen with no fog).

**The host holds the delay, not the relay.** The host keeps the relay's packets in a queue, each
with the time it was made, and sends each one to the relay only when it is `spectatorDelay` old.
So the relay never has anything newer than the delay: a relay run by someone else (or broken into)
cannot be used to watch the game live. The queue is small: a turn is about 6 bytes empty and a few
hundred with orders; 120 s at 50 steps a second is 6000 turns, a few hundred kB at most, plus a
snapshot when one is waiting.

Everything for the relay goes through that queue, in order: the start, the turns, the snapshots,
the host's state hashes, the "Waiting for..." line (`'W'`), the stop (`'D'`) and the lines for the
spectators' screens. Spectators' own chat does not (it goes from spectator to relay to spectators,
all of whom are behind by the same delay).

- The delay is wall-clock time at the host. A paused game's steps are turns too, so the spectators
  see the pause where it was. Players' chat is in the turns and comes with the delay.
- At the game's end, or when the host leaves, the host sends what is still in the queue at once,
  each packet marked with the time it may go out (`'Q'`: milliseconds left), and the relay holds
  each one that long. Then the spectators see the end of the game too. The relay sees the last
  minutes early, but the game is over by then.
- If the host's program ends without that (a crash), the spectators lose the last `delay` seconds
  and see "the host left".
- Spectators' own pace: they keep a buffer of turns as guests do (`bufferTarget`); a spectator who
  falls behind plays flat out to catch up, as a late guest does.

Direct spectators (subtask 4 keeps them as an option) have no delay in this concept: the host
would have to hold every turn back for each of them, and they would still be peers whose joins
are turns. Option: give them the same host-side queue per spectator. Not proposed for now; relay
mode is the one for public games.

## Late spectators: the snapshot

A spectator who comes during the game needs the game as it was `delay` seconds ago. The relay
cannot make a save (it runs no game), so it keeps one the host made:

- The relay keeps, per game: the start (`'B'` and, for a save game, the file `'F'`), the newest
  snapshot it has (a save, `'F'`, and its start `'B'` with `"snapshot"`, `"snapshotStep"`, the
  clients as they were then), and every turn since that snapshot (since the start while it has
  none).
- A new spectator gets the newest snapshot and the turns after it at once (`'F'`, `'B'` with
  `"catchUp"`, `'K'` in 60 kB packets, as `lockstepSendJoins` does now), then the turns as they
  come. It plays flat out until it is at the stream's head (a guest's catch-up), then at the game's
  pace. No waiting for the host.
- Fresh snapshots: when a spectator joins and the newest snapshot is more than `snapshotEvery`
  minutes of turns old (proposal: 5), the relay asks the host for a new one. The host makes it at
  the next step boundary, as `lockstepSendJoins` does (and waits for spread orders the same way),
  and puts it into the delayed queue at that step: it reaches the relay in order, after the delay,
  like every turn. The host makes at most one per `snapshotEvery` minutes whatever the relay asks,
  so the cost to the players is bounded: one save (80 ms on 6 Player Tribes Unite at 5 minutes,
  1.3 MB) every 5 minutes at most, only while spectators come. A spectator who joins meanwhile takes
  the older snapshot and catches up for longer.
- When the game cannot be saved the same (a Lua AI without saveState: `luaStateText`'s
  `saveable`), the host answers "no snapshot" and the relay serves the start and every turn, as a
  late guest gets today. The relay then keeps the whole turn log (about 10 MB an hour of a busy
  game).
- A spectator out of sync (below) asks the relay for the game again and gets the newest snapshot.

Considered and not proposed:

- **The relay runs the game headless** and saves its own snapshots: no save on the host at all,
  but the relay would need the game's files, the same build and CPU per game, and the Lua AI state
  problem stays. The relay would stop being a small program anyone can run.
- **The host sends a snapshot per spectator** (what it does for direct spectators now): the cost
  grows with the spectators again.

## Messages

All packets are ENet reliable on channel 0, as the game's are. The game's own lockstep packets go
through unchanged (`NETCLIMSG_LOCKSTEP` + kind, `NETSRVMSG_LOCKSTEP` + kind). The relay's own
messages get one new type byte each way, `NETCLIMSG_RELAY` (relay to host or spectator) and
`NETSRVMSG_RELAY` (host or spectator to relay), followed by a kind letter.

Host to relay (all but the hello through the delayed queue):

| Packet | What |
|---|---|
| `RELAY 'h'` | hello: protocol version, network version, game id, key proof, listing JSON, password verifier and salt |
| `RELAY 'i'` | listing update (players, places, map, running): the relay's answer to a matchmaking listing |
| `LOCKSTEP 'F' 'B' 'K' 'T' 'W' 'D' 'X'` | the game stream, as a guest gets it |
| `RELAY 'H'` | the host's state hash: step, hash (every `hashEvery` steps; today hashes only go guest to host) |
| `RELAY 's'` | a snapshot follows (`'F'` and `'B'` after it); or "none possible" |
| `RELAY 'M'` | the host's map package for spectators who lack it (`NetMaps` parts), once |
| `RELAY 'Q'` | at the end: the next packet may go out in n ms |

Relay to host:

| Packet | What |
|---|---|
| `RELAY 'c'` | challenge (nonce) |
| `RELAY 'w'` / `'r'` | welcome (game id) / refused (reason) |
| `LOCKSTEP 'A'` | keep-alive: the turns it has (no hash) |
| `RELAY 'n'` | how many spectators it has (for the host's lobby, listing and the limit) |
| `RELAY 'q'` | please make a snapshot |

Spectator to relay:

| Packet | What |
|---|---|
| `RELAY 'h'` | hello: protocol and network version, game id, name, password proof, build |
| `NETSRVMSG_MAP_STATE` | its copy of the map (has it, send it) |
| `LOCKSTEP 'R' 'A'` | ready, and how far it is (the relay uses them for flow control, never forwards them) |
| `LOCKSTEP 'C'` | only spectator chat (`NETSRVMSG_TEST`) is read; every other kind is dropped |
| `RELAY 'g'` | give me the game again (it went out of sync) |

Relay to spectator: `RELAY 'c' 'w' 'r'` as to the host, the map offer and parts
(`NETCLIMSG_MAP_OFFER`, `NETCLIMSG_MAP_FILE`), the game stream, `RELAY 'H'` hashes, and `'X'` for
spectators' chat lines and the relay's own notices ("the host left", "the relay is shutting down").

## Security

### Who may connect

- **Hosts: the relay key.** Each relay has a key in its own config file (a random string the
  operator makes; `relay.json`). Only a host that knows it can register games, so a public relay is
  not an open forwarder for anyone's traffic. A relay with an empty key takes any host (for a LAN
  or a private relay). The host keeps the relay address and key in its wkbai settings.
- **Spectators: the spectator password** (subtask 4), set by the host per game, separate from the
  players' lobby password. Empty: anyone with the game id may watch.
- **The spectator limit** (subtask 4): `maxSpectators` applies on the relay too (proposal: up to
  200 in relay mode, 12 direct as now); the relay has its own overall limit in its config.
- **The relay's own limits:** games at once, spectators per game and in all, connections per IP
  address (4), hellos per second; a connection that has not said a valid hello in 10 s is dropped.
  An IP address that fails the password 5 times in a minute waits a minute.

### Passwords are never sent in the clear

ENet does not encrypt. The lobby password today is sent as text. For the relay:

- The host makes a random salt and sends the relay `verifier = H(salt, password)`, never the
  password.
- A spectator gets the salt and a fresh nonce in the challenge, works out the verifier from the
  password its player typed, and sends `proof = MAC(verifier, nonce + game id)`. The relay checks
  it against its own. Someone listening sees neither the password nor anything they can replay.
- The relay key works the same way (`MAC(H(relay key), nonce)`).

H and MAC: BLAKE2b and its keyed mode, from **Monocypher** (a single C file, dual licence BSD-2-Clause
or CC0, GPL-3 compatible; notice at the code and in THIRD-PARTY-NOTICES.md). wkbai's SHA-256 today
is Windows' BCrypt (`BuildIdentity.cpp`), which the relay on Linux cannot use. Monocypher also has
Ed25519 for the signing option below.

What this does not do: the game stream itself is readable on the wire, as the players' is today.
That is accepted: it is already `delay` old and meant to be watched.

### A spectator cannot send orders

Three walls:

1. The relay never sends anything from a spectator to the host. Of a spectator's `'C'` it reads
   only chat and passes it to the other spectators of that game (`'X'`, rate-limited like
   `chatAllowed`, at most 200 characters). Everything else is dropped.
2. The host takes no `'C'` from the relay peer at all.
3. The relay's client place is a spectator's, whose orders `acceptsMessage` refuses anyway.

A spectator's own computer plays the turns with its own local client in the relay's place; whatever
its interface sends stays on its own computer (the guest code sends orders only to `hostLink`, the
relay, which drops them).

### The relay cannot change the game

- The players' game does not depend on the relay: the host takes nothing from it (above), never
  waits for it, never compares its hashes. A relay that lies, stalls or crashes changes nothing for
  the players.
- It never sees the game live (the delay is held by the host).
- It could show its spectators a different game than the real one (change or drop turns). Against
  that: the host's state hashes go to the relay too (`RELAY 'H'`) and every spectator compares them
  with its own, as the host compares its guests'. A broken or changed stream shows as "out of sync"
  and the spectator asks for the game again. A relay that also forges the hashes would not be
  caught by this; the option is that the host signs each hash with an Ed25519 key it makes per game
  and shows the key's fingerprint in the matchmaking listing. Proposed for later, not for the first
  version.
- Each spectator checks the start's fingerprint against its own (game set, map, Lua, settings) and
  refuses to watch with a clear line if they differ (a guest only prints them today; the host stops
  the game, which no spectator may do).

### What the relay stores

Per game: the listing, the verifier and salt, the start, the newest snapshot, the turns since then,
the map package. Nothing on disk; a game is dropped from memory 5 minutes after its host left and
its last spectator went. It logs connections (IP address, game id, accepted or refused) to its
console.

## Settings

Kept with the save game (the lobby's settings, `aiSettingsText`):

- `spectatorMode` (0 direct, 1 relay);
- `spectatorDelay` (seconds, 120);
- `maxSpectators` (as now; its range depends on the mode);
- `relaySnapshotEvery` (minutes, 5).

Not in the save game, as the lobby password is not today: the spectator password. The relay
address and key are wkbai settings (Options > Online), since they belong to the computer and the
relay, not the game. (Open question 5.)

The relay's own `relay.json`: port, key, limits, games at once, log level.

## Matchmaking

A game in relay mode lists the relay's address and the game id (`"spectate": { "relay":
"host:port", "game": "<id>" }`) beside the host's. **Watch** in the game list connects a spectator
to the relay, not to the host; the host's lobby is never asked. The spectator count comes from the
relay (`'n'`) through the host's listing. A direct guest who asks the host to watch in relay mode
gets the relay's address in the places message (`NETCLIMSG_SEATS`' `S` line), and the game
reconnects there.

## Tests (subtasks 2 and 3)

As LockstepNetTest, in processes of their own over ENet on this machine: the relay, a host with
one guest, and three spectators.

- spectators see the same hashes as the host, `delay` behind (checked with a short delay, 5 s);
- the relay never has a turn younger than the delay (its log of arrival times against the host's
  send times);
- a spectator who comes at 60 s gets the snapshot and is in step; one at 120 s after a fresh
  snapshot; with a Lua AI without saveState: the start and every turn;
- a spectator's orders reach nobody (the host's hashes unchanged, nothing from the relay in the
  host's pending messages); a relay that sends `'C'` and a bad hash changes nothing;
- wrong password, wrong relay key, the limit reached: refused with the reason;
- the relay killed and started again: the players go on unchanged, the host reconnects and the
  spectators who reconnect get the game;
- the host leaves: the spectators see the end of the queue, then "the host left".

## Open choices (to agree before building)

1. **Transport: ENet**, the same library and packet format as the game's. The relay's address must
   be reachable by UDP; matchmaking relays (Nakama, EOS) are not used for the spectator relay.
2. **Late spectators: snapshots made by the host, on the relay's request, at most one per
   `relaySnapshotEvery` minutes**, kept by the relay; the relay does not run the game.
3. **The delay: held by the host** (the relay never sees the live game), 120 s by default.
4. **Authentication: a relay key for hosts, a separate spectator password per game, both by
   challenge and response** (BLAKE2b from Monocypher), never sent in the clear; no encryption of
   the stream. Signed hashes later.
5. Where the spectator password and relay key live: the password per game in the lobby (not in the
   save game, as the players' password), the relay address and key in Options > Online.
6. One relay carries many games (by game id), rather than one relay per game.
7. Direct spectators keep no delay.
