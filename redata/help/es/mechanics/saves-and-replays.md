---
title: Saves and replays
order: 220
translation-of: 5dcc459c965d
---

# Saves and replays <!-- #saves-and-replays -->

## Saving <!-- #saving -->

- **Save Game** and **Save Game As** are in the in-game menu (Esc). Saves go to your own folder (`saved\Save_Games` under `%APPDATA%\wkbai`), never into the game's folder.
- A save holds the whole game: every unit and building with its orders (patrols with their points and the next one, a building's rally target with the place it was last seen), the players' stocks and research, relations, offers and the AI's state. It also keeps the objective markers on the minimap, and for a player an AI General took over, the kind of player it was before, so a human who takes the place back plays it as before. A loaded game goes on as it stood: a formation forming up or marching carries on with every member in its place and at its pace; a unit waiting for an action that can't be cut short (a Rocket Launcher limbering, a Siege Tower climb, an explosive cart's fuse) still gets its next order; an attack on an enemy that can't be reached still gives up; idle units still trigger the scripts that wait for them, a trainee still steps off its dummy, a worker at its tree or field goes on just as it would have, a unit keeps its size (and its arrows leave from the same height), an arrow or shot in flight flies on, and an AI army that gave up chasing a fleeing enemy still leaves it alone for the rest of its 30 seconds; the values the game's scripts keep for each player about another are kept as well. [Night sight](day-night.md#night-sight) stays as short as it was, and a [brief reveal](fog-of-war.md#brief-reveals) runs out when it would have; an AI General keeps its character and settings. Saving a loaded game again writes the same file. wkbai keeps its own extras beside the save file: the AI settings, the weather and season, disguises, the unit history and the timeline. With ice, tides or river currents on, a loaded game has them from its first moment, as does a guest who joins or rejoins a running game.
- **Loading** (main menu or in-game menu) puts every human's camera back at their start position.
- **Deleting:** the Load Game screen can delete your own saves; the game's own can't be deleted.
- **Multiplayer:** only the host saves, and each guest when the host leaves a game in progress ([multiplayer](multiplayer.md#the-host)). A saved game keeps the AI Generals it was played with.

wkbai writes saves in the original's text format, and reads the original's saves.

## Not kept by a save <!-- #not-kept-by-a-save -->

- The AI's plan in progress restarts after loading (its towns, armies and orders stay).
- Game text windows open at the moment of saving don't come back.
- Units and buildings the game set doesn't have (a save from a map or mod made for another one) are left out, with everything inside them; the rest of the game loads.
- A damaged save (a line missing, a number out of range) still loads, without what can't be read. One cut short so far that its game set or level is lost can't be played: wkbai says "The save game ... is damaged or not a save game" and closes.

## Recordings <!-- #recordings -->

> **wkbai.** Recordings and replays are wkbai's own.

- Turn on **Record game** in the lobby's settings. The multiplayer host records too, and in a lockstep game so does every guest. A guest can also record the games it joins on its own ([the option](../options/online.md#record-the-multiplayer-games-i-join-lockstep)).
- A recording isn't a film: it keeps the start and every order given, so the game can be played again exactly as it went. A 25-minute game without human orders takes a few bytes; one with yours a little more.
- Because the game is played again, a recording from another version of wkbai may go differently from the game it recorded. That holds for recordings from 0.9.2 or earlier with AI players or shooting: the AI plays differently now, and missiles hit units far more often.
- Recordings are kept in `saved\Recordings`, one folder per game.
- If a recording can't be written on (a full disk, say), it ends at the last part that was written whole, and the game goes on; the [log](../troubleshooting.md#the-log) says so. The replay then plays up to that point. A recording that can't even start leaves nothing in the list.

## Watching a replay <!-- #watching-a-replay -->

Open **Load Game → Replays** ([replay controls](../ui/hud/replay-controls.md)). The list shows each recording's name, map, date and length; *Rename* gives it a name of your own.

- You watch as the recorded player, **without fog of war**, and can't give orders.
- **Controls:** pause and play (P), speeds from 0.5× to 16× (keypad + and −), and a jump forward. A replay can't go back.
- **The progress bar** marks the game's battles (red) and new settlements (white); click one to jump there.
- **Announcements** at the top: battles and sieges, buildings finished, destroyed or captured, players defeated and units trained, with markers on the minimap. **L** opens the log of them all; click an entry to move the camera.
- A damaged recording plays without what can't be read (an order for a unit that isn't there is left out). One that can't be read at all is refused with an "Error:" message, and wkbai closes.

![A replay with its controls, the progress bar and a battle announced](shot:mech-replay-viewer)
