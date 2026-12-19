# Making a wkbai map: the rules

You are making a map for wkbai (Warrior Kings: Battles, modernized) with the wkbai-author tools.

A player will play it. Hold it to the original maps' standard: natural land, water that behaves like
water, ground that looks painted by hand, fair starts. These rules come from the maps made so far and
from the user's play tests of them. Follow all of them.

## 1. Ask first, then build

Before `new_map`, ask the user these questions, each with sensible choices:

1. **The reference.** A description in their words, a real place, a sketch, or an existing map to start from.
2. **The size.** Suggest sizes by the number of players and say how long a side is (5 m a tile).
   Never pick the size yourself.
   - 2 players: 192-256 tiles (1.0-1.3 km).
   - 3 players: 256-384 tiles (1.3-1.9 km).
   - 4 players: 320-448 tiles (1.6-2.2 km).
   - 6-8 players: 448-512 tiles.
3. **The players.** How many, and where each starts.
4. **The latitude.** Give example regions, not coordinates. It sets the sun's height and the day's length
   (`environment.latitude`).
   - "southern Spain or Sicily" (37°)
   - "northern France" (49°)
   - "England" (52°)
   - "Scotland" (57°)
   - "Norway's coast" (63°)
   - "the Sahara's edge" (25°)
5. **The climate.** Temperate, Mediterranean, dry, cold/alpine or wet. Use the map-climate tools where the
   build has them; otherwise set what `set_map` offers and say what is left out.

## 2. Land

- **Coasts are drawn lines, never a whole map's coast by `side`.** Two side coasts make a rectangle.
  - Draw each coast as a `line` of bays and headlands with `seaHand` (left or right of the line's direction).
  - Let the sea or the far land reach in at more than one edge, so the landmass isn't the map's square.
- **A rocky coast** has:
  - `cliffs`, `cliffHeight` (m above the sea) and `cliffVary`;
  - `detail` (0.6-1) for a ragged shore;
  - `coves` for beaches recessed between cliffs;
  - `stacks` (sea stacks) off the cliffs.
- **A sandy coast** has `beach` and a `shelf`.
- **Mountains and hills overlap.** Use `irregularity` and ledges (`plateau` with `cliffs`) for falls.
  Keep every flat a base or city stands on above every water level near it.

## 3. Water: every stream comes from somewhere and goes somewhere

- **Every stream and river starts from springs.** Give it `headwaters` (spring rills traced uphill), or
  start it at a lake or the outlet of another water. Never start it at full width on a bare slope.
- **Every stream ends in water:** a lake, the sea, or another river. Run its line into the water,
  not to the shore.
  - A lake's water need not be centred on its basin. Read where it stands (`water_report`, the
    relief) and aim the streams at the water itself.
  - The check reports a mouth on dry land (`mouthOnLand`); fix every one.
- **Courses follow valleys.**
  - Give rivers `followLand` (25-40 m) so the meander keeps to the lowest ground, never up a hillside.
  - Draw a river's bends as a smooth curve through bend points (a polyline's corners make kinks).
  - A stream across a slope is drawn as a row of triangles: avoid it.
- **A river leaving a lake starts at the lake's water.** Its outlet should read as a spill, not a fall.
- **A delta lies 0.5-1 m above the sea**, its arms shallow. Higher, its arms fall into the sea at the beach.
- **Sand banks:** `bars` on wide, slow rivers.
- **Falls are drawn where the water drops.** Put a ledge or a cliff where you want one, and look at
  it in a shot.

## 4. Ground

- Use the preset (temperate, ...) with the map's own rules before it (`rulesMode` before).
  - Keep each rule to its place with `area` / `notArea`.
  - River beds stay river bed whatever the map's rules say.
  - River-bed ground goes under the water only, never on the banks. The game takes river-bed ground
    for painted river and fills it with water, so a band of it on a dry bank draws as flat sheets of
    water over the land. Never paint "river bed" or SHALLOW_RIVER beside a river yourself.
- The preset's **forest floor** is dark: plant woods on it (`set_scatter` with `"on": ["forest floor"]`),
  or the player sees dark ground with no trees.
- A **cliffed coast's** `sea cliff` rule covers the whole cliffed line, round its corners too. A cliff
  face left to the preset's slope rules turns green.
- **Aim for variety**, as the original maps: grounds mixed in patches at more than one scale, never
  one texture over a whole plain.

## 5. Objects

- **Bases:** each with the same gold, stone and woodlots near it (`set_bases`, the base rules).
  Check the fairness ratios (gold and stone 1.0, wood 0.9 or more, nearest base 0.8 or more).
- **Resources by region:** `area` / `notArea` on count rules (the south's gold, away from the bases).
- **Forests:** by habitat, in organic patches (`habitat`, about 700 trees a km² overall), none in rivers.
- **A ruined city:** it must read as a city from the camera: packed ruined buildings (the game
  set's "Ruined ...", 150 or more in a 250 m circle for a big city, big ones like Cathedral, Castle
  and Palace among them) turned on its streets' lines (`yawGrid: 90`), and rubble (Ruins), on
  worn ground (road, track). Its walls are laid `along` a ring at the default 5 m spacing, so
  the pieces meet: mostly standing sections (the game set's "Unaligned Wall", a building of
  the Neutral Player, `yawOffsets: {"Unaligned Wall": 0}`: its model runs along its z, the
  ruin along its x) with ruined ones among them, towers and gatehouses as `corners`, and
  breaches as `gaps` with `breach: 3` (a row of lone blocks 10 m apart was rejected). Walls
  run only along x or z (the engine has no diagonal walls): draw the ring as straight runs on
  the 5 m grid with right-angled corners; `axisAligned` (on for walls) turns any slanted leg
  into two straight ones with a corner between.

## 6. Look before you hand over

1. `check`: 0 errors and 0 water faults. Read every warning and fix what can be fixed.
2. `preview`: the top-down pictures, then in-game shots with the player's own graphics settings
   (`settings`) of every feature:
   - each base;
   - the coast seen from the sea;
   - every fall and the lake's inflows and outlet;
   - the river's bends;
   - the city;
   - the map's edges into the far land.
3. **Look at each shot as a player would**, for:
   - spikes on cliff tops;
   - water drawn as triangles or with jagged edges;
   - foam on dry banks;
   - grass under water;
   - dark ground with no trees;
   - green cliff faces;
   - streams that stop short;
   - anything that starts out of nothing.

   Fix each in the plan or the rules, or in the tools when they can't do it, and look again.
4. **Hand over:** the map in the player's saved Maps, the pictures, and a short note listing what
   the user asked for, where it is on the map, and what to look at.

   Then fix everything the user reports, all of it, and say what you couldn't fix and why.
