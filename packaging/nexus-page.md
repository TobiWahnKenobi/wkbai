# Nexus Mods page for wkbai 0.9

The page: <https://www.nexusmods.com/warriorkingsbattles/mods/3> (made by the owner on 2026-12-24).
Its text and settings; every upload is the owner's call (see "What only the owner can do" at the
end), by hand or with `packaging/nexus_upload.py`. Nexus's description editor takes BBCode: `packaging/nexus-description.bbcode` is the long
description below, ready to paste.

---

## Game

Nexus Mods has a game page for **Warrior Kings: Battles**:
<https://www.nexusmods.com/games/warriorkingsbattles> (given by the owner on 2026-12-13; Claude's
browser can't open nexusmods.com). The mod goes there, so no new game has to be requested.

## Title

**wkbai - Warrior Kings: Battles engine (0.9 prerelease)**

## Category

Utilities / Tools (an engine replacement that starts beside the game, not a data mod).

## Version

0.9.3 (prerelease)

## Short description (summary, at most 255 characters)

> An open-source engine for Warrior Kings: Battles: D3D12/Vulkan renderer with modern lighting,
> weather, day and night, a new AI, map editor and more. Needs your own copy of the game. Prerelease.

## Long description

> **PRERELEASE - a test version.** wkbai 0.9 is the first public build. Expect bugs and crashes;
> keep a copy of saves you care about. Bug reports are welcome (see "Reporting bugs").

**wkbai** is a free, open-source engine for *Warrior Kings: Battles*. It is a fork of AdrienTD's
[wkbre2](https://github.com/AdrienTD/wkbre2), the engine reimplementation that reads the original
game's own data and scripts, and has grown far from it. It installs beside your game and reads the
game's files; it never changes them and ships none of them.

With its *Original* settings it looks and plays like the original game. Everything new is a
setting of its own:

**Graphics** (Direct3D 12 or Vulkan)
- Six quality presets (Original, Low, Medium, High, Very high, Ultra): the first start picks one for your graphics card, and a built-in benchmark suggests the best one
- Per-pixel lighting, real shadows (ray-traced on capable GPUs), dynamic global illumination
- A physical sky with volumetric clouds, sunrises, sunsets and a moon with phases
- Day and night, seasons and ten weathers: rain, snow cover, floods, frozen rivers that break
- Water from the original's look up to ocean waves; rivers that flow downhill, waterfalls
- Procedural fire, wind in trees and grass, FSR 3.1 upscaling, TAA, bloom, HDR output and more
- Ambient sound: birds, sea and rivers, rain, wind and thunder

**Gameplay** (lobby options, off by default: with them off the game plays as the original)
- Day and night, seasons, weather, temperature, wind and river currents in the simulation
- Breaking ice, wildfires, lightning

**AI**
- A new "ministry" AI with personalities and difficulty settings, AI navies, moddable Lua AIs,
  and the original Kingmaker AI with its stalls fixed

**Maps and tools**
- Map editor with a terrain generator, campaigns and missions from data files, and a map-authoring kit for AI agents
- Multiplayer over the network: every computer runs the game (lockstep), with joining running games, spectators and recordings
- Recordings and a replay viewer, statistics, a timeline and a chronicle of each unit's life
- In-game help (F1), rebindable keys, mods with a Mods menu
- In English, German and French

**Performance**
- 10,000-unit battles, fast path finding, quick start-up with a shader cache
- An optional frame rate limit (30 to 240) for quieter, cooler play

### Requirements

- **Warrior Kings: Battles** (your own copy, e.g. from
  [Steam](https://store.steampowered.com/app/299070/)). wkbai includes none of the game's files.
- **64-bit Windows 10 or 11**.
- A graphics card with **Direct3D 12** (or Vulkan). Ray-traced effects (Ultra) need a ray-tracing
  GPU; without one, Ultra runs with those effects off. An unknown card starts on Medium.

### Installing

1. Download `wkbai-0.9.3-prerelease-setup-x64.exe` from the Files tab.
2. Run it. Windows SmartScreen may say *"Windows protected your PC"*, because the installer isn't
   code-signed: choose **More info > Run anyway**.
3. The setup installs for your Windows user only (no administrator rights), by default into
   `%LOCALAPPDATA%\Programs\wkbai`.
4. It finds a Steam install of Warrior Kings: Battles by itself; otherwise choose the game's folder
   (the one with `data.bcp`). wkbai only reads from it.
5. Start **wkbai** from the Start menu. **F10** in a game opens the Options, **F1** the help (also in the Start menu, as web pages: **wkbai help**).

Settings are in `wkconfig.json` in wkbai's folder; saves, mods and caches in `%APPDATA%\wkbai`.

**Updating from 0.9.0, 0.9.1 or 0.9.2:** the small `wkbai-0.9.3-prerelease-update-x64.exe` is enough, if you
used the installer before. Your settings, saves and mods stay. The full setup works too.

**Without the installer:** download the zip instead, unpack it to a folder of its own that you can
write to (not the game's folder, not Program Files) and start `wkbai.exe`. Its *START HERE.txt* says
the rest.

**Uninstalling:** Windows Settings > Apps > wkbai, or *Uninstall wkbai* in the Start menu. Your
settings, saves and mods stay unless you tick *"Also remove my settings, saves and mods"*.

### Known issues

- This is a prerelease: crashes and bugs are likely. A crash writes a report into
  `%APPDATA%\wkbai\crashes`; please attach it.
- The first start on some maps takes longer: ground transitions or the land past the map's edge are
  generated once and kept. Most shaders come ready-made; with Vulkan they are compiled on the first start.
- Windows only for now; no Linux or macOS build of the game yet.
- The HD building models are not part of this download; they may come later as a mod of their own.
- Matchmaking through Epic Online Services is not included (its SDK is closed).
- The online game list (Nakama) is **experimental**: it has only been tested with a simulated
  server. Joining a running or loaded game without a direct connection to the host is not tested yet.
- No online game list is set up by default: enter a Nakama server's address under Options > Online.
  Games on your local network are found without one.
- The Great Britain maps shown on GitHub are not part of this download.
- FSR 4 needs AMD's own DLLs, which wkbai cannot ship; FSR 3.1 and FSR 1 are included.
- The installer and the program are not code-signed (see Installing, step 2).

### Reporting bugs

Use the Bugs tab here, or GitHub issues: <https://github.com/TobiWahnKenobi/wkbai/issues>. Please
say what you did, attach the crash report (`%APPDATA%\wkbai\crashes`) and wkbai's version (the
Windows file properties of wkbai.exe say 0.9.3).

### Source code and licence

wkbai is free software under the **GNU General Public License, version 3**. The source of this
release is `wkbai-0.9.3-prerelease-source.zip` in the Files tab, and on
<https://github.com/TobiWahnKenobi/wkbai>. The installer carries the licence,
the third-party notices and every library's licence (`LICENSE`, `THIRD-PARTY-NOTICES.md`,
`licenses\`) and `SOURCE.txt`, which names the exact commit.

wkbai is developed with AI assistance (Claude) and reverse engineering of the original game's
program, which is never shipped.

### Credits

- **AdrienTD** and wkbre2's contributors: the engine wkbai is built on.
- The libraries wkbai uses: Diligent Engine, SDL, OpenAL Soft, Dear ImGui, AMD FidelityFX, Lua,
  sol2 and others (all in `THIRD-PARTY-NOTICES.md`).
- The installer is made with NSIS.

### Not affiliated

> wkbai is an independent fan project. It is in no way affiliated with, endorsed by or connected
> to Black Cactus, the makers, publishers or rights holders of Warrior Kings and Warrior Kings:
> Battles, nor to wkbre2 or its author AdrienTD. Warrior Kings is a trademark of its owners.

## Changelog (Nexus "Changelogs" field)

**0.9.3 (prerelease)** - German and French, arrows that hit again, new weather and clouds.

Fixed:
- Arrows, bullets and balls hit units again. In 0.9.2 nearly all units' hit boxes were about 3.4
  times too small, so most shots flew through. Shots pass through your own and allied units, as in
  the original.
- Archers that step back from a near enemy keep shooting. The same fault cancelled other orders too:
  wall repair without wood, garrisoning a full building, scaling a wall with a siege tower.
- Saves keep who shelters from cold and heat, the farmers indoors, and the time of day and year.
  Older saves still load.
- No flood water shows through dry ground beside streams, and rivers keep an unbroken trickle in a
  dry spell.
- On maps made with the map generator or the map tools, units no longer crawl where the ground blends
  from one kind to another, and buildings can stand there, unless there is rock in the blend.
- A mod whose mouse pointer picture is missing no longer stops the start.

New:
- German and French: menus, game texts, map editor, help and chronicle. Choose the language at the
  first start or in the Options. No person has checked these translations yet, so please report
  mistakes.
- Start paused: a switch for every single-player game, so you can look around first.
- Kinds of fog, a lobby option for games with seasons (off by default): mist to dense fog, morning fog
  in valleys, sea fog on coasts, cloud on hilltops. Each shortens sight where it lies, for the AI too.
- The ministry AI builds up to ten farms after its first Barracks. It won 173 of 288 test games with
  this, and 136 before. It also no longer chases a target that has vanished.
- A small update installer for those who have wkbai already. It keeps settings, saves and mods.
- Only in the download from GitHub: wkbai can look for a new version once a day. It asks before it
  ever does, and it never downloads or installs anything by itself.

Graphics:
- New graphics presets. Ultra shows the whole map, with only the weather's haze. Saved Ultra settings
  are changed once, with a note.
- Clouds: uneven cover with banks and gaps, deeper billows, veils ahead of rain, two levels of low
  cloud (an option, on from Very high), clouds seen from above, and a gold rim beside the low sun.
  Dusk and dawn light them from the sun itself. They also cost less to draw: "Faster cloud drawing"
  is on by default.
- Fog at dawn and dusk is grey-blue, with an orange glow around a low sun.
- Linear lighting is always on, so the settings "HDR pipeline" and "Linear lighting" are gone. Steep
  rocky hills look slightly lighter.
- Maps without forest need less processor time at low settings.

For mods:
- glTF models may have 65,535 vertices per material, instead of per model.
- DDS and KTX2 textures stay compressed in memory, which saves a lot of it with HD models. A
  terrain or menu texture in these formats that is changed while the game runs shows after a restart.

Please note:
- Everyone in an online game needs the same version: please update together. 0.9.3 does not play
  with 0.9.2.
- Recordings from 0.9.2 or earlier may play differently.
- HDR output has not been tested on an HDR screen.

**0.9.2 (prerelease)** - fixes for online games, and for a crash.
- Players whose "Improved mixed formations" option differed could go out of sync in the same game.
  Now the host's choice counts for everyone, and a saved game keeps the choice it was played with.
- Joining, rejoining or loading a running game with ice, tides or currents switched on could go out
  of sync.
- River currents no longer slow units, or send them on detours, where the river is frozen over.
- Online game list (Nakama): the game signs in again after a lost connection or when the server starts
  later, large data such as the host's map now gets through the relay, and quitting no longer waits for
  a server that doesn't answer.
- A save or mod script that names something the game doesn't know no longer crashes the game; the
  unknown entry is left out.
- Everyone in an online game needs the same version: please update together. 0.9.2 does not play
  with 0.9.1.
- Your 0.9.1 saves keep working. Long recordings of 0.9.1 games may play differently.
- Still on 0.9.1? Set "Improved mixed formations" (Options > Controls > Mouse) the same on every
  computer. With ice, tides or currents on, let everyone join before the start, and let nobody rejoin
  the running game: if someone drops out, save, and start again together from that save.

**0.9.1 (prerelease)** - two fixes.
- With ray tracing (Ultra), selecting or hovering over a unit or building no longer switches off
  the shadows and slows the game down to a few frames a second.
- The selected unit's portrait is no longer a white shape.

**0.9.0 (prerelease)** - the first public build.
- New renderer (Direct3D 12 / Vulkan) with the original's look as its default, and optional modern
  lighting, shadows, global illumination, sky, clouds, water, fire and weather.
- Day and night, seasons, weather, wind and river currents as lobby options.
- The ministry AI, AI navies, Lua AIs; the original AI's stalls fixed.
- Map editor, campaigns and missions from data files, wkbai's own map format.
- Lockstep multiplayer, spectators, joining running games.
- Graphics presets with a benchmark, HDR, ambient sound.
- Replays, statistics, timeline, chronicle, in-game help, rebindable keys, mods menu.
- Large battles and path finding much faster.

## Nexus page settings to choose

- **Permissions:** the GPL-3.0 sets them: others may share, change and re-upload wkbai under the
  GPL with its source. On Nexus: allow uploads/modifications/conversions "with credit", and link the
  licence (Nexus's permission fields cannot replace the GPL; say "GPL-3.0, see LICENSE" in the
  permissions notes).
- **Donation points:** the owner's choice.
- **Requirements tab:** "Warrior Kings: Battles (Steam)" as an off-site requirement.
- **Adult content:** none. Blood: the game shows some.

## Screenshots to take (not committed: they show the game's art)

Take them on the release build at 1920x1080, from a skirmish on a map of the original game; no debug overlays, the interface visible on at least the first one.

1. **Main image:** a walled town from the usual RTS camera with the interface (like the README's
   `town-rts`).
2. Original vs. enhanced: the same view with the *Original* preset and with *High*.
3. Sunset over the sea under the physical sky, volumetric clouds.
4. A town at night: lit windows, fires, the moon.
5. Winter: snow on the ground and roofs, a frozen river.
6. A thunderstorm with rain.
7. A large battle (hundreds of units) from a low camera.
8. Artillery breaking ice, units in the water.
9. The map editor with a map open.
10. The Options screen (Graphics page) and the in-game help (F1).
11. Extend map: the land past the map's edge to the horizon.

Original buildings only: no HD models in any shot (they are not part of this download; an HD mod
would get its own page). The README's gallery shows HD models, so don't reuse it.

---

## What only the owner can do

These steps need the owner and their account; Claude does none of them.

1. **Sign in** to nexusmods.com yourself, in your own browser (Claude's browser pane can't open
   nexusmods.com: a fixed block that the site permissions don't override). Never give Claude the
   password.
2. **Accept Nexus Mods' terms** (and the uploader agreement / file submission guidelines) when Nexus
   asks.
3. **Choose the game** Warrior Kings: Battles (<https://www.nexusmods.com/games/warriorkingsbattles>) on the upload page.
4. **Create the mod page** and approve each **upload** of the installer: publishing is your call.
5. **Upload the source zip too** (`wkbai-0.9.3-prerelease-source.zip`, as a Miscellaneous file): the
   GPL asks for the source beside the program. No GitHub release or tag is needed; the installer and
   SOURCE.txt also link the exact commit, which works once that commit is pushed.
   **From 0.9.3 on, upload each file as a new version of the one that is there** (the script's
   `--updates`: 11 the installer, 12 the zip, 13 the source), not as a file of its own: the page then
   shows one of each, and the new installer takes over as the primary download.
6. **Code signing (optional):** without it, Windows SmartScreen warns on the installer
   ("Windows protected your PC", More info > Run anyway), and some antivirus programs may flag the
   unsigned exe. A certificate (OV/EV from a CA, Azure Trusted Signing, or SignPath's free
   programme for open-source projects) must be bought or applied for in your name.
