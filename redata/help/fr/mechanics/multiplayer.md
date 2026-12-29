---
title: Multiplayer
order: 210
translation-of: cc8760a46149
---

# Multiplayer <!-- #multiplayer -->

The rules of a multiplayer game are those of a skirmish. This page covers what is different with other people. How to host and join is in [the multiplayer screens](help:ui/frontend/multiplayer).

## The host <!-- #the-host -->

- **Every computer runs the game** (lockstep, on by default: [Host games in lockstep](../options/online.md#host-games-in-lockstep)). Everyone's orders go to the host, which passes them on to every computer in turns, a fraction of a second ahead, so every computer plays them at the same moment and gets the same game. This takes little traffic: about 1 kB a second in a game of six with AI Generals.
- **The check:** every few steps the host compares its game with each guest's. A guest whose game differs leaves it (an AI General plays its side) and can [join again](#during-the-game) at once; the others play on.
- **With the option off,** the game runs on the host's computer only, and the others send their orders there and are sent what happens (7 to 9 kB a second in the same game).
- **When the host leaves** a game in progress, the game ends, and each guest saves it (`saved\Save_Games\Host left <date time>.sav`). One of them can host that save from the Multiplayer menu and the others join again. When the host leaves a game that is over, it just ends.
- **Up to 8 players**, humans and AI Generals together.
- **Each player commands only their own side:** a guest can't order, delete or build with another player's units and buildings.
- **The host saves** (and the guests when the host leaves). Loading a saved multiplayer game opens its lobby: each saved player is taken by the guest of the same name, or given out by the host; players nobody takes are played by AI Generals.
- **The host's AI Generals:** the Generals the host made in the [AI General Editor](help:ui/frontend/generaleditor) are sent to every guest for the game (the guest's own files stay as they are). A saved game keeps them, so a loaded game plays with the Generals it started with, even on a computer that doesn't have them. A General's file over 4 MB (an edited one is a few kB) isn't sent; the host's log names it, and the guests play their own.
- **Cheat mode** is never available with guests.

## Before the start <!-- #before-the-start -->

- Every human must pick a unique colour and press Ready.
- Teams, Allow Diplomacy and Team Reconnaissance decide the relations ([diplomacy](diplomacy.md)).
- **Docks** appear only when no AI General plays ([ships](naval.md)).
- **Password** and **Lock Server** keep strangers out: a locked server refuses new guests; those already in stay.

## During the game <!-- #during-the-game -->

- **Chat:** Enter (or Tab) opens a line for everyone; Tab in the line switches it to your allies only ([Chat](../ui/hud/chat.md#typing-a-message)).
- **A player who leaves:** with *AI takes over players who leave* (on by default), a random AI General takes over that player's town and army, and everyone is told. Otherwise the player's side stands idle.
- **Joining a game in progress:** a guest who connects later may take over a player an AI plays (or one whose human left), or watch. The guest is sent the game as it stands and catches up in a few seconds.
- **Starting together:** the clock stands until the host and every playing guest have loaded the map, so the game begins at its start hour for everyone. The host waits for its own screen however long it takes, and for a guest up to 3 minutes after that.
- **Waiting:** when a guest's computer or connection holds the game back for more than a second, everyone sees "Waiting for <name>..." with the seconds. After a minute that guest leaves the game, as one whose game differs does. A guest who hears nothing from the host sees "Waiting for the host...". A guest whose computer sends nothing at all for 15 seconds during the game is let go by the host.
- **Dropped or cut off:** a guest who has been taken out of the game, or whose connection is lost, gets a window saying why, with **Join again** (the same game) and **Main menu**. A game stopped for everyone offers **Main menu** only.
- **Spectators** (if the host allows them, up to a set number) see the whole map and every player's statistics, but can't act. The host may send them to a [spectator relay](../multiplayer/spectator-relay.md), which shows them the game some minutes late, so that what they see can't help a player. They read the chat to every player (not to allies); their own goes to the other spectators only ([Spectators' chat](../ui/hud/chat.md#spectators-chat)).
- **The host checks the guests' orders:** an order to a place that can't be on the map (a move, a building, a patrol, a rally point) is refused, as is a rally point aimed at a unit or building that isn't there, and a guest who sends far more messages than a player can has the excess dropped; short bursts, such as ordering a large selection at once, are fine. A guest can only answer the game's text windows that were shown to it, and end only the camera paths it was shown. Every computer plays the same either way.
- **The host's options count:** an option that changes how the game plays, such as [Improved mixed formations](../options/controls/mouse.md#improved-mixed-formations), is the host's for every guest. A guest's own setting isn't changed; it counts again in that player's own games.
- **Beaten players** may stay and watch; they then see everything, and their chat reaches only other watchers, so they can't tell the players what they see.

## Mods and versions <!-- #mods-and-versions -->

- Everyone must run a compatible wkbai. The host chooses how strict: the same network version, the same build (default), or an identical copy. The network version must be the same in every case, and it changes when games of the old and the new wkbai would no longer run alike; a guest with another one is turned away and told both versions. It has changed since 0.9.2, so this wkbai can't play online with 0.9.2 or earlier. The simplest rule: everyone installs the same release.
- **The map**: a guest who lacks the host's map (one of wkbai's own map folders), or has a different one of that name, downloads the host's copy in the lobby; every computer then plays the same map. See [joining a game](../ui/frontend/multiplayer/guest.md#the-hosts-map). The first time a computer loads a game, it makes the [ground transitions](../ui/editor/map-format.md#generated-transitions), which can take a while, with a count on the loading screen; the guests stay connected to the host meanwhile.
- **Mods that change the rules** (the game set, maps, levels) must match the host's, unless the host sends its own to guests for the game. Mods that only change looks or sounds are free. The host can also allow no mods, or only its own. See [mods](mods.md#mods-in-multiplayer). A sent mod file, AI or map named as Windows names a device (`CON`, `NUL`, `COM1.lua` and the like) is left out, and a host's mods are 100000 files at most.

> **wkbai.** The original's GameSpy service is long gone; wkbai has its own matchmaking and its own network protocol, so it can't play against the original game. Lockstep, joining running games, spectators, AI takeover and the build check are wkbai's own.

![A multiplayer lobby with two humans and an AI General](shot:mech-multiplayer-lobby)
