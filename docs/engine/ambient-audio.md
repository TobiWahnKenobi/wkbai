# Ambient audio — concept

Status (branch claude/ambient-audio): phases 1-4 built, phase 5 built with our own synthesised sounds (wave crashes, crickets, insects, sand hiss); CC0 recordings (Freesound, credited in Sounds/Ambient/CREDITS.md, cut by tools/sounds/cut_recordings.py) give gulls at sea shores, skylarks over spring fields, a wolf howling far off at night, frogs at marshes and still water from dusk, a tawny owl in the woods at night, a woodpecker drumming in the woods by day, cicadas in the summer's heat, ducks on lakes, marshes and slow rivers by day, the rapids' tumbling water (the strongest keep the original's ambient_river_3), the waterfalls (by size: a Swedish fall in flood, Mesa Falls' roar, two smaller falls, the pools' splashing; in place of the synthesised roar and splash), the surf and four wave crashes (Baltic waves), big wildfire fronts roaring (a house fire's roar), thunder by distance (near strikes, rolling peals with the original's, far rumbles; our synthesised rumble under them for the sub-bass), the rain (light: dripping through trees; heavy: a Kauai downpour, a long heavy rain; the hard surfaces' splats and ringing filtered out), a stormy beach's roar in a gale, for each shore and weather several loops a bed cross-fades between (calm sea, lake, sand bar, the water's edge, rough surf; matched in loudness to the original's lapping and waves), sheep round settlements and a fire's crackles; cows and dogs still wait for CC0 files. Phase 6 (models) is the concept. Every sound placed in the world is muffled by the terrain between it and the listener (§4b).
Scope: what the world sounds like around the camera. It covers water, weather, fire, landscapes and animals, and leaves room for the decorative models (gulls, flocks, spray) that come later.

## 1. Ground rules

- **Client only.** Ambient audio reads the simulation's state (environment updates, wind, fires, regions) and never writes to it. So it is not simulation code: `std::` math and any RNG are fine, and none of it goes into `SIM_FILES`. It must not feed anything back into orders or the AI.
- **Sources.** Sounds from the original Warrior Kings Battles data (`data.bcp`) can be used freely. Every new sound must be CC0, or made by us. A CC0 recording can also replace an original sound (e.g. wind, waves) where it sounds better. CC0 needs no credit, but we give it anyway: every new file gets an entry in `redata/Warrior Kings Game Set/Sounds/Ambient/CREDITS.md` (file, source URL, author, licence, edits). "Royalty-free" packs (Sonniss GDC bundles, BBC Sound Effects, Zapsplat and the like) are **not** CC0 and are not used.
- **Multi-platform.** OpenAL Soft is already the backend on every platform. Any new decoder (OGG) must come from vcpkg and build on Windows, Linux and macOS.

## 2. What exists today

| Piece | Where | Use for ambience |
|---|---|---|
| OpenAL player, 64 one-shot sources, 8 loop slots (6 used by waterfalls, 2 by script loops) | `SoundPlayer.cpp/.h` | base; too few loop slots |
| Listener = camera position and direction | `client.cpp:218` | beds must sample the **ground point the camera looks at**, not the camera position (the RTS camera sits high up) |
| Waterfall loops, flow-scaled | `EnvironmentView.cpp:1109` `UpdateWaterfallSounds` (phase 1: moved into `AmbientAudio.cpp`) | model for rapids |
| `SlopedRapids()` 0..1 white water per tile | `gfx/DiligentWaterfalls.h:39` | rapids spots |
| Weather `EnvWeather`, rain, snow, fog, `lightningCount`/`lightningPos` | `Environment.h:135-159`, `EnvironmentView.cpp:369` | rain, thunder, muffling |
| Wind dir/speed/gust, per-tile `g_windShelter` | `Wind.h:77-134` | wind bed, forest shelter |
| Climate class (10 classes) | `Climate.h:22` | wind/animal palette |
| Waves per sea region `hs[0..7]`, lakes `hs[8]`; `WaveWaters` tile kind | `WindWaves.h:50-82` | surf strength, lake vs sea |
| `seaTiles`, `coastTiles`, `BuildCoastDistance`, tides | `terrain.h:186`, `Environment.h:190`, `Tide.h` | coast cells, shore direction |
| Wildfires → "Burning Object" with the game set's flame sound | `ServerEnvironment.h:393` | fire is already audible per patch; needs aggregation |
| Map regions: Plains, Meadows, Forest, Hills, Mountains, Marsh, Desert, Shore, Water, Sea at 40 m cells | `interface/MapRegions.h:30`, client `chronicle.regions` | landscape beds (needs the extensions in §5) |
| Day/night, season, year fraction | `EnvironmentView` (`sun.daylight`, `season`) | dawn chorus, night insects, winter quiet |
| Volumes: music and effects only | `gfx/RenderSettings.h:288` | add an ambience slider |

Not there: wind, rain, sea/shore or thunder audio, landscape beds, gulls.

## 3. Original WKB sounds we can reuse

Found in `data.bcp` (`Sounds\Background Sounds\` and others):

| Use | Files |
|---|---|
| Wind | `ambient_wind_low_1..3`, `ambient_wind_med_1_1/1_2/2_1/2_2`, `ambient_wind_high_1_1/1_2`, `ambient_wind_general_1/2`, `ambient_wind_howling_1`, `ambient_wind_spooky_1..5`, `wind_low_1_5` |
| Thunder | `ambient_thunder_1/2/3/9` |
| Sea / lake | `ambient_waves_1`, `ambient_gentle_lapping_water` |
| Rivers, rapids | `ambient_river_1..3`, `ambient_stream_2` (river_1 and stream_2 are already used by the waterfalls) |
| Birds, forest, fields | `ambient_background_birds_1..4`, `ambient_bird_1/2/3/5/8/9/12/20`, `ambient_country_1` |
| Ravens, mountains | `crow_1..10` |
| Fire | `burn`, `burn_big_1..10` |
| Settlements (check first whether the game set already plays these from buildings) | `ambient_village`, `ambient_forge_1`, `ambient_sawmill`, `ambient_dock_2`, `ambient_church_1/2`, `ambient_cathedral_chant_1`, `ambient_temple_1`, `ambient_henge`, `ambient_alchemist` |

That covers wind, thunder, rivers, birds, crows and fire with no new recordings. The gaps are listed in §7. Where a CC0 sample is clearly better (longer, cleaner loops, stereo), it takes the original's place. The original stays as the fallback.

## 4. Architecture

New client module `interface/AmbientAudio.{h,cpp}`, updated from the client frame next to `UpdateWaterfallSounds` and taking it over. It has four kinds of voices:

1. **Point emitters**: positioned looping sources at a place: waterfalls, rapids, fire fronts, later gull colonies. There is a candidate list, and the N loudest within range get a voice (like the waterfalls today).
2. **Area beds**: one looping layer per soundscape (forest, fields, sea coast, lake shore, marsh, mountain wind ...). The gain comes from how much of that soundscape lies around the focus point. The source sits at the weighted centre of those cells, so a coast on the left is heard on the left.
3. **Global beds**: wind and rain. Non-positional (stereo, relative to the listener), driven by weather and modified locally (shelter, altitude).
4. **One-shot scheduler**: random calls such as a bird, gull, raven, owl, a distant thunder roll or a wave crash. Each soundscape has a rate per minute and a list of sounds. Each call plays at a random point in a matching cell near the focus point through `playSound3D`.

### Focus point and hearing radius
- The focus point is where the view ray meets the terrain (the camera's ground target). The radius is about 120 m when close and about 300 m when zoomed out.
- Zoom changes the mix: zoomed in gives detail (birds, lapping water, crackle), zoomed out gives broad beds (wind, surf rumble) and fewer one-shots.
- Cells are sampled every 0.2 s (5 Hz), not every frame. Gains follow their targets with 1–3 s smoothing, so panning the camera crossfades softly.

### Mixing
- A new **Ambience** volume in the options, next to Music and Effects. All ambient voices go through it.
- **Ducking:** when combat one-shots are loud (many sources busy near the listener), ambience drops by up to -6 dB and recovers over 2 s.
- **Muffling:** an EFX low-pass on the beds for distance, heavy snow, fog and blizzard. EFX is already initialised for reverb.
- **Voice budget:** see §4a. 32 loop slots, 128 one-shot sources, ambient one-shots capped at 12 and stolen first.

### 4a. Channels, hardware audio, 3D sound

**Channel counts are our own constants, not a hardware limit.**
- `MAX_SOURCES = 64` and `MAX_LOOPS = 8` (`SoundPlayer.cpp:38`, `SoundPlayer.h:40`).
- OpenAL Soft 1.25.2 (our vcpkg overlay) gives 256 sources by default. We use 73 (64 + music + 8 loops).
- It mixes in software. A hundred or more playing voices cost a few percent of one CPU core.
- Plan:
  - 128 one-shot sources.
  - 32 loop slots: 8 waterfall/rapids, 4 script, 6 point emitters (fire fronts, gulls, settlements), 10 area beds, 2 wind, 2 rain.
  - Ask for it explicitly at context creation with `ALC_MONO_SOURCES = 224` and `ALC_STEREO_SOURCES = 16` (stereo beds and music), instead of `alcCreateContext(device, nullptr)`.
  - Priority when the pool is full: unit voices and combat first, then ambient one-shots. Ambient loops never steal from the pool, because they have their own slots.
  - **Built in phase 1:**
    - 128 sources for the game's own sounds.
    - 4 loop slots for scripts (PLAY_LOOPED_SOUND).
    - The ambience's own voices: 24 loop slots (10 wind, 8 waterfalls: 4 falls × roar and splash) and 12 one-shot voices.
    - The ambience's gains may go above 1 (up to 12 in all, the thunder); it is 1.6× louder at 100 % than its voices' gains, and OpenAL Soft's output limiter is on so that loud thunder squashes instead of clipping.
    - The context asks for 240 mono and 16 stereo sources. The game logs `Sound: 240 mono and 16 stereo sources` at start.

**Hardware audio.**
- Hardware 3D mixing (DirectSound3D/EAX on sound cards) was removed from Windows with Vista and never existed in that form on Linux or macOS. Every current engine mixes on the CPU, as OpenAL Soft does.
- What "hardware" still means today is the **output format**. OpenAL Soft already outputs real 5.1 / 7.1 surround when the system is set to it, with no work on our side.
- Recent OpenAL Soft versions can also hand the mix to **Windows Spatial Audio** (Windows Sonic / Dolby Atmos for headphones) through its WASAPI backend. To verify on 1.25.2: it is a config option, so we would add it to the sound options and leave it off by default.
- AMD TrueAudio Next (GPU convolution) is effectively abandoned and Windows-only, so it is not worth it.

**Our 3D sound today.** It came in with `9430a6d` *Sound options: headphone 3D sound (HRTF) and reverb*.
- Positional OpenAL sources with distance rolloff.
- The **Headphone 3D sound (HRTF)** option (`soundHRTF`, `ALC_SOFT_HRTF`).
- An EFX open-plain **reverb** (`soundReverb`).
- Both are off by default.
- Ambience builds on it:
  - With HRTF, the positioned beds (coast on the left, forest behind) are clearly located on headphones.
  - The EFX setup is where the low-pass filters (distance, snow, fog) and per-soundscape reverb come from: forest denser, mountains with a long echo tail, open plain dry.

**Later, optional: Steam Audio** (Apache 2.0, Windows, Linux and macOS). It adds occlusion (sound behind a hill or a castle wall is muffled), terrain reflections and better HRTF. It plugs in as an effect between our sources and OpenAL. It is a separate project after the ambience works; nothing here depends on it.

### 4b. Sounds behind the ground (built)

`SoundPlayer::setBlocking`: every source placed in the world (the units', the buildings', the scripts' loops, the ambience's voices) remembers where it plays and its own gain and low-pass; the blocking scales them: gain × (1 − 0.8 b), low-pass × (1 − 0.85 b), b = `TerrainBlocking(terrain, source, listener)`: the line between them sampled every 4 m (at most 64 samples, the 4 m at either end skipped), by how deep it passes under the ground at its deepest, 0.5 m (a ridge only shades it) to 25 m (fully blocked). Worked out when a sound starts (no fading in from clear) and for 24 playing sources a frame in turn (loops first), eased over 0.3 s. Voices placed only in a direction round the listener (the wind: `AmbientVoice::blockable = false`) and the interface's sounds are never blocked. No library: Steam Audio has no OpenAL path and Embree only pays for meshes; a heightfield's line check costs microseconds.

### Engine work
- Stereo WAV loading (`AL_FORMAT_STEREO16`) for non-positional beds. Today everything is uploaded mono.
- Optional OGG (libvorbis or stb_vorbis via vcpkg), so long loops stay small. WAV is fine to start.
- Loop-slot API with a per-voice low-pass filter and the relative flag (`AL_SOURCE_RELATIVE`) for global beds.
- Seamless loops: crossfade between two variants (e.g. `ambient_wind_med_1_1` ↔ `_1_2`) every 20–40 s, so the loop doesn't become obvious.

## 5. Map data extensions (regions)

`MapRegions` is the right base, but audio needs more than the timeline keeps. Add an `AmbientMap` (client, built at map load and cached next to `saved\Regions\<map>.json`) with one record per 40 m cell:

| Field | From | Why |
|---|---|---|
| kind weights (share of tiles per kind, not just the winner) | per-tile `KindOfTerrain`, which `MapRegions` currently discards | mixed cells sound mixed |
| **Shore split:** `SeaCoast`, `LakeShore`, `RiverBank` | `coastTiles` + `WaveWaters` kind (1 = lake/river, 2+r = sea region r) + river flow | sea surf vs lake lapping vs river murmur |
| sea region index | `WaveWaters` | picks `hs[r]` |
| shore normal (direction towards open water) | gradient of `BuildCoastDistance` | wind-driven surf: onshore vs offshore |
| forest density 0..1 | tree count per cell | rustle strength, bird density |
| height, slope | terrain | mountain wind, ravens |
| burnt 0..1 (runtime) | burnt trees (`client.h:184`) / wildfire history | silent, ash-wind cells after a fire |
| rapids / waterfall spots | `SlopedRapids`, `g_waterfallSoundSpots` | point emitters |

These new kinds can also go back into the timeline's regions later (e.g. "the battle at the sea coast" vs "at the lake shore").

## 6. Soundscapes in detail

### Water
- **Waterfalls (built in phase 1):** the original's `ambient_river_1` and `ambient_stream_2` were too thin (river_1 is 1–4 kHz babble at −35 dBFS; stream_2 is the same recording as the gentle lapping water, so falls sounded like a shore). Now two of our own loops (`tools/sounds/make_ambient_sounds.py`): `waterfall_roar` (deep, dense, churning noise, 30 Hz–5 kHz) and `waterfall_light` (bright splashing with drops). Power = strength (≤ 4, cascades × 0.45) × `WaterfallFlow` (drought 0.1 .. flood 2); the roar takes over from the splash between power 0.3 and 1.3; loudness 0.45 + 0.75 √power (at most 2), the roar 1.4 × that, the splash 1.1 ×; **blocked by the terrain** (`TerrainBlocking`): the line from the fall to the listener sampled every 4 m (at most 160 samples), by how deep it passes under the ground at its deepest, 0.5 m (a ridge only shades it) to 25 m (fully blocked): gain × (1 − 0.8 blocked), low-pass 1 − 0.85 blocked, eased over 0.4 s, so a fall behind a mountain is quiet and dull while one in sight may be loud; placed at the fall's foot (the strongest foot of a merged group), stepped out from the cliff until the ground is no higher than the pool, 1.5 m above ground or water; heard to a reference distance of 12 + 28 √power m. The 4 loudest falls keep their slots while heard, fading in and out. Silent when frozen.
- **Hearing point (built, after play-testing):** surveying round the focus made beds cut in and out as the camera turned (the focus swings round a wide circle; a shore behind dropped out of the survey at once). The survey is now round `g_hearAt`: the ground under the camera leaning a third of the way to the focus (at most 120 m). Each bed's voice glides to its samples' middle (1.2 s, `GlideBeds`), and a bed no longer found keeps its last place as it fades. With 3D Sound, `SoundPlayer` makes world sounds behind the listener quieter and duller (`behind()`: up to −3 dB and the highs × 0.45 right behind, less within 15 m), so turning away fades a sound. Test `test_turning`. Each switch's group has its own volume (`<key>Volume`, 0..2), applied by loop slot (`SlotGroup`) and by one-shot file; the Ambience volume defaults to 25 %.
- **Thunder's clap, the bolt, a gale (built, after play-testing 2026-12-21):** the recordings' claps came 0.2 to 6 s after their start, so the clap was heard well after the strike. `SoundPlayer::soundOnset` finds each sound's first loud moment when it loads (10 ms steps: the first within 10 dB of its loudest, back to where it rose); a strike's recording and its low rumble start that much earlier, or, when the strike is closer than the lead-in is long, that far into the file (`AmbientVoice::offset`, `AL_SEC_OFFSET`), so the clap lands when the sound arrives (3 s a kilometre). Distant grumbles without a strike keep their lead-in. The drawn bolt starts in the storm's cloud base (170, absolute), its path by midpoint displacement, drawn as ribbons facing the camera (each joint's sides shared by both steps: no gaps or overlaps at the kinks) with a shader of its own (`BeginBolt`, `PS_Bolt`): the light added to the scene, unfogged, its falloff worked out per pixel: a white core in a steep blue-white sheath, and a wide faint blue glow along the smoothed path (along the kinks it folded over itself in bright bars). With the HDR pipeline the core is 8 times white, so the bloom and an HDR screen carry it; without it white is the most. Never thinner than about two pixels, and its top fades in out of the cloud. A strike beyond the camera's far plane (350 by default) was cut away, thunder without a bolt: it is drawn nearer and as much smaller, just inside the plane. The fog of war's darkening, laid over the finished picture, leaves what is near white alone during a flash (`Heat.z` in DiligentPostProcess.cpp): the bolt was grey before unseen ground. Both sides are drawn (the back-face culling took half of the first ribbon). About three in four fork: branches down and out from the channel, fainter, some forking again, all from the strike's seed. The cloud's own light at a strike (`cloudFlash`) sits 30 above the base where the bolt comes out, so the base glows round it; from there the light's channel rises through half of a thunderhead's tower (`MarchClouds`), and reaches each point through the cloud between (two extra samples, only while a flash is lit), so the billows before it stand out dark against the glow; the clouds' highlight limit (0.82) rises where the flash lights them, or a night's strike left them a middle grey (`WKBAI_STORM_LIFE=1,2` stands the towers for screenshots); at a fifth of the shader's full strength by day, not quite half at night, as more turned the clouds white and hid the bolt. The scene's exposure rises much at night and only a little by day. `WKB_TEST_LIGHTNING=seed,distance,flash` holds a bolt for screenshots. The wind gains about 5 dB at 20 m/s (7 dB at 25: `gale`), and a wood's shelter counts for half in a gale. Test `test_fire_and_strike` checks the clap's timing.
- **Built (phases 2-5):** a 13 × 13 grid of samples over the hearing radius (120 m close .. 300 m zoomed out) round the hearing point (first the focus; see above), five times a second, each sample's kind from the map's regions (the chronicle's; it is worked out only while its panel is drawn, so the ambience keeps its own copy: the host's regions, else built once after 5 game seconds) and its tile's water (sea: the regions' Sea or the water design's sea; rivers: sloped or designed river tiles; frozen: silent). Each bed one voice (a cross-fading pair) at its samples' middle (refDist 0.45 r, rolloff 0.6), so beds are placed and blocked like any sound. Shores are water samples beside land ones; `landward` from the sea's shore samples to their land neighbours decides onshore wind. Sea state `WindSeaState(wind, OFFSHORE_FETCH)` × (0.4 + 0.6 onshore), +10 % on a flood tide; lapping fades out between 0.3 and 1 m, the original's `ambient_waves_1` between 0.15 and 0.8 m, our `surf_heavy` from 1 to 2.5 m with `wave_crash_1..4` one a wave period (at least 4 s). Lakes by `WindSeaState(wind, LAKE_EDGE_FETCH)`, lapping only. Rapids: sloped tiles with `SlopedRapids` ≥ 0.3, merged within 30 m, 4 voices, `ambient_river_2/3` by strength × flow.
- **Rapids (concept):** cluster tiles with `SlopedRapids > 0.3` into spots (merge within 30 m), with strength = sum of white water × flow. Same voice selection as waterfalls (shared 6-voice pool, loudest first). Sounds: `ambient_river_2/3` for big rapids, `ambient_stream_2` for small ones. Pitch and gain follow seasonal flow. Silent when frozen.
- **Calm rivers:** `RiverBank` bed, `ambient_river_1` quietly, gain by flow.
- **Sea coast:** `SeaCoast` bed. Strength `s = hs[r] × (0.4 + 0.6 × max(0, dot(wind, −shoreNormal)))`, so an onshore wind brings full surf and an offshore wind leaves calm water at the beach.
  - s small: `ambient_gentle_lapping_water`.
  - s medium: `ambient_waves_1`.
  - s large: heavy surf loop (new) plus wave-crash one-shots, timed by the wave period from `WindWaves` (crash every T_p seconds with jitter).
  - Tide: a rising tide adds a little gain.
  - Zoomed out, the sea coast becomes a low surf rumble bed.
- **Lake shore:** `LakeShore` bed from `hs[8]`. Lapping only, shorter range, never surf. Ice cover means silence, with an optional rare ice creak (new).
- **Open water under the camera** (camera over the sea): a low, wide swell bed; gain by `hs`.

### Weather
- **Wind:** a global bed with three tiers crossfaded by `g_wind.speed`: low → `ambient_wind_low_*`, med → `ambient_wind_med_*`, high → `ambient_wind_high_*`, gale/storm → plus `ambient_wind_howling_1`. Gusts (`WindGust`) modulate gain ±30% with 2–6 s swells. Local modifiers:
  - Shelter (`g_windShelter`) and forest cut wind gain and add **leaf rustle** (new), scaled by wind × forest density. In autumn and winter, leafless trees give less rustle and more whistle.
  - Mountains and high camera: +wind, more howling.
  - Climate:
    - desert, steppe: dry, with sand hiss in strong wind (new);
    - subarctic, continental winter: howling and `spooky` variants in blizzards;
    - oceanic: steady and gusty;
    - rainforest, monsoon: calm wind, more rain and insects;
    - mediterranean: light, with cicadas by day in summer (new).
- **Rain** (new, the game has none): light/heavy loops by `rain` and `HEAVY_RAIN`. A variant on leaves in forest cells, and a variant on water when over water. It suppresses birds and insects.
- **Thunder (built in phase 1):** hooked where `EnvironmentView` sees a new `lightningCount`. Distance d = |lightningPos − camera|, delay = d / 343 m/s. The original's thunder files each hold two or three peals with silence between, and have nothing below 80 Hz or above 1 kHz (no crack, no low end), so a strike plays three layers:
  - **crack** (our `thunder_crack_1..3`: a ragged tearing crash of 3–4 return strokes, a boom swelling over 0.25 s, a falling sub tone; not one sharp snap, which sounds like a whip), up to 1.8 km, gain 2.6 × 1/(1 + d/800);
  - **peal**, one cut out of the original's files (`file.wav#from-to`, seconds): the sudden one near (< 700 m), else a swelling or rolling one; gain 4.5 × 1/(1 + d/800), at least 0.3;
  - **low rumble** (our `thunder_low_1..3`, 30–120 Hz), gain 2.8 × 1/(1 + d/3000): it carries furthest, so far thunder is mostly rumble.
  - Low-pass 1 − d/4500 (at least 0.1) on the crack and peal. During `THUNDERSTORM`, distant rumbles also come every 20–60 s without a visible strike.
  - **The strike's look** (2026-12-22, `EnvironmentView.cpp`): one to three return strokes from the strike's seed (`StrikeLight`), the first at the strike's time, so the clap still falls on it. The bolt is drawn by its own shader (`PS_Bolt`), the storm cloud lit from inside (`CloudFlash`), and the strike lights the land, the haze and the water, far more at night.
  - **Flashes inside the clouds**, without a bolt, every 3–11 s in a thunderstorm (the look only: `cloudGlow`, no strike in the simulation). About a third have a rumble without a clap, as late as their distance says (`AmbientCloudThunder`); the storm's own next distant rumble then waits 30–60 s.
  - Test hook: `WKB_TEST_LIGHTNING="seed,distance,flash,inside"` holds a bolt (inside 1: a flash in the cloud) before the camera; `WKBAI_STORM_LIFE=1,2` holds the storm's towers full grown.
- **Snow / blizzard:** snowfall muffles everything (low-pass, −3 dB). A blizzard is howling wind plus `spooky` variants. Snow cover silences insects and most birds.
- **Fog:** slight low-pass and fewer one-shots. Fog horn style sounds don't fit the period.

### Fire
- Each wildfire patch already spawns a Burning Object with its own sound. With many patches this floods the 64-source pool and sounds like many small fires instead of one front.
- **Built:** the client's "Burning Object" / "Big Burning Object" containers (the wildfires' patches; their own "Burning" sound tag is never played) clustered within 40 m into fronts, the 3 loudest each a `burn_big_*` loop (gain by patches), `burn.wav` crackles at random patches.
- Plan: cluster nearby `Wildfire` patches (client side, from the Burning Objects) into **fire fronts**. Each front gets one looping `burn_big_*` voice at its centroid, with gain from patch count, plus random crackle/pop one-shots (`burn`, new crackles). The Burning Objects' own sound is limited to the nearest 2–3.
- Burnt cells afterwards: no birds or insects for a while, just wind. Optionally, single crows.

### Landscapes (area beds + one-shots), by daylight and season
| Soundscape | Day | Dusk/night | Season notes |
|---|---|---|---|
| Forest | `ambient_background_birds_*` bed, `ambient_bird_*` one-shots, woodpecker (new) | owls, crickets (new), occasional wolf in subarctic/continental (new) | spring dawn chorus loudest; winter few birds |
| Fields, Meadows, Plains | `ambient_country_1`, skylark (new), insects in summer (new) | crickets (new) | winter: wind only |
| Hills | mix of fields and mountains | crickets | |
| Mountains | stronger wind, ravens `crow_*` one-shots, eagle/buzzard cry (new), distant rock trickle (optional) | wind, owl rare | |
| Marsh | frogs (new), insects, reed rustle (new) | frogs louder | silent when frozen |
| Desert | wind and sand hiss, rare bird | insects (new) | heatwave: cicadas in mediterranean/steppe |
| Sea coast | **seagull** bed and one-shots (new), waves | waves only | gulls fewer in storms |
| Lake shore | lapping, ducks/coots (new), reed rustle | frogs | |

- **Built (landscapes):** the forest's `ambient_background_birds_*` by day (a dawn chorus round sunrise, by season: spring 1, summer 0.8, autumn 0.5, winter 0.15) with `ambient_bird_*` calls; the fields' `ambient_country_1` spring to autumn; our `insects_summer` on warm days (14-22 °C), `cicadas` in the heat (25-31 °C or a heatwave, louder in hot climates), `crickets` on mild nights (9-16 °C, not winter); `crow_*` over mountains by day; our `sand_hiss` over deserts in a strong wind (with the Wind switch). All of it quiet in rain (−85 %) and on snow, and scared off by a fight near the focus (the chronicle's battles, sieges and raids: to 15 % in 3 s, back over 30 s); fewer one-shots zoomed out. Rain at the listener: our `rain_light` / `rain_heavy` (stereo).
- **Built (buildings):** the game set's scripts give buildings and the ambient sound markers an `On_Idle` sound tag, but the game set never declares that tag (its `MAP_SOUND_TAG` lines come to nothing, so the original most likely never played them; `Wild Animals.cpp`'s sea bird points at missing files too). The same files by the blueprint's name instead (`IDLE_BY_NAME`; a game set that declares `On_Idle` has its own used first): forge, sawmill, dock, church, scriptorium, cathedral, monastery and chapter chant, temple, henge, alchemist, village; the markers' birds, river, country, dock, fire, lapping water. The 9 loudest within reach (12 × refDist), at 35 % by night. The settlement bed (`ambient_village`) where 2-10+ buildings stand round the focus and none of their own sounds is heard within 90 m of their middle; by day, busiest in summer, quiet in winter and rain, none in a fight; `peasant_chopwood_*` now and then (most in winter), `church_bell_1` half an hour before sunset where a church, cathedral, monastery or chapter stands.
- **Settlements:** a bed around building clusters. Clusters are found from the buildings near the focus point (count weighted by size), from any player, including neutral villages.
  - It plays **only when nothing else already plays a settlement sound there**: not when the buildings' own game-set sounds (`ambient_forge_1`, `ambient_sawmill`, ...) are audible, and not when a script runs `PLAY_LOOPED_SOUND`. It fills the silence; it never layers on top.
  - Day: `ambient_village`, with occasional forge, sawmill, dock or church one-shots, but only when such a building is in the cluster.
  - Dusk: quieter village, church bell or chant at a monastery or church.
  - Night: almost silent; a dog bark or a door now and then (new CC0).
  - Season:
    - Summer: busiest, open windows, with insects mixed in.
    - Autumn: harvest (carts, threshing, new CC0).
    - Winter: muffled, fewer people, more wood chopping.
    - Spring: livestock (sheep, cows, new CC0).
  - Battle quieting applies too: during an attack on the settlement the bed fades out.
- **Dawn and dusk:** a dawn chorus swell near sunrise and a short quiet transition at dusk, driven by `sun.daylight`.
- **Ravens:** today they are tied to the game set's Bird objects (animation sound triggers) and keep working. The ambient crow one-shots are for mountains and burnt land without visible birds. Once ambient bird models exist (§8), calls should come from them.
- **Battle quieting:** when many units fight nearby, birds stop (wildlife scared), and they come back after about 30 s of calm.

## 7. New sounds needed (CC0 or made by us)

| Sound | Type | Make or find |
|---|---|---|
| Seagull calls (5–8 one-shots) + distant colony loop | recording | CC0 search |
| Heavy surf loop + 4–6 wave crashes | recording or synthesis | CC0 search; synth possible |
| Rain light / heavy, on leaves, on water | recording or synthesis | synth works well |
| Leaf rustle (summer and winter branch creak) | recording | CC0 |
| Crickets, summer insects, cicadas | recording | CC0 |
| Owls (tawny, eagle owl) | recording | CC0 |
| Frogs, marsh insects, reed rustle | recording | CC0 |
| Skylark, woodpecker, ducks/coots, buzzard/eagle | recording | CC0 |
| Wolves (distant) | recording | CC0 |
| Sand hiss | synthesis | make |
| Fire crackles / pops | recording | CC0 |
| Ice creak (optional) | recording | CC0 |
| Settlement: dog bark, doors, carts, threshing, wood chopping, sheep, cows | recording | CC0 |
| Better wind / waves loops (stereo, long) if CC0 ones beat the originals | recording or synthesis | CC0 or make |

**Where to look:**
- **freesound.org**: filter licence = *Creative Commons 0* and use only those. Check the licence on each sound's page, since a pack can mix licences.
- **OpenGameArt.org**: filter CC0.
- Wildlife collections that are explicitly CC0.

Record each file in the credits file at the time it is added.

**Tools to install** for editing, looping and making our own:
- **Audacity** (free, cross-platform): trimming, loop crossfades, mono/stereo conversion, export as 16-bit WAV (or OGG). This is the one tool that's really needed.
- **ffmpeg** (command line, installed 2026-12-18 via winget `Gyan.FFmpeg`): batch loudness normalisation (`loudnorm`), resampling and format conversion, scripted in `tools/`.
- **Python packages `numpy scipy soundfile`** (`pip install numpy scipy soundfile`): to synthesise rain, surf, wind, sand hiss and to process sounds in a script (filtered noise with gust envelopes). These are our own work, so licensing is clear. Animals can't be synthesised convincingly; those need CC0 recordings.

**Target format:** 44.1 kHz, 16-bit.
- Positional one-shots and point loops: mono.
- Global beds: stereo.
- Loops 20–60 s, seamless.
- Loudness normalised so that the beds sit around −30 LUFS relative to unit sounds. This is a starting point to tune by ear.

## 8. Models later

These are decorative, client-only and non-interactive. Sound attaches to them once they exist:
- **Seagulls:** small flocks circling over `SeaCoast` cells, with boid-style movement, landing on beaches and docks. Gull calls then come from the birds.
- **Forest birds** flushed out by marching armies (a small flock and a burst of wing flaps), coming back later.
- **Ducks** on lakes, **fish jumps** with a splash one-shot.
- **Eagles/buzzards** circling over mountains.
- **Surf spray and foam** on windward coasts, **mist** at rapids (in addition to the waterfalls' mist).
- **Fireflies** on summer nights at meadows and forest edges.

They all read the same `AmbientMap`, so audio and visuals agree on where things are.

## 9. Phases

1. **Base:**
   - `AmbientAudio` module, focus point, Ambience volume slider.
   - 128 sources and 32 loop slots, requested from OpenAL at context creation.
   - Stereo WAV, low-pass filter.
   - Wind (WKB sounds) and thunder (WKB peals with our own crack and rumble, distance delay).
   - Waterfalls: our own roar and splash loops, by size and the weather's flow.
2. **Water (built):**
   - `AmbientMap` with the Shore split and shore normals.
   - Rapids spots.
   - Sea coast surf driven by waves and wind direction, lake lapping, river banks.
   - WKB files first, heavy surf when available.
3. **Landscapes (built):** forest, fields, mountains, marsh and desert beds plus one-shots, day/night, seasons, ravens on mountains, battle quieting. WKB birds, country and crows first.
4. **Fire (built):** fire fronts, crackles, burnt-land silence.
5. **New sounds (built: our own synthesis, and CC0 recordings of gulls, skylarks, frogs, owl, woodpecker, ducks, wolf, sheep, fire; cows and dogs still to come):** gulls, rain, surf, insects, owls, frogs and the rest of §7, with the credits file.
6. **Models:** §8, with sound moved onto the models.

Each phase is playable alone and has an option to turn it off (Ambience 0 = today's behaviour apart from the waterfalls).

## 9b. Testing it (built)

- **F2 debugger, "Ambience tests"** (cheat keys on; the host's, as the F9 panel):
  - Click tools: pick one, then left-click the map. A small wildfire, a big one (a front of a dozen or more patches: it roars), or a lightning strike on the ground there (its flash and thunder after the sound's travel time; nothing hit). Right click or Esc puts the tool down. The server's `ServerEnvironment::debugAt`, sent as `NETSRVMSG_ENVIRONMENT_DEBUG` with a place after the name; fires start whatever the weather, but only where the land burns (not water, rock, sand).
  - Thunder ahead of the camera at 0.3, 1, 2.5 and 6 km (no strike): the near strike, the rolling peal, the far rumble.
  - The calls near the camera's focus: gull, owl, wolf (far), woodpecker, duck, sheep, wave crash, fire crackle, chopping, church bell.
  - What plays now: the wind's layers, the beds and their gains, the voices (the test runs' AMBIENCE lines).
- **F9** sets the weather, the hour and the season.
- **Test runs** (`tests/test_ambience.py`): the benchmark's `"environmentAt": [[frame, "fire" | "bigFire" | "lightning", x, z], ...]` uses the same tools (`test_fire_and_strike`).

## 10. Open questions

- Which game-set buildings already play `ambient_village` / `forge` / `sawmill` / `dock` / `church` (decides when the settlement bed stays silent)?
- Windows Spatial Audio through OpenAL Soft 1.25.2: confirm the option exists and works with our device setup.
- Ambience in the map editor: probably on, so map makers hear their coasts and rapids.
- Spectators and replays: they use the same client path, so no extra work is needed.
