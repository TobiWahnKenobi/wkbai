---
title: Developer and cheat tools
ids: [controls/developer-tools, key/serverWindow#server-window-ctrlf1, key/debugger#debugger-f2, key/environmentPanel#environment-panel-f9, ui/hud/debug/server#server-window-ctrlf1, ui/hud/debug/client#debugger-f2, ui/hud/debug/environment#environment-panel-f9, ui/hud/debug/frame-timings#frame-timings, ui/hud/agent#agent-control]
order: 90
---

# Developer and cheat tools

These windows are for mod makers, testers and the curious. They show, and can change, the whole game's state, so they are **cheat keys**: they work only

- in **single player**,
- not in a replay,
- with **cheat mode** on in the skirmish settings, or on a level opened for editing.

Elsewhere the keys do nothing. The windows are plain tool windows: you can move them and change their size. Like the [map editor](#map-editor), they are in the [language](help:option/language) you chose, where that language has their texts. The names from the game's own files (objects, items, orders) stay as the files have them.

## Server window (Ctrl+F1)

Key action [Server window](keys.md#cheat-keys-cheat-mode-only). The game as the server holds it, which is the truth, fog of war or not:

- **Server messages:** what the server has said.
- **Server Object Tree:** every object of the game, player by player.
- **Server Object Properties:** the object picked in the tree: its items (values), associates, orders and tasks.
- **Additional windows**, such as the map's tiles.

While it is open the server window takes the screen in place of the game. **Ctrl+F1** closes it again, always. (F1 itself opens the help.)

## Debugger (F2)

Key action [Debugger](keys.md#cheat-keys-cheat-mode-only). The game as your screen sees it:

- **Client messages**, **Client Object Tree** and **Client Object Properties**, as above, for what your client knows. A left-click on the battlefield picks the object under the mouse.
- **Camera:** where it is and where it looks.
- **Stampdown:** pick any object of the game set and place it for any player.
- **Diagnostics**, and **Commands:** its tabs give orders, spawn units and put up buildings.
- **Client Interface Debug:** objects drawn, the frame rate and frame times, **Dev mode** (select anything, show editor stand-ins), the terrain on or off, the sun's direction and bump mapping.
- **Ambience tests** (in Client Interface Debug): pick **Small wildfire**, **Big wildfire (roars)** or **Lightning strike**, then click the map to start one there (a right-click or Esc stops the tool; the host only, with cheats on); thunder ahead of the camera at 0.3, 1, 2.5 or 6 km, without a strike; the animal and village calls on demand (gull, owl, wolf, woodpecker, duck, sheep, a wave crash, a fire's crackle, chopping, a church bell); and **Playing now**, what the [ambience](../options/ambience.md) plays at the moment.

## Environment panel (F9)

Key action [Environment panel](keys.md#cheat-keys-cheat-mode-only). wkbai's day and night, seasons and weather, as they are now (time, season, weather, temperature, clouds, rain, snow, wetness, ice, water level, the moon) with controls to change them on the spot. A season's severity set here (for example a harsh winter) applies to the current year at once, not only from the next. **Kinds of fog** switches the [kinds of fog](../mechanics/seasons-weather.md#the-kinds-of-fog) on or off (with the seasons on), and four sliders under it hold the fog weather's strength, the morning fog, the sea fog and the cloud on the hills at a strength; all the way to the left the weather decides again. With the seasons on, **Cloud cover** holds how much cloud there is, and **Cloud banks** how unevenly it is spread ([banks and gaps](../options/graphics/sky-weather.md#clouds)): 0% an even sky, 100% the usual strength, 200% the strongest. **Cloud base** holds how high the low clouds hang (100 to 400 m), and **Cloud growth** how tall they grow (25% to 200% of what is usual for their weather; a thunderstorm's cloud keeps its own height). **Next weather** shows the weather that follows this one (**Not drawn yet** while it is open) and lets you pick it, in a game with a [climate](../mechanics/climate.md); **Veils ahead** holds how much of the high cloud that comes [ahead of rain](../options/graphics/sky-weather.md#clouds) is in the sky. Moving a slider holds its value for everyone in the game, and it is saved with the game; the button beside it (**Random**, **By the air**, **By the hour** or **By the weather**) gives it back to the weather. The wind can come from any of the 16 compass points. At the bottom, the [tide](../mechanics/tides.md): its level now, whether it rises or falls, how near springs it is and the hours to the next high and low water; **Tides** switches it on or off, and **Open coast's range** sets an open coast's spring range for the game.

## Frame timings

**Ctrl+F12** (key action [Frame timings](keys.md#windows-and-tools), no cheat needed): how long each frame takes on the processor and the graphics card over the last seconds, and each part of the frame's share. For finding what slows a big map down.

The line under the graphs says how the graphics card's times come in:

- **"GPU times 2 frames behind"**: how much later than the picture they arrive; a few frames are normal. When none came for more than 60 frames, the line turns orange: **"No new GPU times for ... frames"**.
- **"... of ... frames timed"**: how many frames have the card's times.
- **"skipped, the GPU too far behind"**: frames without times, because the card still had too many earlier frames to finish.
- **"unreadable"**: frames whose times the card didn't give back.
- **"passes over the limit"**: parts of a frame left without a card time because the frame has too many of them, or draws that part very often. A part that never got one shows "-" in the table.

The last three appear only when there are any.

## Map editor

**F8** (key action [Map editor](keys.md#windows-and-tools)) opens the map editor over the running level, in single player, on a level opened for editing (main menu, Editors, Map Editor). See [the map editor](help:ui/editor).

## Agent control

wkbai can let a program (an "agent", such as an AI assistant) play through the screen, when switched on in **Options > Agent control**. While it is on:

- the agent's own screen has a banner and a frame, and every player sees "[AGENT] Agent control on for:" with the names at the top of the screen;
- **Ctrl+Alt+F12** (key action [Agent control: take over](keys.md#game)) takes the mouse and keyboard back from the agent; press it again to hand them back.

See [Agent control](help:option/agentControl).

