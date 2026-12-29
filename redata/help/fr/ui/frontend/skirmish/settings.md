---
title: Settings tab
order: 20
translation-of: a39cbfdce336
---

# Settings tab <!-- #settings-tab -->

The map and the rules of the game. The values here start as the original game's defaults, except that Clear Fog Of War is off.

![The Settings tab in Standard mode](shot:frontend-skirmish-settings)

## Map preview <!-- #map-preview -->

The chosen map's picture, at the top left. A map without a picture shows its name instead.

## Players filter <!-- #players-filter -->

**All** lists every map; the round buttons **2** to **8** list only the maps for that many players. The chosen map stays selected when it is still in the filtered list.

## The map list <!-- #the-map-list -->

The maps to play, as "4 Peaks (2)": the name, then the number of start positions. The skirmish maps come first, then the Kingmaker campaign's provinces as skirmish maps, then maps saved with the [map editor](../map-editor.md) and other [map folders](../../editor/map-format.md) under their own names (only with All). A map named "N Player ..." is listed with the skirmish maps instead ([Name it for Skirmish](../../editor/saving.md#name-it-for-skirmish)). A map folder may bring its own day, seasons and weather, which the game starts with in place of the [Seasons & Weather tab](weather.md)'s settings you left at their defaults ([the map's own day and weather](../../editor/map-format.md#the-maps-own-day-and-weather)). Click one to choose it; the [Players tab](players.md) sets up its positions again. A map whose name doesn't start with "N Player" gets one position for each start it has.

**Preparing the map:** a map folder that is new or has changed is built first ([the build folder](../../editor/map-format.md#the-build-folder)). A "Preparing the map" window with a progress bar and the current stage covers the lobby until it is done, about 40 seconds for a large map, once after each change. The game doesn't freeze meanwhile.

## Start Food, Wood and Gold <!-- #start-food-wood-and-gold -->

How much of each resource every player starts with (Standard mode only). 0 to 100,000; at first 500 food, 500 wood and 200 gold. **-** and **+** step by 100 (gold by 50); hold a button to step faster, hold Shift to step ten times as far.

## Population Limit <!-- #population-limit -->

The most people (peasants and soldiers) each player may have: 10 to 10,000, at first 200, in steps of 10 (100 with Shift). Standard mode only.

## Randomise Resource <!-- #randomise-resource -->

Whether the map's stone and gold stay where the map maker put them. **Off:** they do. **Low**, **Medium** (at first) or **High:** they are removed and placed again at random, near each Manor and over the map, in that amount. A click takes the next.

## Standard mode and Valhalla mode <!-- #standard-mode-and-valhalla-mode -->

The two kinds of game:

- **STANDARD MODE:** each player starts with a town and builds up an economy and an army.
- **VALHALLA MODE:** each player starts with a Manor and an army bought with Resource Points on the [Army Enlistment tab](army.md). Capturing and holding flags scores victory points; the first player to reach the limit wins, and a player whose units are all gone loses. The resource steppers make way for Valhalla's own five.

## Resource Points <!-- #resource-points -->

Valhalla only: the points each player has to enlist an army with. 0 to 100,000, at first 2,500, in steps of 250.

## Victory Point Limit <!-- #victory-point-limit -->

Valhalla only: the victory points that win the game. Each held flag adds to its holder's points every second. 1,000 to 1,000,000, at first 10,000, in steps of 1,000.

## Valhalla Mode Food <!-- #valhalla-mode-food -->

Valhalla only: the food each player has to keep the army fed. 0 to 1,000,000, at first 20,000, in steps of 1,000.

## Unit Lives <!-- #unit-lives -->

Valhalla only: how often a fallen unit comes back. 0 is **Infinite**, the default; otherwise 1 to 100.

## Capturable Flags <!-- #capturable-flags -->

Valhalla only: how many flags are placed on the map to fight over. 0 to 20, at first 4.

## Team Placement <!-- #team-placement -->

With teams chosen on the Players tab, team-mates start at neighbouring positions round the map instead of where the list put them. Each player keeps their colour. Off at first.

## King Piece <!-- #king-piece -->

Standard mode only. Each player gets a king in front of their Manor, with a banner; if your king dies, you lose. Off at first.

## Clear Fog Of War <!-- #clear-fog-of-war -->

On: the whole map is visible to everyone all game. Off (wkbai's default): you see only what your units and buildings see, and what you have explored stays dimmed. See [fog of war](help:mechanic/fog-of-war).

## Allow Diplomacy <!-- #allow-diplomacy -->

On, with no teams chosen: players can change their relations during the game (offer alliances, make peace, declare war). With teams chosen, the teams stay as they are all game either way, and team-mates can send each other tribute. See [diplomacy](help:mechanic/diplomacy).

## Team Reconnaissance <!-- #team-reconnaissance -->

On: every player starts with the research that lets allies see what each other's units see.

## Barbarian Tribes <!-- #barbarian-tribes -->

On: one or two barbarian huts appear at random places that can be reached from a Manor. The barbarians are a player of their own, hostile to everyone. A village's guard walks out of its ring of huts to fight enemies that come near, and its raiders set out from the village's edge.

## Aggressive AI <!-- #aggressive-ai -->

wkbai's own, on at first: the AI Generals keep fewer peasants and attack whenever they can afford an army. Off, they play as the original's scripts alone make them. A [Lua AI](players.md#ai) needs it on.

## Free peasants for the AI <!-- #free-peasants-for-the-ai -->

wkbai's own, on at first (Standard mode, with Aggressive AI on): every AI General gets 50 food, the price of a peasant, every 30 seconds for the first 20 minutes. Each gets the same, 2,000 food in all; human players get none. Off, the AI Generals start on the same terms as you. Either way, an AI left with fewer than 4 peasants and too little food to train one gets the food for the next. A game saved before wkbai had this setting goes on without the free peasants.

## Record game <!-- #record-game -->

wkbai's own, off at first: the game is recorded to be watched again from [Load Game > Replays](../load.md#replays). A recording holds only the setup and the orders given, so it stays small.

## In multiplayer <!-- #in-multiplayer -->

The host's lobby has more settings on this tab, see [the host's lobby](../multiplayer/host.md#the-hosts-settings): Lock Server, AI takes over players who leave, Allow spectators, and the rules for guests' mods, builds and agent players.

> wkbai: the original's switches and steppers are all here, with the same defaults except Clear Fog Of War, which wkbai leaves off.
