---
title: Joining a game
ids: [ui/frontend/mpguest, ui/frontend/mpguest/status#connection, ui/frontend/mpguest/positions#the-hosts-lobby, ui/frontend/mpguest/colour#your-colour-and-team, ui/frontend/mpguest/team#your-colour-and-team, ui/frontend/mpguest/seats#joining-a-running-game, ui/frontend/mpguest/watch#joining-a-running-game, ui/frontend/mpguest/chat#chat, ui/frontend/mpguest/armies#army-enlistment, ui/frontend/mpguest/ready#ready, ui/frontend/mpguest/back#back]
order: 20
---

# Joining a game

The guest's lobby: what the host has set up, the chat, and your place in it. The host sets the map and the rules; you choose a position, your colour and your team, and say when you are ready.

![The guest's lobby](shot:frontend-mpguest)

## Connection

The line at the top: "Connecting to ..." while it connects, "Connected as" your name once in, or in red that there is no connection, or that the host turned you away and why (a wrong password, no free place, mods or version that don't fit, a locked game).

## The host's lobby

The map's name, then one row per start position: its number, player, colour, team, and "ready" for each guest who is. Your own row is in orange, the host and other guests in green, AI Generals in yellow, empty positions in grey.

A click on a free position (an AI General's or an empty one) asks the host for it. Taking another position makes you not ready again.

Under the list: how long each player may pause in the host's game ("Each player may pause 5 min in every 30 min of game time", or "Pausing is off in this game"). The speed of a multiplayer game is fixed. See [Pause time](host.md#pause-time).

## The host's map

When the host plays a map you don't have, or a map of the same name that differs from the host's, a question comes up: "To play on this host you need to download the map ...", with its size. **Download** fetches the host's copy; the line at the top right shows how far it has come. **Cancel** leaves the lobby.

The downloaded copy is kept apart from your own maps (in your user folder's `netmaps` folder) and is used only for games on that host's map: your own map of that name stays as it is. It is kept for later games and for replays of them (the last 16 maps). Its list is written whole, so a crash or a power cut while it is written keeps the list as it was. Until you have the host's map you can't say you are ready or take a place in a running game, and the host can't start. When you join a game already running, the download comes first and the game as it stands only then.

If the host's map turns out damaged when the game loads, your computer refuses it with an "Error:" message and wkbai closes; it never plays a broken map.

## Your colour and team

In your own row, a click on the colour takes the next colour, a click on the team the next team (1 to 4, or none). They are requests: the host's lobby applies them, and you see them a moment later.

## Joining a running game

When the game has already started, the list shows the places you can take instead: sides an AI General plays, and sides whose player has left. Click one to play it. **Watch the game** (when the host allows spectators) joins as a spectator; the number of free spectator places is shown beside it. When the host's spectators watch through a [spectator relay](../../../multiplayer/spectator-relay.md), **Watch through the relay** takes you there instead: the game is shown some minutes late. If you gave the spectators' password, not the players', you can only watch. "No place is free." means you can only watch, or not join at all. Your computer is sent the game as it stands and catches up in a few seconds.

## Chat

The right half of the screen: the lobby's messages. Type in the line at the bottom and press Enter to send.

## Army Enlistment

In a Valhalla game: opens your [Army Enlistment](../skirmish/army.md) panel in place of the chat; press it again to go back to the chat. Your army is sent to the host as you change it.

## Ready

Tells the host you are ready; it then reads **Not ready**, to take it back. The host can start only when every guest is ready.

## Back

Leaves the game's lobby. Esc does the same.

> wkbai: the guest's lobby is wkbai's own; the original's ran through GameSpy.
