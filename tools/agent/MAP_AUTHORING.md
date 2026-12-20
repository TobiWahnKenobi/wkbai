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
5. **The climate.** Offer the classes in words: oceanic (Britain: mild, changeable), continental (cold
   winters), Mediterranean (dry summers), steppe, desert, river oasis (a desert with a great river and its
   annual flood, the Nile's), monsoon, rainforest, subarctic, maritime subarctic (Iceland, the fjords), or
   "from the latitude and the land" (auto). Store it with `set_map` (`/environment/climate`,
   `/environment/warmCurrent` for a Gulf-Stream coast) and read back `describe_map`'s `climate`: `derived` is
   what the land itself makes of it, `played` what the game will use. If they differ, say so and ask.
6. **The water's character**, if the reference doesn't say: streams from the hills, a great river from
   beyond the map (section 3's exception), lakes, the sea and its tides.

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
- **The one exception: a great river from beyond the map** (the Nile, the Euphrates, the Indus). It
  enters at full width over the map's edge and may leave over another; its springs lie far outside.
  Build it only when the user asks for such a river or the reference has one, and then build all of it:
  - a dry climate: desert or steppe land (the latitude about 15-35 degrees, or a dry interior to 45) with
    `/environment/climate` "river oasis" (or auto, which derives it from the land below);
  - the river's line drawn from beyond one edge to beyond another (start and end 100-150 m outside the
    playable square, in the edge band), `water: true`, wide (40 m or more) and deep (`depth` 4-5,
    `waterDepth` 2.5-3), with `fords` so the banks are joined, in a broad `valley` whose floor is the
    flood plain;
  - more than 2% of the map under the river's water (the climate test: `describe_map` climate.inputs
    `waterShare` minus `seaShare`; `riverFromEdge` true);
  - `farland` river hints at both ends with `at` on the river's exits (`water_report` riverExits: the
    points on the map's outer border, not the playable edge);
  - a flood plain worth flooding: farmland and grass within a few river half-widths, desert beyond.
  Then `describe_map`'s climate must read `derived` "river oasis" with `annualFloodM` above 0: the river
  rises over its plain once a year and leaves the land fertile. `examples/nile_valley.json` is a whole map
  built this way.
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
  it in a shot. A fall pours from a channel into level water or over a cliff; water never falls
  sideways out of a sloped stream, and a flood never spills over a steep slope.
- **Deep enough for a dry spell.** The weather lowers rivers and streams (a drought by metres), so
  shallow water leaves pools and dry stretches. Give streams `depth` 2 with `waterDepth` 1.2, rivers
  `depth` 3-3.5 with `waterDepth` 1.8-2, a delta `depth` 1.8 with `waterDepth` 1.2 (it still reaches the
  sea at low tide).
- **Narrow water is coarse.** The land's grid is 5 m: a 5-6 m stream is one vertex wide, so its banks
  are blocky. Make streams 6 m or more where they show, and keep their courses smooth.
- **Rivers out of the map** carry on into the far land (Extend map). Point a `farland` river hint at
  each exit so the far land turns with it; `water_report` lists the exits and warns about a hint with
  no river. Put the hint's `at` on the exit point `water_report` gives (on the map's outer border, not
  the playable edge), or it finds no river.
- **The far land carries on the map's ground.** A map whose land is more than about 30% sand gets a
  desert beyond its edges (sand in big patches, few trees; all sand from 60%); below that it is green
  with woods. A desert map with green far land has too little sand painted on it.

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

1. `check`: 0 errors and 0 water faults, every fairness ratio met (section 5). Read every warning and
   fix what can be fixed. What may stay, said in the hand-over note:
   - a few `edges` warnings where three grounds meet on a cliff or an escarpment corner ("no picture
     joins them"): the tile solver's limit; repaint only if one shows in a shot;
   - a choke point (`info`): often wanted (a ford, a pass); widen it if armies should cross in formation.
2. `preview`: the top-down pictures, then in-game shots at the graphics quality `quality` (default
   Ultra with the view distance of the whole map, so the far land and the best water show; `settings`
   adds wkconfig keys). The first shots at a quality take long (shaders, the far land), later ones a
   few minutes. The automatic cameras look at each start, the first faults, the falls, the lakes, the
   river at the map's middle and the far land on each side; add `cameras_extra` for the rest. Shots have
   no interface and no tilt-shift. Look at every feature:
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
   Look in more than one season and weather, with `environment`: `[["season", 3.5]]` (winter: snow,
   ice), `[["season", 1.5], ["hour", 6]]` (a summer dawn), `[["weather", 9]]` (a drought: low water;
   do the streams still reach their lakes?), `[["weather", 3]]` (heavy rain: high water). The weathers'
   numbers: 0 clear, 1 cloudy, 2 rain, 3 heavy rain, 4 thunderstorm, 5 fog, 6 snow, 7 blizzard,
   8 heatwave, 9 drought, 10 showers, 11 sleet, 12 gale. A river oasis: also at the flood's peak (summer).
4. **Hand over:** the map in the player's saved Maps, the pictures, and a short note listing what
   the user asked for, where it is on the map, and what to look at.

   Then fix everything the user reports, all of it, and say what you couldn't fix and why.

## 7. Worked examples

`examples\` beside this file holds whole maps as recipes: the exact tool calls, in order, that made
them. Read the one nearest the user's map before you start; reuse its shapes and numbers, not its
places. `run_recipe.py` builds one (`python run_recipe.py examples\nile_valley.json --game-path
"<Warrior Kings Battles folder>" --name "<a new name>"`).
- `fallen_city.json`: 3 players, 512 tiles, oceanic at 52 N. A cliffed west coast with a cove and sea
  stacks, beaches in the north, a mountain whose spring-fed streams and falls fill a lake, the lake's
  river widening into a sandy delta, shire country, a walled ruined city. The map of 18 play tests:
  `fallen_city.md` says why each number is what it is.
- `nile_valley.json`: 2 players, 256 tiles, river oasis at 26 N. The great river from beyond the map
  (section 3's exception), its flood plain, sandstone escarpments with ramps. `nile_valley.md`.
Build your own map with your own calls, in this order: `new_map`, `set_map` (description, climate),
`plan_terrain`, `set_material_rules`, `set_water`, `set_bases`, `set_scatter`, `check`, `describe_map`,
`water_report`, `preview`. Keep your calls as a recipe too: it lets you build the map again after a
fix, and the user can rebuild it.
