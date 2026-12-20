# wkbai map recipes

Each `.json` here is a whole map as the exact wkbai-author tool calls that make it:
`{"name": ..., "about": ..., "calls": [[tool, {arguments}], ...]}`, with `{map}` standing for the
map's name. Each `.md` explains why the calls look as they do.

- `fallen_city.json` / `.md`: 3 players, 512 tiles, oceanic coast, mountain streams, falls, a lake, a
  delta, a walled ruined city.
- `nile_valley.json` / `.md`: 2 players, 256 tiles, a desert river from beyond the map with its annual
  flood (river oasis).

Build one (it needs wkbai.exe beside the authoring folder, or `--exe`):

    python run_recipe.py examples\nile_valley.json --game-path "<Warrior Kings Battles folder>" --user-path "%APPDATA%\wkbai" --name "My Nile"

`--skip preview` leaves out the in-game shots; `--only check,describe_map` runs only those calls (on a
map already built). Every reply and picture is written to `recipe-out\<name>\`.
