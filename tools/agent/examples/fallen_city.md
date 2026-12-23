# 3 Player Fallen City: why the recipe looks as it does

`fallen_city.json` is the map built from a player's description by the tools alone, then corrected
through 18 play tests. These notes give the reason behind each choice, so you can reuse the reasoning
on another map rather than the coordinates.

The description: "3 Player map. Coast on the west (rough, cliffs), flatter coast to the north with sandy
beaches. Huge mountain in the south with hills around it. Lots of waterfalls and little rivers into a
lake; the lake's river widens north into a delta. Fertile shire in the east. Gold and stone in the south,
ruins of a great city in the middle."

## Size and players
- 512 tiles (2.56 km): it was asked before building. For 3 players it turned out large; 320-384 would
  have been enough. Ask, and suggest by the number of players.
- The starts are west, north and east of the city, each on a `flat` of 110 m radius and at about
  the same distance from the city and its gold.

## Land
- **Two coasts as lines with `seaHand`**, not `side` coasts. The first draft used sides and made a
  rectangle; the player asked whether a rectangular landmass was realistic.
- **The west coast:** `cliffs` 1 with `cliffHeight` 26 m, `detail` for a ragged shore, one `cove` with
  a beach at its back, 10 `stacks` offshore. The cliffs are cut after the erosion, or the erosion
  rounds them away. Cliff tops spiked where the terrain spline overshot, so the tool now clamps them.
- **The north coast:** `beach` 80 m, no cliffs, a gentle `shelf`.
- **The mountain:** a `hill` of 270 m, shape `peak`, `irregularity` 1, with five lower hills round it,
  overlapping, so there is no lone cone.
- **The falls need ledges.** Two `plateau` ledges (`cliffs` 0.9) stand where the streams should fall;
  without a drop there is no fall.

## Water
- **Seven streams, each from springs** (`headwaters` 2 rills of 200 m, traced uphill), each running into
  the lake's water, not its shore. `followLand` 40 keeps a meander in its valley.
- **Depths for a dry spell:** streams `depth` 2 with `waterDepth` 1.2, rivers 3-3.5 with 1.8-2, the
  delta 1.8 with 1.2. At 0.3-0.6 m of water, any drought left pools and a dry stretch above the falls.
- **The lake** is a `basin` with its `water` level (28 m). Its river leaves from the water itself, as
  a spill, not a fall.
- **The river** is three reaches widening northwards (12, 18, 26 m), with `bars` (sand banks), then a
  delta of three arms on a `flat` 0.5-1 m above the sea. Higher, the arms fell into the sea at the beach.
- **Sea floor at the mouths** is graded to a little below the sea, so no step shows at low tide.
- `set_water` names the western sea (waves 1.4 from the west) and the far land: sea to the west and
  north, mountains to the south, lowland to the east.

## Ground
- The `temperate` preset with the map's own rules before it (`rulesMode` before): the lake's sand
  floor and shore, sand bars, delta sand, sea cliffs on the cliffed coast only, the north beach, the
  city's cobbles and worn earth, the shire's farmland and meadow.
- Every rule is held to its place with `area`, its border wandering (`areaJitter`), so no straight
  edges show.
- No river-bed ground beside a river: the game fills painted river bed with water, which drew sheets of
  water over the banks.

## Objects
- **Bases:** the same gold, stone and two woodlots near each (`near: bases`); the check's fairness
  ratios all at 1.0 or close.
- **Southern gold and stone** by `area`, away from the bases (`notArea`).
- **Woods** by `habitat` in organic patches; pines above 45 m; none in rivers.
- **The city:** a ring of walls on straight runs along x and z only (the engine has no diagonal
  walls), standing sections with ruined ones, towers and gatehouses at the corners, breaches; inside,
  150 and more ruined buildings packed along the streets' lines (`yawGrid` 90), big ones among them.

## What the play tests changed
The tools learnt most of this from the play tests: coasts by lines, cliffs after erosion, clamped
cliff tops, springs, deeper channels, delta height, river-bed ground only under water, walls along
axes, falls only from a channel into level water, the sea floor graded at the mouths. Each is in
`MAP_AUTHORING.md` now.
