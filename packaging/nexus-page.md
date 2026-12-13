# Nexus Mods page for wkbai 0.9 (draft, not published)

Draft of the mod page for the first public prerelease. Nothing here is uploaded: creating the page
and each upload is the owner's call, on their own Nexus account (see "What only the owner can do" at
the end). Nexus's description editor takes BBCode; the text below is plain enough to paste and
format there.

---

## Game

Nexus Mods has no game page for **Warrior Kings: Battles** (searched 2026-12-13; nexusmods.com
itself could not be opened from here, so check once in the browser). A new game is requested while
uploading: on the upload page's game list choose **"Add new game"**. Nexus's team approves a game
only when a working mod is submitted with it, the game isn't hosted already, and it is a standalone
title; if seven business days pass, Nexus asks for an e-mail to support@nexusmods.com.
(<https://help.nexusmods.com/article/104-how-can-i-add-a-new-game-to-nexus-mods>)

Game details for the request: *Warrior Kings: Battles*, Black Cactus Games, Microids, 2003, real-time
strategy; Steam app 299070.

## Title

**wkbai - Warrior Kings: Battles engine (0.9 prerelease)**

## Category

Utilities / Tools (an engine replacement that starts beside the game, not a data mod).

## Version

0.9.0 (prerelease)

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
- Per-pixel lighting, real shadows (ray-traced on capable GPUs), dynamic global illumination
- A physical sky with volumetric clouds, sunrises, sunsets and a moon with phases
- Day and night, seasons and ten weathers: rain, snow cover, floods, frozen rivers that break
- Water from the original's look up to ocean waves; rivers that flow downhill, waterfalls
- Procedural fire, wind in trees and grass, FSR 3.1 upscaling, TAA, bloom and more

**Gameplay** (lobby options, off by default: with them off the game plays as the original)
- Day and night, seasons, weather, temperature, wind and river currents in the simulation
- Breaking ice, wildfires, lightning

**AI**
- A new "ministry" AI with personalities and difficulty settings, AI navies, moddable Lua AIs,
  and the original Kingmaker AI with its stalls fixed

**Maps and tools**
- 18 Great Britain maps made from real terrain data
- A map editor in the main menu
- Recordings and a replay viewer, statistics, a timeline and a chronicle of each unit's life
- In-game help (F1), rebindable keys, mods with a Mods menu

**Performance**
- 10,000-unit battles, fast path finding, quick start-up with a shader cache

### Requirements

- **Warrior Kings: Battles** (your own copy, e.g. from
  [Steam](https://store.steampowered.com/app/299070/)). wkbai includes none of the game's files.
- **64-bit Windows 10 or 11**.
- A graphics card with **Direct3D 12** (or Vulkan). Ray-traced effects (Ultra) need a ray-tracing
  GPU; the defaults run without one.

### Installing

1. Download `wkbai-0.9.0-prerelease-setup-x64.exe` from the Files tab.
2. Run it. Windows SmartScreen may say *"Windows protected your PC"*, because the installer isn't
   code-signed: choose **More info > Run anyway**.
3. The setup installs for your Windows user only (no administrator rights), by default into
   `%LOCALAPPDATA%\Programs\wkbai`.
4. It finds a Steam install of Warrior Kings: Battles by itself; otherwise choose the game's folder
   (the one with `data.bcp`). wkbai only reads from it.
5. Start **wkbai** from the Start menu. **F10** in a game opens the Options, **F1** the help.

Settings are in `wkconfig.json` in wkbai's folder; saves, mods and caches in `%APPDATA%\wkbai`.

**Uninstalling:** Windows Settings > Apps > wkbai, or *Uninstall wkbai* in the Start menu. Your
settings, saves and mods stay unless you tick *"Also remove my settings, saves and mods"*.

### Known issues

- This is a prerelease: crashes and bugs are likely. A crash writes a report into
  `%APPDATA%\wkbai\crashes`; please attach it.
- The first start takes longer: shaders are compiled and cached, and some maps generate ground
  transitions or the land past the map's edge (cached afterwards).
- Windows only for now; no Linux or macOS build of the game yet.
- The HD building models are not part of this download (they are made in a separate project).
- Matchmaking through Epic Online Services is not included (its SDK is closed); local and Nakama
  matchmaking work.
- Lockstep multiplayer is still in development and not in this build.
- FSR 4 needs AMD's own DLLs, which wkbai cannot ship; FSR 3.1 and FSR 1 are included.
- The installer and the program are not code-signed (see Installing, step 2).

### Reporting bugs

Use the Bugs tab here, or GitHub issues: <https://github.com/TobiWahnKenobi/wkbai/issues>. Please
say what you did, attach the crash report (`%APPDATA%\wkbai\crashes`) and wkbai's version (the
Windows file properties of wkbai.exe say 0.9.0).

### Source code and licence

wkbai is free software under the **GNU General Public License, version 3**. The source of this
release: <https://github.com/TobiWahnKenobi/wkbai/tree/v0.9.0>. The installer carries the licence,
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

**0.9.0 (prerelease)** - the first public build.
- New renderer (Direct3D 12 / Vulkan) with the original's look as its default, and optional modern
  lighting, shadows, global illumination, sky, clouds, water, fire and weather.
- Day and night, seasons, weather, wind and river currents as lobby options.
- The ministry AI, AI navies, Lua AIs; the original AI's stalls fixed.
- Map editor, 18 Great Britain maps, wkbai's own map format.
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

Take them on the release build at 1920x1080, from a skirmish on a map of the original game or the
Britain maps; no debug overlays, the interface visible on at least the first one.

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

No HD-model screenshots unless the HD models ship with this download (they don't in 0.9).

---

## What only the owner can do

These steps need the owner and their account; Claude does none of them.

1. **Sign in** to nexusmods.com yourself (the browser pane is blocked for nexusmods.com by the
   current site permissions; either allow it or use your own browser). Never give Claude the
   password.
2. **Accept Nexus Mods' terms** (and the uploader agreement / file submission guidelines) when Nexus
   asks.
3. **Request the game** "Warrior Kings: Battles" with the first upload ("Add new game"), and wait
   for Nexus's approval.
4. **Create the mod page** and approve each **upload** of the installer: publishing is your call.
5. **Push the tag `v0.9.0`** to GitHub on the exact commit the installer was built from (the
   installer and SOURCE.txt link `.../tree/v0.9.0`), before or together with the upload, so the
   source link works from day one.
6. **Code signing (optional):** without it, Windows SmartScreen warns on the installer
   ("Windows protected your PC", More info > Run anyway), and some antivirus programs may flag the
   unsigned exe. A certificate (OV/EV from a CA, Azure Trusted Signing, or SignPath's free
   programme for open-source projects) must be bought or applied for in your name.
