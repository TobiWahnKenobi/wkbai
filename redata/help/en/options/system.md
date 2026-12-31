---
title: System
ids: [ui/frontend/options/system, option/renderer#renderer, option/diligentBackend#renderer, option/language#language, option/displayMode#display-mode, option/vsync#v-sync, option/fpsLimit#frame-rate-limit, option/showFps#show-fps, option/dpiAware#full-display-resolution-high-dpi, option/uiScale#interface-size, option/updateCheck#look-for-new-versions-once-a-day]
order: 50
---

# System

The language, the window, the graphics interface and the size of the interface.

![The System page](shot:options-system)

## Renderer

The graphics interface wkbai draws with: **Direct3D 12** (the default) or **Vulkan**. Both look the same; try the other if one gives trouble with your graphics driver. Takes effect after a restart.

## Language

The language of wkbai's menus, panels and messages, each written in its own name. A click takes the next one, and it shows at once. Only the languages your wkbai came with are here.

- **The original game's texts** (names, tooltips, messages) are translated too when your copy of the game is in English. The texts of a copy in another language, and those of mods, stay as they are.
- **The [timeline](../ui/hud/chronicle.md#timeline)**, its export, the announcements, the replay's event log, the AI Generals' names, and the units' [names, ages and kills](../mechanics/unit-history.md) follow the language too.
- **"Not complete: parts are in English":** some texts have no translation yet and show in English.
- **"Translated by a machine":** nobody has checked some of the translations yet. The file `redata\lang\TRANSLATING.md` in wkbai's folder explains how to help.
- **In multiplayer** every player has their own language. What players type in the chat stays as they wrote it.

On a new installation wkbai [picks the language or asks](../install.md#the-language). After that it only changes when you change it, not with an update. Settings from an earlier wkbai, from before it had languages, stay in English until you choose another one.

This help has its own choice, [Help language](../using-help.md#the-help-window).

## Display mode

- **Windowed** (the default): a window you can move and resize.
- **Borderless fullscreen:** a window without a frame the size of the desktop; switching to other programs is quick.
- **Fullscreen:** the display switched to the game, at the desktop's resolution.

Takes effect at once.

## V-sync

On (the default): each frame waits for the display, so the picture never tears and the game runs at most at the display's refresh rate. Off: frames go out as fast as they are made; useful to measure speed, but the picture may tear.

## Frame rate limit

**Off** (the default): the game draws as many frames per second as V-sync and your computer allow. **30** to **240**: at most that many. A lower limit keeps the graphics card cooler and quieter and saves power, for example on a laptop. With V-sync on as well, the lower of the two counts. Takes effect at once.

`"fpsLimit"` in wkconfig.json takes any value from 10 to 1000, and 0 for off. The benchmark in the options runs without the limit.

## Show FPS

Off by default. On: the frames per second and the frame times show in the top left corner.

## Full display resolution (high DPI)

Off by default. On a display that Windows scales up (125 %, 150 % and so on):

- **Off:** Windows stretches wkbai's window, so the game draws at the lower resolution and looks softer.
- **On:** the game draws at the display's real resolution, and the interface is scaled up instead (see Interface size).

Takes effect after a restart.

## Interface size

How large the in-game interface (panels, buttons, text) is drawn: **Automatic** (the default), or **100 %** to **200 %**. Automatic is the display's own scale with Full display resolution on, else 100 %. The menus always scale with the window's height. Takes effect after a restart.

## Look for new versions once a day

Off until you say yes: wkbai asks once, before the main menu. On: once a day, when the main menu shows, wkbai reads one small file from GitHub that names the newest version. If yours is older, the main menu [tells you](../ui/frontend/main.md#new-versions).

- **Nothing is downloaded or installed.** You get the new version yourself, from its page.
- **What GitHub sees:** your computer's IP address and the name "wkbai", nothing else about you.
- **Without a connection** nothing happens, and wkbai tries again at the next start.
- **Grey:** your wkbai came without this, for example from Nexus Mods, whose rules don't allow it unasked. It then never asks and never looks.

> wkbai: all of these are wkbai's own.
