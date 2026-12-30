---
title: Settings without a menu
order: 90
translation-of: 479fcce2e1a5
---

# Settings without a menu <!-- #settings-without-a-menu -->

All settings are kept in one file, `wkconfig.json` in wkbai's folder ([files and folders](../files.md#wkbais-folder)), which wkbai reads at start and writes when you press OK in the Options. It is written whole or not at all, so a crash or a power cut while it is written keeps the settings as they were. A few settings have no place in the menus: they are for unusual setups, or are kept by the menus themselves. You can change them in the file with a text editor while wkbai is closed. A setting left out of the file has its default.

The file is JSON: names in quotes, then a colon and the value, separated by commas, for example `"introVideo": false,`.

## gamePath <!-- #gamepath -->

The folder of your *Warrior Kings: Battles* installation, which wkbai reads the game's files from. Default `"."`, the folder wkbai runs in. When that folder has no `data.bcp`, wkbai looks for a Steam installation of the game and sets `gamePath` to it ([installing wkbai](../install.md#the-first-start)). Write each backslash twice: `"D:\\Games\\Warrior Kings Battles"`.

## gameVersion <!-- #gameversion -->

Which game the files are from: `2` for *Warrior Kings: Battles*, `0` for the original *Warrior Kings*. wkbai sets it on the first start: a game folder with the *Battles* program or its `WKB_Plus.bcp` is *Battles*. If the ground is drawn with black or wrong textures, check that it is `2`.

## userPath <!-- #userpath -->

Your own folder, where saves, replays, campaigns and crash reports go. Left out (the default), it is `%APPDATA%\wkbai`. See [files and folders](../files.md#your-own-folder).

## enhancedGraphics <!-- #enhancedgraphics -->

`true` (the default): wkbai's enhanced renderer, which every graphics option beyond the original's needs. `false`: the game drawn as the original draws it. Takes effect after a restart.

## adapterIndex <!-- #adapterindex -->

Which graphics card to use when the computer has more than one, by its number (0, 1, ...). Default `-1`: the system's choice.

## windowWidth and windowHeight <!-- #windowwidth-and-windowheight -->

The window's size in Windowed [display mode](system.md#display-mode), in pixels. Default 1280 x 720.

## ssaoRadius <!-- #ssaoradius -->

How far the [ambient occlusion](graphics/shadows-light.md#ambient-occlusion) reaches, in units: default 2.5. Its strength is in the Options ([Ambient occlusion strength](graphics/shadows-light.md#ambient-occlusion-strength)).

## fogOfWarBrightness <!-- #fogofwarbrightness -->

How bright the explored land that none of your units sees right now is drawn under the [fog of war](help:mechanic/fog-of-war): 0 (black) to 1 (as bright as seen land). Default 0.55.

## stainedGlass <!-- #stainedglass -->

`true` (the default): the stained-glass window of the lower left panel is drawn as real glass that bends the light. `false`: as the original's flat picture.

## skyLight <!-- #skylight -->

`true` (the default): with [Model highlights](graphics/models.md#model-highlights), the light around models and their reflections take the sky's colours.

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true` (the default): with the [Physical sky model](graphics/sky-weather.md#sky-model), the sky is a light blue at noon and bluer at dawn and dusk. `false`: the sky of earlier versions, a deep navy at noon. The haze, the reflections and the light from the sky are the same either way.

## modelSpecular <!-- #modelspecular -->

With Model highlights: how strong the highlights on models are. Default 1.

## terrainOriginalLight <!-- #terrainoriginallight -->

`true` (the default): slopes facing away from the sun stay at least a little lit, as in the original. Used without [Light from the sky](graphics/shadows-light.md#light-from-the-sky).

## chimneySmoke <!-- #chimneysmoke -->

`true` (the default): smoke rises from the chimneys of HD models that have them.

## drips <!-- #drips -->

`true` (the default): drips falling from HD models that have them.

## forest <!-- #forest -->

`true` (the default): trees that stand still are kept and drawn by the graphics card, much faster on maps with large forests ([trees in the wind](graphics/terrain-grass.md#trees-in-the-wind)). `false`: every tree is drawn the old way, one by one.

## introVideo <!-- #introvideo -->

`true` (the default): the original's intro video plays before the main menu, if it is in the game folder. `false`: straight to the menu.

## playerName <!-- #playername -->

Your name in multiplayer; the [Multiplayer screen](../ui/frontend/multiplayer/index.md#name) sets it.

## joinAddress <!-- #joinaddress -->

The last address you joined; the Multiplayer screen's [Host address](../ui/frontend/multiplayer/index.md#host-address) sets it. Default `localhost`.

## hostPort <!-- #hostport -->

The network port a hosted game uses, and the one the local game list asks: default 1234. Guests then join with `address:port`.

## hostBind <!-- #hostbind -->

Hosting: the network address to accept guests on, when the computer has several. Default: all of them.

## modsPath <!-- #modspath -->

The folder the [mod manager](../ui/frontend/mods.md) looks for mod folders in. Default `mods`.

## modAllowList <!-- #modallowlist -->

For a host with **Mods: only the host's**: the mods guests may have besides the host's own, as a list of their folder names or ids, for example `["BetterTrees", "hd-music"]`.

## gfxValidation <!-- #gfxvalidation -->

`true`: the graphics interface checks every call and reports mistakes, much slower. For finding graphics bugs only. Default `false`.

## madeSwimAnimations <!-- #madeswimanimations -->

`true` (the default): units that have no swimming animation of their own get one that wkbai makes from their walk, and are drawn at the water's surface while they swim ([swimming](../mechanics/water-and-currents.md#swimming)). `false`: none is made; a swimmer plays its walk, slowed down.

## editorSaveFormat <!-- #editorsaveformat -->

The format the [map editor](../ui/editor/saving.md#save-map) saves in. Left out (the default): wkbai's own map folder, `saved\Maps\<name>.wkbai`. `"original"`: the original game's files instead, a `.lvl` level and a `.bcm` map, as earlier versions of wkbai saved ([the original format](../ui/editor/saving.md#saving-in-the-original-format)).

## hiddenWindow <!-- #hiddenwindow -->

`true`: the game opens its window hidden. It still draws, and screenshots of benchmark runs are taken, but nothing shows on the screen; for tools that make pictures of maps. Default `false`.

## windowTitle <!-- #windowtitle -->

A name added to the window title, shown as `wkbai - <name>`, to tell apart several games running at once. Left out: the name in the `WKBAI_TITLE` environment variable, if it is set; else the title is just `wkbai`.

## Kept by the menus <!-- #kept-by-the-menus -->

These are in the file too, written by their menus: `graphicsPreset` and `graphicsPresetVersion` (the [graphics quality](graphics/quality.md) the settings were saved as, for later updates; changing them here does nothing now), `graphicsPresetNote` (after an update changed Ultra: a note the Quality page still has to show, once), `keyBindings` (the [Keyboard](controls/keyboard.md) page), `matchmaking` (the [Online](online.md) page; the server itself: [Hosting a Nakama server](../multiplayer/nakama-server.md)), `disabledMods` and `modLoadOrder` (the [Mods screen](../ui/frontend/mods.md)) and `agentControl` (the [Agent control](agent-control.md) page). Every other Options entry is saved under a name of its own; its help ids (`option/<name>`) include that name.
