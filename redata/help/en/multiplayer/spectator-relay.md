---
title: The spectator relay
ids: [multiplayer/spectator-relay, mechanic/spectator-relay, ui/frontend/mphost/settings/spectatorMode#watching-through-a-relay, ui/frontend/mphost/settings/spectatorDelay#the-delay, ui/frontend/mpguest/watch-relay#watching, ui/frontend/multiplayer/watch-relay#watching]
parent: options
order: 62
---

# The spectator relay

A spectator relay is a small program, `wkbai-relay`, that passes a game on to its spectators. The host sends the game to the relay once; the relay sends it to every spectator, up to 200. The host's connection and computer carry no more for 200 spectators than for one.

The relay shows the game **late**: by two minutes at first. So a player can't open a second copy of wkbai as a spectator, or ask a friend who watches, to see where the enemy is now.

## Watching through a relay

In the host's lobby, with **Allow spectators** on, the button beside **at most** chooses where spectators watch:

- **Spectators: as guests** (at first): they join the host as guests do, up to 12. They see the game live.
- **Spectators: through the relay**: they watch on the relay set in the host's [Options > Online](../options/online.md#spectator-relay), up to 200, and late by **the delay**. Guests of the host can't watch then; the host's places screen sends them to the relay instead.

When the game starts, the host's computer connects to the relay and puts the game on it. If the relay can't be reached, the game goes on without it, and the host tries again every 10 seconds. If the relay is full, the host tries again a minute later; if the game id it asks for is still in use there (a rematch under the same id while the last game still plays out its delay), the host tries again once that game is over; if it refuses the game for good (a wrong relay key), the host's chat says why and the game goes on without spectators. A relay that stays away or refuses is said once in the host's chat, not again at every try (the log has every try). The players' game never waits for the relay: not to find it, not to say goodbye; at the game's end the host waits at most 4 seconds for a relay that doesn't answer.

## The delay

**Delay: 120 s** (at first): how far behind the players the spectators see the game. Click it to step through 0, 30, 60, 120, 180, 300 and 600 seconds. With 0 a spectator sees the game live, which the lobby warns about.

The host's computer keeps the game back for that long before it sends anything to the relay. So even whoever runs the relay never sees the game live. When the game ends, or the host leaves it for the menu, the host sends the last minutes at once, and the relay holds them back for the rest of the delay: the spectators see the end too.

## Watching

A spectator can watch a game on a relay in three ways:

- In **Multiplayer > Find Games**, select a running game that says "(relay)" in its players column, and click **Watch game**.
- Join the host: the places screen shows **Watch through the relay** instead of **Watch the game**.
- Type `relay address/game id/host key` into **Host address** (for example `relay.example.org/k7mq2xpa/3f9c0a5e71b2d4c86e10`) and click **Watch (relay)**, or press Enter. The host's chat shows the whole line once the game is on the relay ("watch it as ..."): pass it on as it is.

If the game has a spectator password, type it into **Password** first. If the host sends its mods to its guests (**Mods: the host sends its own**), the relay sends them to spectators too, for that game only, as the host does for a guest. A file among them named as Windows names a device (`CON`, `NUL`, `COM1.lua` and the like), or as Windows can't make, is left out, and no more than 100000 files are taken from one game. Your computer loads the game as it was some minutes ago and catches up. Then it plays on at the game's pace, always the delay behind. Spectators see the whole map and every player's statistics, as other spectators do. They write to the other spectators of the relay only. They can't give orders: the relay passes nothing from a spectator to the host.

If the relay turns a spectator away, the spectator's computer always says why before it stops: a wrong password, no such game on the relay (it may not have started yet), the host away for a moment, another game version, no spectator place left, too many tries or connections from one address, or the host's own map larger than the relay keeps (install the map, then watch again).

A spectator's game is checked against the host's as it goes. If it ever differs ("out of sync with the host"), click **Join again**.

If the host's connection to the relay drops, the relay keeps the game for a minute and the host's game puts it back by itself. The spectators are then told to join again ("the spectator relay lost the host for a moment"): watch it again the same way.

A spectator whose connection is too slow to keep up with the game is dropped, and told so ("your connection to the spectator relay was too slow for this game").

What a relay sends has limits, so that a broken or hostile relay can't flood a host or a spectator: its welcome, the game's name, host and map and the players' names are cut to 100 characters (a mod's name to 200), no more than 1000 mods are taken, and its lines are shown 300 at once, then 100 a second at most. A map offered with an absurdly long path is left out.

## The host's key

The host's computer makes a key of its own for each game and signs its checks of the game with it. Only the host has that key, so a relay can't show its spectators another game, or change this one, without their computers noticing. The relay never decides which key is the host's: a spectator's computer is told outside the relay, by Find Games, by the host's places screen, or by the last part of the typed address (`/host key`).

If a spectator's computer finds the game isn't the host's, it stops watching and says so ("not the host's game"). If the relay stops passing the host's signed checks on, it stops too, after about 20 seconds. Typed without the `/host key` part, the address still works, but the game is then only as trustworthy as the relay: the chat says so.

## Passwords

The host has two passwords on the Multiplayer screen:

- **Password**: what players must give. Empty: anyone may play.
- **Spectators**: what spectators must give (empty: the same as Password). A guest who gives it, and not the players' password, may only watch: they get no position in the lobby and no place in a running game. This works in both modes.

The relay never gets the password, only a check value made from it, and a spectator's computer proves it knows the password without sending it.

## The host's settings

In [Options > Online](../options/online.md#spectator-relay):

- **Spectator relay**: the relay's address, with `:port` if it isn't 1235. Spectators get it as you write it: with `localhost` or an address in your own network (as `192.168.1.5`), only computers there can watch, and your chat says so.
- **Spectator relay key**: the key its operator gives you. A relay with no key takes any host.

## Running a relay

`wkbai-relay` runs on Windows, Linux and macOS and needs none of the game's files. It comes with wkbai on Windows; for Windows (x64, ARM), Linux (x86_64, arm64; Ubuntu 22.04, Debian 12 or newer) and macOS (one program for Apple silicon and Intel, macOS 11 or later), wkbai's GitHub builds it on its own as a download that needs nothing else installed (a .zip for Windows, a .tar.gz for Linux and macOS, each with the relay and its licences). Start it with:

```
wkbai-relay --port 1235 --key <a long random text>
```

or put the settings into `relay.json`, in the folder you start it from or beside the relay itself (so it finds them as a service, too):

```
{ "port": 1235, "key": "<a long random text>", "maxGames": 50,
  "maxSpectators": 1000, "maxSpectatorsPerGame": 200, "connectionsPerAddress": 4,
  "maxMapMB": 256, "maxModMB": 256, "maxGameMB": 256, "maxTotalMB": 4096,
  "snapshotAgeSeconds": 300, "hostReturnSeconds": 60, "logLinesPerMinute": 30 }
```

`maxMapMB`: the largest map of the host's own the relay keeps for spectators who don't have it; a spectator who lacks a larger one is told to install it. `maxModMB`: the same for the host's mods. `maxGameMB`: the most the relay keeps of one game's play (a real game needs a few MB an hour); a game that sends more ends on the relay, and its spectators are told why. `maxTotalMB`: the most the relay keeps of all its games together, so that it fits the computer's memory: when 7/8 of it is used, new games are turned away ("The relay is full") until some end; past it a new map or mods are not kept (their spectators are told to install them), and the game that keeps the most of its play ends.

`snapshotAgeSeconds` (`--snapshot-age`): a spectator who comes when the game the relay keeps is older than this asks the host for a fresh copy, so that they catch up sooner. `hostReturnSeconds` (`--host-return`): how long the relay keeps a game whose host's connection dropped, waiting for the host to come back; then the game ends.

`wkbai-relay --help` lists its options and every `relay.json` setting with its range and default; it refuses an option it doesn't know, a setting of the wrong kind or out of range (the limits at most 4095, the seconds at most 86400), and a `--config` file, or a `relay.json` beside it, that it can't read, and says why. Its first lines show which relay it is (the commit it was built from) and every setting it runs with, so you can see that `relay.json` was read; `wkbai-relay --version` shows the first alone. A name in `relay.json` it doesn't know is reported and left out. On macOS, a relay downloaded with a browser may be stopped as from an unidentified developer: `xattr -d com.apple.quarantine wkbai-relay` lets it run.

It needs UDP port 1235 (or yours) open. Give the key only to the hosts who may use your relay; without a key, anyone can put games on it. It writes what happens to its console: games registered and ended, spectators who come and go, refusals, spectators whose connection is too slow for the game (they are told so), and once a minute each game with how much of the relay's memory it takes (beside `maxGameMB`). What one IP address's connections do (refused, watching, leaving) is written `logLinesPerMinute` lines a minute at most, and what the games it hosts for that address do as many again, so that no one can fill your disk by connecting again and again; the rest is counted in one line a minute. Ctrl+C or Ctrl+Break stops it, and on Windows so does closing its window: it first tells the spectators the relay is shutting down.

`wkbai-relay --new-key` prints a good key (32 random letters and digits) to copy into `relay.json`; a key shorter than 16 characters works, but the relay warns that it can be guessed. Put the key into `relay.json` rather than on the command line: other users of the machine can see a program's command line, but not a file only you may read.

### As a service on Linux

To have it start with the server and come back if it stops, give it a user of its own and a systemd unit, `/etc/systemd/system/wkbai-relay.service` (here the relay and its `relay.json` are in `/opt/wkbai-relay`):

```
[Unit]
Description=wkbai spectator relay
After=network-online.target
Wants=network-online.target

[Service]
ExecStart=/opt/wkbai-relay/wkbai-relay
User=wkbai-relay
Restart=on-failure

[Install]
WantedBy=multi-user.target
```

```
sudo useradd --system --no-create-home wkbai-relay
sudo chown wkbai-relay /opt/wkbai-relay/relay.json
sudo chmod 600 /opt/wkbai-relay/relay.json
sudo systemctl enable --now wkbai-relay
journalctl -u wkbai-relay -f
```

It finds `relay.json` beside itself. `systemctl stop` tells the spectators the relay is shutting down and stops it within a few seconds; `journalctl -u wkbai-relay -f` follows what it writes. As its own user it can't open a port below 1024; for one, add `AmbientCapabilities=CAP_NET_BIND_SERVICE` under `[Service]`.

The relay asks for 4 MB socket buffers, so that bursts to many spectators aren't lost; Linux gives at most `net.core.rmem_max` and `net.core.wmem_max` (often 208 kB), and the relay says so when it starts. To allow it, put `net.core.rmem_max = 4194304` and `net.core.wmem_max = 4194304` in `/etc/sysctl.d/90-wkbai-relay.conf` and run `sudo sysctl --system`.

> wkbai: the spectator relay is wkbai's own.
