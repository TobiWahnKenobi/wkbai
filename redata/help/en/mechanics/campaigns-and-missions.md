---
title: Making campaigns and missions
ids: [mechanics/campaigns-and-missions, mechanic/campaign-json#campaignjson, mechanic/mission-json#missionjson, mechanic/branching-campaigns#branching-campaigns, mechanic/campaign-flags#outcomes-and-flags, mechanic/script-words#new-script-words, mechanic/jarls-ford#the-sample-jarls-ford]
order: 235
---

# Making campaigns and missions

In wkbai a campaign is a file, `campaign.json`, and a mission's objectives, triggers, text windows and camera paths can be a file too, `mission.json`. Both are plain text, so a campaign can be made without the original's tools and shipped in a [mod](mods.md). The campaign screen lists every campaign it finds, Kingmaker first ([the campaign screen](help:ui/frontend/campaign)).

## campaign.json

A campaign is the file `Campaigns\<id>\campaign.json`, where `<id>` is the campaign's name. It is read from a mod (format 3, [mods](mods.md#mod-format-3)), from `saved\Campaigns\<id>\` in your [user folder](../files.md#your-own-folder), or from the game data.

- **Kingmaker** is converted from the original's `Campaigns\Kingmaker.cam` when it is loaded, so nothing of the game is copied, and it plays exactly as before: the same provinces, neighbours, Generals and deal. A `Kingmaker\campaign.json` in a mod or in `saved` replaces the conversion, so a mod can change Kingmaker.
- **Its kind:** `conquest` (a map of neighbours, as Kingmaker), `chapters` (the nodes in order) or `branching` (how a node is won decides what comes next; below).
- **The campaign:** its name, the campaign map's picture (without one the map is a plain panel with the nodes' markers and names), the story shown at the start, the start options (Kingmaker's starting resources and Advances, or a fixed start), the first node, whether won nodes can be played again, and what is carried from one node to the next (the carried items: all, none or a list).
- **A calendar:** a starting year and season, moved on by a season, a year or some seasons for each node won. The date is kept in the campaign, and its season is the node's starting season.
- **The environment:** day and night, seasons, weather, latitude and climate, in the same form as a [map folder's](../ui/editor/map-format.md) `environment`, for the whole campaign and for each node. A campaign without them plays as Kingmaker does, with all of them off.
- **A node** is one battle: its level, its name, bonus and story text, its region on the map and its marker, its neighbours, the nodes that must be won first (`requires`), the nodes it opens (`unlocks`), and the tier of each AI General (Conscript, Veteran, Elite; [AI opponents](ai-opponents.md)). Story Generals can be put on chosen nodes; the rest are dealt by tier from the campaign's seed.
- **Text** is written into the file, or given as the key of a line in the game's texts (`Languages\Language.txt`, or a mod's additions).
- A node is won when its script calls `CONQUER_LEVEL`. The campaign then keeps the node, the carried items and the new date. A node played again changes nothing.

## Branching campaigns

In a branching campaign (`campaign.json` version 2), the way a node is won decides the next node.

- **Outcomes:** a mission is won with a named outcome, for example `spared` or `razed`. Each outcome of a node names the nodes that come next, the flags it sets, and an outro of its own; `*` stands for any other outcome. The next node can depend on flags too.
- **The end:** when the outcome a node was won with leads nowhere, that branch is over, and the campaign map says the campaign has come to its end.
- **Intro and outro:** a campaign, and each node, can have steps played before (intro) or after its first win (outro). A step is a text in a box with OK, a video (played as the intro video is), or a **cinematic level**: a level played with a mission of its own that wins nothing; the campaign map goes on when it ends, and leaving it from the menu skips it.

## Outcomes and flags

Flags are named numbers carried from mission to mission, such as whether you showed mercy. A node's game starts with the campaign's flags; its script reads and sets them. When the node is won, the game's flags and the outcome's flags are kept in the campaign, with the outcome itself. A flag never set is 0. As with the items, a node played again changes nothing.

## mission.json

A node can name a `mission.json` (a name alone is in the campaign's folder). It holds:

- **Objectives**, each with its text and a marker on the minimap, shown, greyed or hidden, and marked done.
- **Triggers**, checked every second of game time: at the start, after some seconds, by a flag, by a player's item, by a player's units near a place, when the objects of an alias are gone, when an objective or another trigger is done, and any of these together (all, any, not). A trigger fires once, or every second it holds, and can start switched off.
- **Actions:** objectives and markers, text windows of one or more pages (with up to 4 buttons, each with its own actions, for a choice), flags and items set or added to, camera paths, cinematics, triggers switched on and off, actions some seconds later, winning with an outcome, losing, locking the time and the interface.
- **Camera paths** of key positions, each with where the camera is, where it looks and the seconds to it.
- **Cinematics** (the intro, the outro or any action): the interface off and the time held while a camera path plays and a text window is shown; they end with OK, a button, or the path's time.
- **Settings:** an environment block, applied after the campaign's and the node's.

wkbai turns a mission into ordinary game set script when its node starts, so it runs as the original's missions do: the [objectives window](help:ui/hud/objectives), the text windows, the camera paths and the time lock. A game saved during a mission keeps the mission, so it goes on after loading, and so do replays.

## New script words

Game set scripts, a mission's included, have four new words:

| Word | Kind | What it does |
|---|---|---|
| `CONQUER_LEVEL "<outcome>"` | action | wins the level, as the original's `CONQUER_LEVEL`, with an outcome for a branching campaign (without one, as before) |
| `SET_CAMPAIGN_FLAG "<name>" <value>` | action | sets a campaign flag |
| `CAMPAIGN_FLAG "<name>"` | value | a campaign flag, 0 when never set |
| `UNITS_NEAR_POSITION <players> <position> <radius>` | value | how many of the players' characters are within that many metres of the place |

## Checking and converting

From a command prompt in wkbai's folder:

- `wkbai --campaign check <id>` loads a campaign and says what is wrong with it; `wkbai --campaign list` lists the campaigns found, with where each comes from.
- `wkbai --campaign convert` writes Kingmaker's conversion to `exported\Campaigns\Kingmaker\campaign.json` in your user folder, as a start for your own.
- `wkbai --mission check <mission.json>` checks a mission; `wkbai --mission compile <mission.json>` writes its game set script to `exported\Missions`.

A file that is wrong is refused with the reason, also a newer version of the format than your wkbai reads.

## The sample: Jarl's Ford

wkbai's source (not the installed game) has a sample campaign, `samples\JarlsFord`: a mod of format 3. Copy the folder into your mods folder, and the campaign screen lists "Jarl's Ford" beside Kingmaker. It plays on the original's 4 Peaks map, so nothing of the game is in it, and all its text is in its own files.

- Four nodes: the ford, then the hall or the pursuit, then the crown.
- The ford has a text intro and a cinematic level (the camera circles the ford). It ends with a choice: spare the jarl (the flag `mercy` becomes 1 and the hall comes next) or burn his hall (the pursuit comes next), each with its own outro.
- The hall reads the flag: with mercy, the jarl's men bring gold and food. The crown, the end of both branches, reads it again for its last words.

> wkbai: the original's campaigns are `.cam` files and their missions game set script only; campaign.json, mission.json, branching, flags and the four script words are wkbai's own.
