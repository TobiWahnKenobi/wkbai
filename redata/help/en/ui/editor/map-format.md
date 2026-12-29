---
title: wkbai's map format
ids: [ui/editor/map-format, ui/editor/map-folder, mechanic/map-format, mechanic/map-folders, mechanic/map-authoring#designing-maps-with-an-ai-assistant, mechanic/map-catalog#the-catalog-and-describe, mechanic/map-checks#the-map-check-and-previews, mechanic/map-terrain#the-land-from-a-plan, mechanic/map-materials#the-ground-from-rules, mechanic/map-scatter#woods-and-resources-from-rules, mechanic/map-bases#bases-from-rules, mechanic/map-fairness#placement-and-fairness-checks, mechanic/generated-transitions#generated-transitions, mechanic/far-land#stored-far-land, mechanic/far-land-hints#hints-for-the-far-land, mechanic/water-checks#the-water-checks, mechanic/ground-rules#the-ground-from-rules, mechanic/terrain-generator#the-land-from-a-plan, mechanic/heightmap-import#heightmaps-and-real-land, mechanic/elevation-import#heightmaps-and-real-land, ui/editor/import#importing-an-original-map, mechanic/diagonal-cliffs#cliffs-across-the-diagonal, ui/editor/map-format/split#cliffs-across-the-diagonal, ui/editor/compile#the-build-folder]
order: 95
---

# wkbai's map format

wkbai keeps the maps it makes in a format of its own: a **map folder**, `<name>.wkbai`, that holds the map, its level and its water together. The [map editor](index.md) saves into one, and wkbai plays the original game's maps as well as map folders. This page is for map makers; to play a map, you only need to find it in [Skirmish](../frontend/skirmish/settings.md#the-map-list).

## Why a folder

- **One thing to share.** The map, its level and its water design travel together.
- **Your hand edits kept apart.** The folder keeps what a map maker changed by hand in layers of its own, on top of what the map was made from. When the map is built again from its source (by a tool, or after an import), your height strokes, painted tiles and moved objects stay.
- **No old limits.** Any number of lakes, finer heights, a speed for each river, and cliffs that run straight across the grid's diagonal ([below](#cliffs-across-the-diagonal)).

The original game can't read map folders. To play a map in the original, use [Export for the original](saving.md#export-for-the-original).

## What's in a map folder

| File | What |
|---|---|
| `map.json` | The map's settings: its size, edge, height scale, sky, sun and fog, its textures, its ground's material, its players, optionally its own day, seasons and weather (below), and optionally the plan its land is made from ([the land from a plan](#the-land-from-a-plan)) |
| `heights.png` | The heights, as a 16-bit grey picture with a point for each corner of a 5 m tile; north at the top |
| `heights.hand.png` | What the editor's brushes added to the heights |
| `layers\source.png` | A heightmap or real land the heights were made from (optional, see [heightmaps and real land](#heightmaps-and-real-land)) |
| `tiles.hand.json` | The tiles painted by hand |
| `water.json` | The lakes (any number) and the [water design](water.md): surface, sea regions, waterways and their speeds, waterfalls |
| `level.txt` | The level: players, objects, zones, aliases, and which objects were made by the map's rules and which by hand |
| `minimap.png` | The minimap's picture (optional) |
| `build\` | Made by wkbai, never edited (see [the build folder](#the-build-folder)) |

The files are plain JSON, text and PNG pictures, so a map maker can also change them with other tools.

## Where wkbai finds them

- `saved\Maps` in your [own folder](../../files.md#your-own-folder), where the editor saves;
- the `Maps` folder of an enabled [mod](../../mechanics/mods.md);
- the game folder's `saved\Maps`.

The skirmish lobby and the Map Editor list each folder once. A folder named "2 Player Green Vale" is listed among the skirmish maps as "Green Vale (2)" and found by the Players filter; under any other name it is at the end of the list, with the filter on All, with one player position for each of its starts. A level of the same name as a folder is not listed again.

## The map's own day and weather

A map's `map.json` may carry an `environment` block: whether the map has day and night and how long a day is, the hour and moon it starts with, whether it has seasons, how long they are, which comes first and how harsh they are, and how often the weather changes and which weathers may come, and the map's `latitude` (degrees, -75 to 75, negative is south; 47 if missing), which sets the sun's path and the day's length ([Sun and latitude](latitude.md)), the `fog` (in a game with the lobby's [Kinds of fog](../frontend/skirmish/weather.md#kinds-of-fog) on: `strength` for the fog weather, `morning`, `sea` and `hills`, each held at that strength from 0 to 1 all game; left out, the weather decides; the map can't switch the kinds of fog on), the `climate` (a climate's key: `oceanic`, `continental`, `mediterranean`, `steppe`, `desert`, `river oasis`, `monsoon`, `rainforest`, `subarctic`, `maritime subarctic` (also `maritime` or `subpolar oceanic`), or `classic`; `auto` works it out from the latitude and the tiles, and so does a map folder without a `climate`; [Climate](climate.md)), `warmCurrent` (`true` for a warm sea current off the map's coast, like the Gulf Stream: milder seasons, most of all the winters beyond 40° north or south, and a sea climate further north; [the map's climate](../../mechanics/climate.md#how-the-map-sets-its-climate)), and the `tides`: an open coast's spring range in metres, the time of high water and a range per sea region ([Tides](tides.md)). A new game on the map from the lobby starts with these in place of the [Seasons & Weather tab](../frontend/skirmish/weather.md)'s settings that were left at their defaults. A setting changed in the lobby stays as it was set there.

## The land from a plan

Instead of painting every hill by hand, a map maker (or an AI assistant) can describe the land in `map.json` and let wkbai make the heights from it:

- **`terrain`:** the land in general: its base height, the sea's level and how wide its beaches are, how rough the land is (noise), and how much water and weather have worn it down (erosion).
- **`features`:** a list of shapes, each at a position in metres, as objects are placed: **hill**, **range** (a ridge along a line, with passes through it), **plateau** (with ramps up), **valley**, **basin**, **coast**, **island**, **river** (with fords), **pass**, **terraces** and **flat** (a level site, for example for a base). Each may have a name and a note of what it is for ("player 1's base", "the ford").

`wkbai --author terrain "<folder>"` turns the plan into `heights.png`: the shapes, then the roughness and the wearing, then the passes, ramps and river beds carved last, so that they stay passable. The same plan and seed always give the same land. Where the sea is, the folder's water gets a lake. It answers with numbers about the land: its heights, how steep it is, how much of it units can walk on (most units can stand on slopes up to 45 degrees), and for each shape whether it came out as asked: a plateau flat enough to build on, a pass or ramp not too steep, a river that never runs uphill. `wkbai --author terrain-stats "<folder>"` gives the same numbers for the land as it is now.

**Rivers with water:** a river in the plan with `"water": true` (and, if you like, a `"speed"` in metres a second) gets its water too: one sloped surface that runs down its course, with rapids, cascades and falls where the land drops ([waterfalls](../../options/graphics/water.md#waterfalls)). `grade` smooths its bed into an even fall over that many metres; `"trough": false` leaves out the broad valley it carves first, for rivers in real land that has its own valleys. The water never stands above its banks, and lakes on the land keep their rims. Where the land beside it is flat and lower than the water, it gets a low natural bank (at most half a metre over the water), so the water ends along the river's own curve instead of in steps of the tile grid. Where the bank would have to rise more than 0.75 m, the land is left as it is; the build's report (`terrain.generated.riverBanks`) counts those places and names every 50th (`leftLowAt`).

**Your hand edits stay.** The plan only ever writes `heights.png`. What you changed with the [height brushes](terrain.md) is in `heights.hand.png`, which is never touched, and is added on top as before.

## The ground from rules

The ground's textures can come from rules too, in `map.json`'s `ground`: a preset (temperate, nordic or dry), the material where no rule holds, and a list of rules, the first that holds wins. A rule names a material (such as grass, rock, sand or snow) and when it applies: by height, height above the sea, slope, how the land curves, how wet it is, near a river or the sea, a painted mask, and so on. `wkbai --author materials "<folder>"` paints the tiles from them: it picks a material for each point, then a picture for each tile whose sides match its neighbours' by the texture database's own edge rules, so that one ground passes into the next without seams. Tiles you painted by hand stay. It answers with how much of each material there is and where tiles didn't fit, with `--png` also as a map from above. `wkbai --author material-presets` lists the materials and the presets.

A material is a mix of grounds, as on the original maps: large patches with ragged edges and smaller ones scattered through them. `patchScale` sets the size of the largest patches, and each ground's weight sets its share. Grass, for example, is mostly GRASS1, with GRASS3 and some GRASS4. Most of the other built-in materials have a second ground in small patches: beach (SAND2, SAND3), farmland (GRASS2, GRASS1), meadow (GRASS3, GRASS2), dry and barren grass (GRASS3), hillside (ROCK1), rocky grass (GRASS1), scree (GRASS5) and mud (GRASS1). Where three of these grounds meet, [generated transitions](#generated-transitions) join them.

## Generated transitions

The game's textures have no transition for many pairs of grounds, such as grass to rock or sand to hillside, and none for three grounds meeting in one tile. Where the ground rules need one, wkbai makes it:

- **Made on your machine:** blended from the game's own pictures (the HD pack's when it is on) the first time a game loads its ground textures, which takes a while once (several at a time, on all but one of your processor's cores). Meanwhile the loading screen shows "Making the ground transitions (once)" with a count and a bar of its own, and the window keeps answering; the skirmish lobby no longer makes them when it opens (it waits for the game's loading screen). When a map folder is [built](#the-build-folder), its "Preparing the map" window (in the skirmish lobby and the map editor) makes them too and gives them most of its bar. They are kept in `saved\Maps\Map_Textures\Generated` in your user folder. They are made again on the next load when a picture they come from changes, for example when you switch the HD pack or a mod's ground pictures on or off. Deleting that folder makes them all anew. They are never shipped, and the game's own transitions are always used first; a generated one only fills a pattern the game lacks.
- **Edges the rules leave out:** two pictures the texture database's edge rules don't allow side by side are still taken when their pixels meet well enough that no seam shows.

With both, the tiles where no picture fits are rare: on large maps of real, hilly land a few dozen, where they had been thousands. The build's report still names them.

## Bases from rules

`map.json`'s `players` and `bases` lay out the players' bases when the map is built:

- **Starts:** each player's `start` is a place in metres, or `"auto"` for the build to choose one (`bases.auto` for every player without one). Chosen starts lie as far from each other as they can, away from the map's edge and from water, on ground level and roomy enough to build on.
- **The civic centre** (a Manor unless `base` names another) goes on the nearest place near the start where the game's own rules would let a peasant build it, facing the map's middle, with a town of its own, so the player can build houses round it from the first minute.
- **Buildings:** `buildings` (one player's, or `bases.buildings` for all) lists what else each base starts with: how many, at what distance from the civic centre, and on which side (towards the middle, away from it, or a direction). Each goes on the nearest place the game's rules allow, with a path kept free before the civic centre's door.
- **Peasants** stand in rows before the door.

The build's report (`bases`) says where each start, civic centre and building went, and names any that found no place.

## Woods and resources from rules

`map.json`'s `scatter` places trees and resources for the map by rule each time it is built, as the Neutral Player's: forests on chosen materials, with their density, spacing, clumping, slope and distance from the bases, up to a most; gold and stone in groups near the bases or over the map.

- **Forests by habitat:** a rule with `habitat` grows its forest where trees would grow: on good soil in patches, more on shaded slopes than on sunny ones, likelier near water but not in lines along it, thinning out towards the high ground, with clearings, and never on waterlogged banks. `cover` sets the share of the land forested; the rule keeps to a budget of trees per square kilometre (`maxPerKm2`, 700 by default, about what the original maps have), so the woods stay dense where they are rather than thin everywhere.
- **Fair resources:** groups near the bases (`fair`, on by default) are laid out the same for every base: the same number, of the same size, at the same distances; only the side differs.
- **Other rules** can follow the ground's moisture (`moisture`) or a painted layer (`densityMask`). A forest's mix of trees can change with the height (`objectsHigh`), or follow a painted layer with `"highMask"` (for example a picture of where the pines are). Nothing is put on water, on steep ground, on another object, next to a building or in a town. The resources near the bases are laid first, then the rest. The build's report counts what was placed, for each rule and each base.

## Stored far land

A map folder can bring the land around it: `farland.png` (16-bit heights, north at the top) and `farland.json` (where its south-west corner lies, its cell size, its lowest and highest heights and its sea level). With [Extend map](../../options/graphics/terrain-grass.md#extend-map) on, that land is drawn around the map in place of made-up hills and coasts, blending in from the map's edge.

## Hints for the far land

Without stored far land, a map can still say what lies beyond its edges: `water.json`'s `farland` is a list of hints that Extend map follows. Each has a `kind`, a direction (`toward`: a compass name such as `"east"` or degrees; north is the top of the map) and how wide an angle it covers, seen from the map's middle (`spread`, 90 degrees by default):

- **`sea`:** sea beyond that side, with its own coast; `level` sets its height where the map has no sea of its own.
- **`land`:** dry land, no sea.
- **`mountains`:** high ranges.
- **`lowland`:** gentle land, without the wild hills.
- **`river`:** the river that leaves the map nearest `at` (or every one on that side) bends toward that direction as it runs on.

`from` sets how far beyond the edge (in tiles, at least 8) the hint is at full strength, and `weight` how strong it is. A map without hints shows the far land as before.

## The water checks

When a map folder is built, its water is checked, and the build's report (`water`) and `wkbai --author describe` list what was found, with places in metres:

- **Lakes:** how big and deep each one is, and whether it is the sea or a lake. A lake that leaks off the map's edge, runs into the next valley far beyond where it is painted, floods over half the map or drowns a lower lake is a warning, as is a puddle: a large lake less than a metre deep everywhere.
- **Rivers:** how much of each one's course has water, its longest dry stretch, any place where its water rises downstream (a dam across it), and its speed. Painted river tiles that stay dry are named.
- **Falls and rapids:** every waterfall that will be drawn, with its width and drop, every placed fall that draws nothing, and the steep stretches drawn as white water.
- **Rivers leaving the map,** and every far-land hint; a river hint with no river leaving the map there is a warning.

## Placement and fairness checks

The build's report (`placement`, `fairness`) and `wkbai --author describe`, for original maps too, check the objects:

- **Placement:** every building against the game's own building rules, as if a peasant were putting it down there: ground, slope, room and its town. Each one that fails is named with its place. Units standing inside a building or in deep water, and resources on a building's ground, are named too.
- **Fairness:** for each base, the wood, gold, stone and food within 200 m (`bases.fairnessRadiusM`), the ground it could farm and its nearest rival. Where the poorest base has less than three quarters of the richest's wood, gold or stone, it is a warning.

The materials are data: `Maps\Materials\All_Textures.json` for the game's textures; a mod or texture set brings its own file of the same kind for its texture database.

## Heightmaps and real land

- **A heightmap picture** (`wkbai --author heightmap`): a grey picture (PNG of 8 or 16 bits, a raw file, an SRTM `.hgt` or a GeoTIFF), cropped and fitted to a range of heights, becomes the base of the plan (`layers\source.png`). The plan's shapes are blended with it, so rivers and passes can be carved into it.
- **Real land** (`wkbai --author elevation`): elevation data of a real place, from Copernicus GLO-30 GeoTIFF or SRTM `.hgt` files, or for Great Britain the Ordnance Survey's OS Terrain 50 (`.asc` tiles on the British National Grid, `"source": "os-terrain-50"`), fitted to the map: squeezed to the map's size, its slopes kept or made steeper, flattened where too steep to play, and the sea found. wkbai never downloads anything: without the files, `wkbai --author elevation-tiles` names the tiles the place needs, with where to get them, their size and their licence. The data's licence and the credit it asks for go into `map.json`'s references; keep them when you share the map. Maps of real places may carry more credits, for example for their woods and rivers, under `region.data`.

## The build folder

Before a map folder can be played, wkbai builds it into `build\` inside the folder: a map, a level and the water in the form the game loads, with a report of what it found. It does this by itself when the folder is new, when something in it changed, or when a new version of wkbai builds maps differently (as the one that brought [the ground from rules](#the-ground-from-rules) does), so the first load after a change takes a moment longer. In the skirmish lobby this happens in the background, under a "Preparing the map" window with a progress bar ([the map list](../frontend/skirmish/settings.md#the-map-list)). You can delete `build\` at any time, or leave it out when you share the map; shared with it, the map loads on the other computer without being built again, if it keeps its name and place among the maps, nothing in it changed and both computers have the same version of wkbai.

The build numbers the players as the original maps do (the Neutral Player 1026, the players from 1027), so the game's rules that name a player work on maps made in wkbai too: for example a cart that has lost its driver, the AI's diplomacy and the buildings along paths. Map folders built by an older wkbai are built again once, the first time they are loaded.

## Cliffs across the diagonal

The game draws each 5 m tile as two triangles. The original game always cuts every tile along the same diagonal, so a cliff or a steep coast that runs the other way across the grid comes out saw-toothed, one step per tile. On wkbai's own maps each tile is cut along the diagonal whose corners lie closest in height, so such a cliff is one straight face; with [terrain tessellation](../../options/graphics/terrain-grass.md#terrain-tessellation) on, the smoothed ground keeps to those faces. A cliff at another angle (not along a row, a column or a diagonal) still steps a little; ramping its heights over a few metres evens it out.

`map.json`'s `heights.split` sets the cut: `"auto"` the new one, `"fixed"` the original's. Without it, maps made in wkbai (and original maps saved from the editor) take `"auto"`; imported maps (below) keep `"fixed"`, and the original maps themselves are drawn as they always were. The editor's height brushes update the cuts as you paint.

The game follows the cut too:

- **Units stand on the ground as it is drawn**, so nothing floats over or sinks into a cliff's cut corner.
- **A cliff top's cut corners can be walked on:** a tile at the top whose flat half lies level counts by that half. The cliff itself still blocks, and so does the flat half at its foot.
- **Ray-traced shadows** fall from the cliffs as they are drawn.
- **A cliff tile's flat half** shows the ground of the plateau or the valley floor beside it instead of the cliff's picture, so the cliff's edge runs along the diagonal too.

## Importing an original map

`wkbai --author import "<level>"` turns an original map (for example `2 Player 4 Peaks.lvl`) into a map folder in `saved\Maps`, with every tile kept as it was. An imported map plays exactly as the original. Saving an original map from the editor also makes a map folder of it, with your changes in it.

## The catalog and describe

Two commands help a map maker see what can go on a map and what is on one. They run without opening the game's window and write their answer as JSON:

- `wkbai --author catalog`: everything that can go on a map, read from the game set and the texture databases that are loaded (so a mod's units and textures are in it): every unit, building and object by kind, with its footprint and what it holds; every group of ground textures with its kind of terrain, how units pass over it and which textures may border it; the skies, the trees and the limits of a map's size. The [generated transitions](#generated-transitions) are counted (`generatedGroups`), not listed with the game's groups. `--mod <name>` reads one mod, `--mod none` the game alone.
- `wkbai --author describe "<map>"`: a map, either a folder or an original level, in numbers: its size, its heights and slopes, its water, how much of each ground it has, and its objects by kind and player. `--png <file>` also draws it from above.
- `wkbai --author <folder>` builds a map folder; its report, with any warnings and the tiles they are about, is `report.json` in its `build` folder.

## The map check and previews

`wkbai --author check "<map>"` checks a map, a folder or an original level, in one pass, and names each problem with its place in metres, how serious it is (an error: the map can't be played as meant; a warning: it should be fixed; or worth knowing) and a suggested fix:

- **Players:** a player with no units or buildings, or no start camera.
- **The land:** how much of it a peasant can walk on, what blocks the rest (slopes, terrain, water), and land cut off from the main land. Cut-off land with buildings, units, gold or stone on it is a warning, with a ramp to reach it as the fix.
- **Ways between the starts:** for every two starts, their distance, the way by land and how much longer it is, and its narrowest point. Starts with no way by land between them are an error.
- **Placement, water and fairness:** as in [the water checks](#the-water-checks) and [the placement and fairness checks](#placement-and-fairness-checks), and also each start's nearest rival by land, the high ground near each start, narrow passes and how symmetric the map is.
- **Seams:** tiles whose ground pictures don't join, with the ground that would bridge them.

`--out <file>` writes the report as JSON; `--png <file>` draws the problems on the map.

`wkbai --author preview "<map>" --dir <folder>` draws the map from above in about a second: its relief, where units can walk (with the ways between the starts and their narrowest points), its water, the fairness circles round the bases, the problems, and the minimap. It also writes cameras above the ground for each start, the first problems, each side and the water (its falls, lakes and the river near the middle), for in-game pictures. The game takes those pictures without its interface, in clear weather, at the Ultra settings with the far land and the whole map in view. With [`hiddenWindow`](../../options/config-file.md#hiddenwindow) the game takes such pictures without showing its window.

## Designing maps with an AI assistant

The source code's `tools\agent` folder has a second server for AI assistants such as Claude Code, `wkbai_author_mcp.py`, beside the one for [agent control](../../options/agent-control.md). It lets an assistant design maps: look things up in the catalog, describe existing maps, make a new map folder, import an original map, read and change a folder's `map.json`, plan and make the land ([the land from a plan](#the-land-from-a-plan)), set the water (lakes, waterways and their speeds, seas, falls and [hints for the far land](#hints-for-the-far-land)) and read [the water checks](#the-water-checks), set the [tides](tides.md) and read what spring low water does, set the [climate](climate.md) and read what the map's latitude and tiles give, lay out the [bases](#bases-from-rules) and the [woods and resources](#woods-and-resources-from-rules) and read the [placement and fairness checks](#placement-and-fairness-checks), paint the ground by rules ([the ground from rules](#the-ground-from-rules)), bring in a heightmap or real land ([heightmaps and real land](#heightmaps-and-real-land)), build it, and [check it and draw previews](#the-map-check-and-previews), with pictures from the game itself. It can also open a map in the game and change it there: heights (with ramps up cliffs), ground, lakes and objects, check it, take pictures, undo and save. Each change is one undo step of the map editor's. This goes through [agent control](../../options/agent-control.md#changing-a-map). Before it uses real elevation data, it tells you which files it needs and where they come from, so you decide whether to fetch them. The game it opens runs with its window hidden unless you ask to see it. Its maps go into a work folder of its own, or into your own folder's `saved\Maps` so that Skirmish lists them. The file's own notes say how to set it up.

`tools\agent\MAP_AUTHORING.md` is the assistant's guide: what to ask about the climate and the water, the order of the steps, and the rule that every stream starts at a spring and runs to a lake or the sea. The one exception is a great river that comes in from beyond the map and floods every year, like the Nile, where the climate and latitude fit a river oasis. `tools\agent\examples` holds two worked maps, 3 Player Fallen City and a Nile valley, as recipes: the assistant's steps in order, with notes on each choice. `run_recipe.py` replays such a recipe from start to finish.

## In multiplayer

A map folder counts as game logic, like a level: every player needs the same copy, or the lobby says the logic doesn't match ([mods in multiplayer](../../mechanics/mods.md#mods-in-multiplayer)).

> wkbai: the original game has no map folders; its maps are a `.bcm` map and a `.lvl` level in its archives. wkbai still reads those, and the editor can still save them ([saving in the original format](saving.md#saving-in-the-original-format)).
