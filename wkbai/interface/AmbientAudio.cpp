// wkbai - the ambience (AmbientAudio.h; docs/engine/ambient-audio.md)

#include "AmbientAudio.h"
#include "../Localization.h"
#include "EnvironmentView.h"
#include "../client.h"
#include "../terrain.h"
#include "../Camera.h"
#include "../Environment.h"
#include "../Climate.h"
#include "../Wind.h"
#include "../SoundPlayer.h"
#include "../settings.h"
#include "../gfx/RenderSettings.h"
#include "../gfx/DiligentWaterfalls.h"
#include "../WindWaves.h"
#include "../Tide.h"
#include "../WaterDesign.h"
#include "../gameset/gameset.h"
#include "../gameset/GameObjBlueprint.h"
#include "../tags.h"
#include "GameChronicle.h"
#include <map>
#include <unordered_map>
#include <nlohmann/json.hpp>
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <random>
#include <string>
#include <vector>

namespace {

const std::string BACKGROUND = "Warrior Kings Game Set\\Sounds\\Background Sounds\\";
// wkbai's own (redata; tools/sounds/make_ambient_sounds.py, CC0)
const std::string AMBIENT = "Warrior Kings Game Set\\Sounds\\Ambient\\";
const std::string SOUNDS = "Warrior Kings Game Set\\Sounds\\";

// the ambience's loop slots (SoundPlayer::AMBIENT_LOOPS): two for each of the wind's layers, two
// for each waterfall heard (its roar and its lighter splashing)
enum : int {
	SLOT_WIND_LOW = 0, SLOT_WIND_MED = 2, SLOT_WIND_HIGH = 4, SLOT_WIND_HOWL = 6, SLOT_WIND_EERIE = 8,
	SLOTS_WIND_END = 10,
	SLOT_FALLS = 10, FALLS_HEARD = 4,
	SLOTS_FALLS_END = SLOT_FALLS + 2 * FALLS_HEARD,
	// the world's (phases 2-5): a point voice each for the rapids, the fire fronts and the
	// buildings' and markers' own sounds heard; two (a LoopLayer) for each bed
	SLOT_RAPIDS = 18, RAPIDS_HEARD = 4,
	SLOT_SEA_LAP = 22, SLOT_SEA_WAVES = 24, SLOT_SEA_SURF = 26, SLOT_LAKE = 28, SLOT_RIVER = 30,
	SLOT_FOREST = 32, SLOT_FIELDS = 34, SLOT_CRICKETS = 36, SLOT_INSECTS = 38, SLOT_CICADAS = 40,
	SLOT_SAND = 42, SLOT_RAIN_LIGHT = 44, SLOT_RAIN_HEAVY = 46, SLOT_SETTLEMENT = 48, SLOT_OPEN_SEA = 50,
	SLOT_FIRE = 52, FIRES_HEARD = 3,
	SLOT_SKYLARKS = 55, SLOT_FROGS = 57, SLOT_SEA_STORM = 59,
	SLOT_IDLE = 61, IDLE_HEARD = 9,
	SLOTS_END = SLOT_IDLE + IDLE_HEARD,
};
static_assert(SLOTS_END <= SoundPlayer::AMBIENT_LOOPS, "the ambience's loops");

std::mt19937 g_rng{ 0x5EEDu };
float Random(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g_rng); }

float Smoothstep(float a, float b, float x)
{
	const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
	return t * t * (3.0f - 2.0f * t);
}

double NowSeconds() { return SDL_GetTicks() / 1000.0; }

// the switch (Options > Sound > Ambience) a loop slot's sounds belong to, its volume beside it
const char* SlotGroup(int slot)
{
	if (slot < SLOT_FALLS) return "ambienceWind";
	if (slot < SLOT_RAPIDS) return "ambienceWaterfalls";
	if (slot < SLOT_FOREST) return "ambienceWater"; // (the rapids, the sea, the lake, the river)
	if (slot < SLOT_SAND) return "ambienceWildlife";
	if (slot < SLOT_RAIN_LIGHT) return "ambienceWind"; // (blown sand)
	if (slot < SLOT_SETTLEMENT) return "ambienceRain";
	if (slot < SLOT_OPEN_SEA) return "ambienceSettlements";
	if (slot < SLOT_FIRE) return "ambienceWater";
	if (slot < SLOT_SKYLARKS) return "ambienceFire";
	if (slot < SLOT_SEA_STORM) return "ambienceWildlife"; // (skylarks, frogs)
	if (slot < SLOT_IDLE) return "ambienceWater";
	return "ambienceSettlements"; // (the buildings' own sounds)
}
// every ambience loop set through here: times its group's own volume
void SetLoop(SoundPlayer* sp, int slot, const std::string& file, SoundPlayer::AmbientVoice v)
{
	v.gain *= AmbienceVolume(SlotGroup(slot));
	sp->setAmbientLoop(slot, file, v);
}

// A layer of looping sounds: its files, played in two slots that cross-fade from one file to
// another every half minute or so, so that a loop of a few seconds never repeats audibly
struct LoopLayer {
	std::vector<std::string> files;
	int slot = 0;           // its two slots: slot and slot + 1
	int file[2] = { 0, 0 }; // what each plays
	int heard = 0;          // the slot fading in (or in)
	float fade = 0.0f;      // 0: the first slot alone .. 1: the second alone
	float gain = 0.0f;      // eased towards what is asked
	double nextSwap = 0.0;

	LoopLayer(int slot, std::vector<std::string> names) : slot(slot) {
		// (a bare name: the original's Background Sounds; else a path under Sounds\, or ours: AMBIENT + ...)
		for (auto& n : names)
			files.push_back(n.rfind("Warrior Kings", 0) == 0 ? n : n.find('\\') != std::string::npos ? SOUNDS + n : BACKGROUND + n);
		file[0] = 0;
		file[1] = files.size() > 1 ? 1 : 0;
	}

	// this frame: the gain it should have (it eases there), where it plays, its pitch, muffling
	void update(SoundPlayer* sp, float dt, float target, SoundPlayer::AmbientVoice v) {
		gain += (target - gain) * std::min(1.0f, dt / 1.2f);
		const double now = NowSeconds();
		if (gain < 0.004f) {
			gain = target < 0.004f ? 0.0f : gain;
			v.gain = 0.0f;
			SetLoop(sp, slot, "", v);
			SetLoop(sp, slot + 1, "", v);
			nextSwap = 0.0;
			return;
		}
		if (nextSwap == 0.0)
			nextSwap = now + Random(20.0f, 40.0f);
		else if (now >= nextSwap) {
			// the other slot takes a file other than the one now heard
			heard = 1 - heard;
			if (files.size() > 1) {
				int f = (int)std::floor(Random(0.0f, (float)files.size() - 0.001f));
				if (f == file[1 - heard])
					f = (f + 1) % (int)files.size();
				file[heard] = f;
			}
			nextSwap = now + Random(20.0f, 40.0f);
		}
		fade += ((float)heard - fade) * std::min(1.0f, dt / 3.0f);
		if (std::fabs(fade - heard) < 0.002f)
			fade = (float)heard;
		const float g[2] = { gain * std::sqrt(1.0f - fade), gain * std::sqrt(fade) };
		for (int k = 0; k < 2; k++) {
			SoundPlayer::AmbientVoice vk = v;
			vk.gain = g[k];
			SetLoop(sp, slot + k, g[k] > 0.002f ? files[file[k]] : std::string(), vk);
		}
	}
	void stop(SoundPlayer* sp) {
		gain = 0.0f;
		SoundPlayer::AmbientVoice v;
		SetLoop(sp, slot, "", v);
		SetLoop(sp, slot + 1, "", v);
		nextSwap = 0.0;
	}
};

// the original's wind loops (Sounds\Background Sounds), by strength
LoopLayer g_windLow(SLOT_WIND_LOW, { "ambient_wind_low_1.wav", "ambient_wind_low_2.wav", "ambient_wind_low_3.wav", "wind_low_1_5.wav" });
LoopLayer g_windMed(SLOT_WIND_MED, { "ambient_wind_med_1_1.wav", "ambient_wind_med_1_2.wav", "ambient_wind_med_2_1.wav", "ambient_wind_med_2_2.wav", "ambient_wind_general_1.wav", "ambient_wind_general_2.wav" });
LoopLayer g_windHigh(SLOT_WIND_HIGH, { "ambient_wind_high_1_1.wav", "ambient_wind_high_1_2.wav" });
LoopLayer g_windHowl(SLOT_WIND_HOWL, { "ambient_wind_howling_1.wav" });
LoopLayer g_windEerie(SLOT_WIND_EERIE, { "ambient_wind_spooky_1.wav", "ambient_wind_spooky_2.wav", "ambient_wind_spooky_3.wav", "ambient_wind_spooky_4.wav", "ambient_wind_spooky_5.wav" });
LoopLayer* const g_windLayers[] = { &g_windLow, &g_windMed, &g_windHigh, &g_windHowl, &g_windEerie };

// the thunder still on its way: where it struck, when its clap is heard; once chosen, its
// recording and our deep rumble under it, each started so that its clap lands then
struct Thunder {
	double at;
	Vector3 dir;        // from the listener, unit
	float distance;     // m
	bool clap = true;   // a strike's (its clap lined up); false: a distant grumble, as it comes
	bool chosen = false;
	std::string file, low;
	float gain = 0.0f, lowGain = 0.0f, lowpass = 1.0f, pitch = 1.0f;
	double fileAt = 0.0, lowAt = 0.0; // when each starts (earlier than at by its lead-in)
	bool filePlayed = false, lowPlayed = false;
};
std::vector<Thunder> g_thunder;
double g_nextRumble = 0.0;
Vector3 g_focus;      // the ground the camera looks at
Vector3 g_ear;        // the listener (the camera)
// where the world is heard round: the ground under the camera, leaning a third of the way to the
// focus (at most 120 m). Not the focus itself: turning the camera swings the focus round a wide
// circle, and what was heard behind would stop at once; round the camera, turning only turns
// where each sound comes from
Vector3 g_hearAt;
bool g_focusKnown = false;
const Terrain* g_terrain = nullptr; // (this frame's map)
double g_lastUpdate = 0.0;
// tests (environment variable WKB_TEST_AMBIENCE): what plays, printed (AMBIENCE lines)
const bool g_testPrint = getenv("WKB_TEST_AMBIENCE") != nullptr;
double g_nextPrint = 0.0;

// the ground where the camera's view meets it (looking over the horizon: a point ahead)
Vector3 FocusPoint(const Client* client)
{
	const Camera& cam = client->camera;
	const Terrain* terrain = client->terrain;
	Vector3 dir = cam.direction.normal();
	if (!terrain)
		return cam.position;
	float lo = 0.0f, hi = -1.0f;
	for (float t = 4.0f; t <= 3000.0f; t *= 1.15f) {
		const Vector3 p = cam.position + dir * t;
		if (p.y <= terrain->getHeight(p.x, p.z)) { hi = t; break; }
		lo = t;
	}
	if (hi < 0.0f) {
		Vector3 flat(dir.x, 0.0f, dir.z);
		if (flat.sqlen3() < 1e-6f)
			flat = Vector3(0, 0, 1);
		const Vector3 p = cam.position + flat.normal() * 200.0f;
		return Vector3(p.x, terrain->getHeight(p.x, p.z), p.z);
	}
	for (int i = 0; i < 12; i++) {
		const float m = 0.5f * (lo + hi);
		const Vector3 p = cam.position + dir * m;
		(p.y <= terrain->getHeight(p.x, p.z) ? hi : lo) = m;
	}
	const Vector3 p = cam.position + dir * hi;
	return Vector3(p.x, terrain->getHeight(p.x, p.z), p.z);
}

// How much the ground stands between a sound and the listener: 0 the line between them is clear,
// 1 a mountain in the way. Sampled along the line (at most 64 samples, the 4 m at either end
// skipped: the ground the sound and the listener stand on); by how far the line passes under the
// ground at its deepest: a shallow ridge only shades it (sound bends round an edge), 25 m under
// it is fully blocked. Through the air above water only the ground counts. Every sound placed in
// the world is checked so (SoundPlayer::setBlocking), a few dozen a frame.
float TerrainBlocking(const Terrain* terrain, const Vector3& from, const Vector3& to)
{
	if (!terrain)
		return 0.0f;
	const Vector3 d = to - from;
	const float len = std::sqrt(d.sqlen3());
	if (len < 10.0f)
		return 0.0f;
	const int n = std::clamp((int)(len / 4.0f), 4, 64);
	float deepest = 0.0f;
	for (int i = 1; i < n; i++) {
		const float t = (float)i / n;
		if (t * len < 4.0f || (1.0f - t) * len < 4.0f)
			continue;
		const Vector3 p = from + d * t;
		deepest = std::max(deepest, terrain->getHeight(p.x, p.z) - p.y);
	}
	return Smoothstep(0.5f, 25.0f, deepest);
}

// a sound from a direction (unit) around the listener: placed a little way off in it without
// fading by the distance, so it comes from there (with 3D Sound off: from the middle)
SoundPlayer::AmbientVoice FromDirection(const Vector3& dir, float gain, float lowpass)
{
	SoundPlayer::AmbientVoice v;
	v.gain = gain;
	v.lowpass = lowpass;
	if (!g_settings.value("sound3D", true)) {
		v.atListener = true;
		return v;
	}
	v.pos = g_ear + dir * 30.0f;
	v.refDist = 30.0f;
	v.rolloff = 0.0f;
	v.blockable = false;
	return v;
}

void UpdateWind(SoundPlayer* sp, Client* client, float dt, float zoomOut)
{
	if (!AmbienceOn("ambienceWind")) {
		for (LoopLayer* l : g_windLayers)
			l->stop(sp);
		return;
	}
	const EnvironmentView& env = g_environment;
	const int climate = client->environmentActive ? client->environmentSettings.climateClass : CLIMATE_CLASSIC;
	const bool winter = env.active && client->environment.season == 3;
	// the speed the tiers go by: the mean with the gusts on it (m/s)
	float speed = g_wind.speed * g_wind.gust;
	float gustSwell = 0.25f;
	float pitch = 1.0f + 0.04f * std::clamp(g_wind.gust - 1.0f, -0.5f, 1.0f);
	float gainScale = 1.0f;
	float eerie = 0.0f;
	switch (climate) {
	case CLIMATE_OCEANIC: gustSwell = 0.35f; break;                    // steady and gusty
	case CLIMATE_DESERT: case CLIMATE_STEPPE: case CLIMATE_RIVER_OASIS: // dry and open: harder, higher
		speed *= 1.1f; pitch *= 1.04f; break;
	case CLIMATE_RAINFOREST: case CLIMATE_MONSOON:                      // in the canopy's shelter
		speed *= 0.85f; gainScale = 0.8f; break;
	case CLIMATE_SUBARCTIC: case CLIMATE_CONTINENTAL:                   // a winter's howl
		if (winter) { speed *= 1.15f; eerie = 0.2f; }
		break;
	default: break;
	}
	// a blizzard howls, eerily; snowfall adds a little of it
	if (env.active) {
		if (env.weather == WEATHER_BLIZZARD)
			eerie = std::max(eerie, 0.7f);
		eerie = std::max(eerie, 0.25f * env.snowShown);
	}
	const float calm = Smoothstep(0.3f, 2.5f, speed);
	float w[5] = {
		calm * (1.0f - Smoothstep(5.0f, 9.0f, speed)),
		Smoothstep(4.0f, 8.0f, speed) * (1.0f - Smoothstep(12.0f, 16.0f, speed)),
		Smoothstep(11.0f, 15.0f, speed),
		std::max(Smoothstep(16.0f, 22.0f, speed), 0.5f * eerie),
		eerie * Smoothstep(3.0f, 9.0f, speed + 4.0f),
	};
	// louder the stronger it blows, swelling with the gusts; a gale's much louder still (about
	// 5 dB more at 20 m/s, 7 dB at 25: the play test of 2026-12-21 found a gale very faint)
	const float gale = Smoothstep(12.0f, 24.0f, speed);
	float loud = (0.35f + 0.65f * std::clamp(speed / 18.0f, 0.0f, 1.0f) + 1.2f * gale) * gainScale;
	loud *= 1.0f + gustSwell * std::clamp(g_wind.gust - 1.0f, -0.5f, 1.0f);
	// near the ground: calmer in a wood's or a hill's lee, harder on a crest (less so from high up),
	// and more of it the higher the camera is
	const float shelter = std::clamp(g_windShelter.at(g_hearAt.x, g_hearAt.z), 0.25f, 1.35f);
	// (a gale roars in a wood too: the shelter counts for half as much)
	const float local = shelter + (1.0f - shelter) * std::max(0.6f * zoomOut, shelter < 1.0f ? 0.5f * gale : 0.0f);
	loud *= (0.45f + 0.55f * local) * (1.0f + 0.3f * zoomOut);
	// snow and fog muffle it
	const float lowpass = env.active ? std::clamp(1.0f - 0.35f * env.snowShown - 0.2f * env.fog, 0.35f, 1.0f) : 1.0f;
	// from upwind and above (heard from that side, not hard to one ear)
	const Vector3 up(0.0f, 1.0f, 0.0f);
	const Vector3 dir = (up - Vector3(g_wind.dir.x, 0.0f, g_wind.dir.z) * 0.8f).normal();
	// (as loud as it was before the ambience got louder: AMBIENCE_LEVEL)
	const float base = 0.55f / SoundPlayer::AMBIENCE_LEVEL * 1.15f;
	for (int i = 0; i < 5; i++) {
		SoundPlayer::AmbientVoice v = FromDirection(dir, 1.0f, lowpass);
		v.pitch = pitch;
		g_windLayers[i]->update(sp, dt, base * loud * w[i], v);
	}
}

// A thunder's sounds, by distance: one of the CC0 recordings (Sounds/Ambient/CREDITS.md): near
// (under 1.5 km) a sharp, loud strike; in the middle (to 4 km) a rolling peal, or one of the
// original's peals (nothing below 80 Hz and above 1 kHz in them); far only a low rumble. Our own
// deep rumble under it (the sub-bass most recordings lack). Further: quieter, more muffled.
// A strike's are started early by their lead-in (SoundPlayer::soundOnset: where the clap begins
// in the recording), so the clap is heard at t.at, not a second or more after it.
void ChooseThunder(SoundPlayer* sp, Thunder& t)
{
	static const char* const peals[] = {
		"ambient_thunder_1.wav#0-12.5",  // sudden
		"ambient_thunder_1.wav#16-31.5", // swelling
		"ambient_thunder_2.wav#0-16",    // swelling
		"ambient_thunder_2.wav#18-38",   // long rolling
	};
	const float d = t.distance;
	const float near = 1.0f / (1.0f + d / 800.0f);
	t.lowpass = std::clamp(1.0f - d / 4500.0f, 0.1f, 1.0f);
	t.pitch = std::clamp(1.0f - d / 30000.0f, 0.85f, 1.0f) * Random(0.96f, 1.04f);
	if (d < 1500.0f) {
		t.file = AMBIENT + "thunder_near_" + std::to_string(1 + (int)Random(0.0f, 3.999f)) + ".wav";
		t.gain = 3.2f * near;
	}
	else if (d < 4000.0f) {
		const int k = (int)Random(0.0f, 6.999f); // three recordings, the original's four peals
		t.file = k < 3 ? AMBIENT + "thunder_mid_" + std::to_string(1 + k) + ".wav" : BACKGROUND + peals[k - 3];
		t.gain = std::max(0.4f, 4.5f * near);
	}
	else {
		t.file = AMBIENT + "thunder_far_" + std::to_string(1 + (int)Random(0.0f, 1.999f)) + ".wav";
		t.gain = 2.4f / (1.0f + d / 3000.0f);
	}
	t.lowGain = 2.0f / (1.0f + d / 3000.0f);
	t.low = AMBIENT + "thunder_low_" + std::to_string((int)Random(1.0f, 3.999f)) + ".wav";
	t.fileAt = t.at - (t.clap ? sp->soundOnset(t.file) / t.pitch : 0.0f);
	t.lowAt = t.at - (t.clap ? sp->soundOnset(t.low) / t.pitch : 0.0f);
}

void UpdateThunder(SoundPlayer* sp, Client* client)
{
	const double now = NowSeconds();
	const EnvironmentView& env = g_environment;
	const bool on = AmbienceOn("ambienceThunder");
	if (!on) {
		g_thunder.clear();
		g_nextRumble = 0.0;
		return;
	}
	// a thunderstorm grumbles further off now and then, with no strike in sight
	if (env.active && env.weather == WEATHER_THUNDERSTORM) {
		if (g_nextRumble == 0.0)
			g_nextRumble = now + Random(8.0f, 30.0f);
		else if (now >= g_nextRumble) {
			const float a = Random(0.0f, 6.2831853f);
			Thunder t{ now, Vector3(std::cos(a), 0.15f, std::sin(a)).normal(), Random(2500.0f, 6000.0f) };
			t.clap = false;
			g_thunder.push_back(t);
			g_nextRumble = now + Random(20.0f, 60.0f);
		}
	}
	else
		g_nextRumble = 0.0;
	for (size_t i = 0; i < g_thunder.size();) {
		Thunder& t = g_thunder[i];
		if (!t.chosen) {
			ChooseThunder(sp, t);
			t.chosen = true;
		}
		// each started when its time comes: a clap closer than its recording's lead-in is long
		// starts that far into the recording (its quiet lead-in skipped), so it still lands with
		// the strike (and as late as the sound takes to come from there: 3 s a kilometre)
		auto play = [&](const std::string& f, double startAt, float g, float lp) {
			SoundPlayer::AmbientVoice v = FromDirection(t.dir, g * AmbienceVolume("ambienceThunder"), lp);
			v.pitch = t.pitch;
			const float late = (float)(now - startAt) * t.pitch;
			v.offset = late > 0.03f ? late : 0.0f;
			sp->playAmbientSound(f, v);
		};
		if (!t.filePlayed && now >= t.fileAt) {
			play(t.file, t.fileAt, t.gain, t.lowpass);
			t.filePlayed = true;
			if (g_testPrint) {
				const char* const kind = t.distance < 1500.0f ? "near" : t.distance < 4000.0f ? "mid" : "far";
				printf("AMBIENCE thunder %s at %.0f m: %s %.2f, low %.2f, lowpass %.2f; clap %.2f s in, started %.2f s in, heard %.2f s after the strike\n",
					t.file.substr(t.file.rfind('\\') + 1).c_str(), t.distance, kind, t.gain, t.lowGain, t.lowpass,
					sp->soundOnset(t.file), std::max(0.0, now - t.fileAt) * t.pitch, t.distance / 343.0f);
			}
		}
		if (!t.lowPlayed && now >= t.lowAt) {
			play(t.low, t.lowAt, t.lowGain, 1.0f);
			t.lowPlayed = true;
		}
		if (t.filePlayed && t.lowPlayed)
			g_thunder.erase(g_thunder.begin() + i);
		else
			i++;
	}
}

// The waterfalls heard: the nearest few (by how loud they are here), each keeping its slots while
// heard. A big fall in a flood roars, deep and loud, heard far off; a small one, or one thinned by
// a drought, splashes lightly; frozen, none. Their gains ease, so that none starts or stops with a
// jump.
struct FallVoice {
	int spot = -1;       // g_waterfallSoundSpots (-1: the slots free)
	bool fading = false; // no longer heard: fading out, then free
	float roar = 0.0f, light = 0.0f;
};
FallVoice g_falls[FALLS_HEARD];
size_t g_fallSpotCount = 0;

void UpdateWaterfalls(SoundPlayer* sp, float dt)
{
	const bool on = AmbienceOn("ambienceWaterfalls");
	const float flow = WaterfallFlow(g_environment); // 1 normal, 2 a flood, 0.1 a drought, 0 frozen
	// the map changed: none kept
	if (g_fallSpotCount != g_waterfallSoundSpots.size()) {
		g_fallSpotCount = g_waterfallSoundSpots.size();
		for (FallVoice& f : g_falls)
			f = FallVoice();
	}
	// how much water falls (1: a fall 5 m high and wide at the normal flow), how far it carries
	auto power = [&](const WaterfallSoundSpot& s) {
		return std::min(s.strength, 4.0f) * (s.cascade ? 0.45f : 1.0f) * flow;
	};
	auto reach = [](float p) { return 12.0f + 28.0f * std::sqrt(p); };
	std::vector<std::pair<float, int>> heard;
	if (on && flow > 0.02f)
		for (int i = 0; i < (int)g_waterfallSoundSpots.size(); i++) {
			const WaterfallSoundSpot& s = g_waterfallSoundSpots[i];
			const float p = power(s), d = std::sqrt((s.pos - g_ear).sqlen3());
			if (p > 0.02f && d < 900.0f)
				heard.push_back({ p * reach(p) / (reach(p) + d), i });
		}
	std::sort(heard.begin(), heard.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
	if (heard.size() > FALLS_HEARD)
		heard.resize(FALLS_HEARD);
	// still heard: kept in their slots; the new ones in the free slots
	for (FallVoice& f : g_falls)
		if (f.spot >= 0 && std::none_of(heard.begin(), heard.end(), [&](const auto& h) { return h.second == f.spot; }))
			f.fading = true;
	for (const auto& h : heard) {
		bool has = false;
		for (FallVoice& f : g_falls)
			if (f.spot == h.second) { f.fading = false; has = true; break; }
		if (has)
			continue;
		for (FallVoice& f : g_falls)
			if (f.spot == -1) { f.spot = h.second; break; }
	}
	for (int k = 0; k < FALLS_HEARD; k++) {
		FallVoice& f = g_falls[k];
		const bool fadingOut = f.fading;
		const int spot = f.spot;
		float roar = 0.0f, light = 0.0f, p = 0.0f;
		if (!fadingOut && spot >= 0 && spot < (int)g_waterfallSoundSpots.size()) {
			p = power(g_waterfallSoundSpots[spot]);
			// the roar takes over from the splashing as the water grows
			const float big = Smoothstep(0.3f, 1.3f, p);
			const float loud = std::clamp(0.45f + 0.75f * std::sqrt(p), 0.3f, 2.0f);
			roar = 1.4f * loud * big;
			light = 1.1f * loud * (1.0f - big) + 0.2f * loud * big; // (spray over the roar)
		}
		const float ease = std::min(1.0f, dt / 1.5f);
		f.roar += (roar - f.roar) * ease;
		f.light += (light - f.light) * ease;
		if (roar == 0.0f && f.roar < 0.005f) f.roar = 0.0f;
		if (light == 0.0f && f.light < 0.005f) f.light = 0.0f;
		if ((fadingOut || spot < 0) && f.roar == 0.0f && f.light == 0.0f)
			f = FallVoice();
		SoundPlayer::AmbientVoice v;
		// CC0 recordings by the fall's size: the heaviest a Swedish fall in flood, a big one Mesa Falls'
		// deep roar, a smaller one of two others
		// (not by the weather's flow: no file swapped as it changes), and water tumbling between
		// pools for the lighter splashing. They are less dense than a synthesised roar: x2 (6 dB)
		float size = 0.0f;
		if (spot >= 0 && spot < (int)g_waterfallSoundSpots.size()) {
			const WaterfallSoundSpot& s = g_waterfallSoundSpots[spot];
			size = std::min(s.strength, 4.0f) * (s.cascade ? 0.45f : 1.0f);
			// (behind a mountain quieter and dull: the sound player's blocking)
			v.pos = s.pos; // (the foot, in the open: DiligentWaterfalls)
			v.refDist = reach(std::max(p, power(s)));
			v.rolloff = 1.0f;
			v.pitch = std::clamp(1.06f - 0.05f * std::max(p, 0.1f), 0.86f, 1.06f);
		}
		v.gain = 2.0f * f.roar;
		SetLoop(sp, SLOT_FALLS + 2 * k, v.gain > 0.0f ? AMBIENT + (size >= 2.5f ? "waterfall_heavy.wav" : size >= 1.5f ? "waterfall_big.wav" : spot % 2 ? "waterfall_mid.wav" : "waterfall_hill.wav") : std::string(), v);
		v.gain = 2.1f * f.light;
		v.pitch = std::clamp(v.pitch + 0.06f, 0.9f, 1.15f);
		SetLoop(sp, SLOT_FALLS + 2 * k + 1, v.gain > 0.0f ? AMBIENT + "rapids.wav" : std::string(), v);
	}
}

// ---- the world's sounds (phases 2-5) ----------------------------------------------------------
//
// Around the focus point (the ground the camera looks at), a grid of samples over the hearing
// radius (120 m close .. 300 m zoomed out), five times a second: each sample's kind (the map's
// regions: forest, fields, mountains, marsh, desert; water: sea, lake, river; frozen). From them
// beds, each one voice placed at the weighted middle of its samples (a coast on the left heard
// on the left; behind a hill muffled by the sound player's blocking):
// - the sea's shore: gentle lapping, the original's waves, heavy surf (a CC0 recording of Baltic waves; + crashing waves, ours and the recording's), by
//   the sea's height (the wind's sea over open water, WindSeaState) and whether the wind blows
//   onshore there; in a gale a stormy beach's roar under it; over open water a low swell. A lake's shore: lapping
//   (the original's, and slow waves on rocks), never surf. Rivers: the
//   original's river loops by the flow. Frozen water: silent.
// - the land: the forest's birds by day (a dawn chorus, fewer in winter, half in light rain, none
//   in heavy rain; insects silent in any rain), the
//   fields' country sound (spring to autumn), the summer's insects, cicadas in the heat, crickets
//   on warm nights, ravens over mountains, blown sand in a desert's strong wind; skylarks over
//   spring fields, gulls over a sea's shore by day, a wolf howling far off at night (CC0
//   recordings); frogs at marshes and still water from dusk through warm nights, an owl in the woods at night, a
//   woodpecker drumming in the woods by day, ducks on lakes, marshes and slow rivers.
// - rain at the listener (light, heavy).
// - the settlement: the village's murmur round buildings, by day and season, only where none of
//   the buildings plays a sound of its own; wood chopping, a church's bell at dusk, sheep bleating
//   in the pastures round it.
// Point voices: the rapids (sloped rivers' white water), the fire fronts (the wildfires'
// burning patches clustered: one fire each, and crackles), and the buildings' and markers' own
// sounds (their On_Idle sound tag, which the original plays and the engine didn't: the forge,
// the sawmill, the church, the village, the game set's ambient sound markers).
// A fight near the focus scares the wildlife off for half a minute.

enum Bed { BED_SEA_SHORE, BED_LAKE_SHORE, BED_RIVER, BED_OPEN_SEA, BED_FOREST, BED_FIELDS, BED_MOUNTAINS, BED_MARSH, BED_DESERT, BED_COUNT };
const char* const BED_NAMES[BED_COUNT] = { "sea shore", "lake shore", "river", "open sea", "forest", "fields", "mountains", "marsh", "desert" };

struct Survey {
	float share[BED_COUNT] = {};   // 0..1: how much of the hearing radius is so
	Vector3 centre[BED_COUNT];     // where (its samples' middle, on the ground or water)
	Vector3 landward{ 0, 0, 1 };   // at the sea's shore: from the water to the land (unit)
	int seaRegion = 0;
	float radius = 120.0f;
	bool ready = false, regions = false;
};
Survey g_survey;
double g_nextSurvey = 0.0;

// how much a sound of a bed scared off by fighting is heard (1 none .. 0.15)
float g_wildlife = 1.0f;

LoopLayer g_seaLap(SLOT_SEA_LAP, { "ambient_gentle_lapping_water.wav", AMBIENT + "waves_gentle.wav", AMBIENT + "sea_calm.wav" });
LoopLayer g_seaWaves(SLOT_SEA_WAVES, { "Ambient\\ambient_waves_1.wav", AMBIENT + "sea_sandbar.wav", AMBIENT + "sea_close.wav" });
LoopLayer g_seaSurf(SLOT_SEA_SURF, { AMBIENT + "surf_waves.wav", AMBIENT + "surf_rough.wav" }); // (CC0 recordings)
LoopLayer g_openSea(SLOT_OPEN_SEA, { "Ambient\\ambient_waves_1.wav" });
LoopLayer g_lake(SLOT_LAKE, { "ambient_gentle_lapping_water.wav", AMBIENT + "waves_gentle.wav", AMBIENT + "lake_waves.wav" });
LoopLayer g_river(SLOT_RIVER, { "ambient_river_1.wav", "ambient_river_2.wav", "ambient_river_3.wav" });
LoopLayer g_forest(SLOT_FOREST, { "ambient_background_birds_1.wav", "ambient_background_birds_2.wav", "ambient_background_birds_3.wav", "ambient_background_birds_4.wav" });
LoopLayer g_fields(SLOT_FIELDS, { "ambient_country_1.wav" });
LoopLayer g_crickets(SLOT_CRICKETS, { AMBIENT + "crickets.wav" });
LoopLayer g_insects(SLOT_INSECTS, { AMBIENT + "insects_summer.wav" });
LoopLayer g_cicadas(SLOT_CICADAS, { AMBIENT + "cicadas.wav" });
LoopLayer g_sand(SLOT_SAND, { AMBIENT + "sand_hiss.wav" });
LoopLayer g_rainLight(SLOT_RAIN_LIGHT, { AMBIENT + "rain_trees.wav" });                                 // (CC0 recordings)
LoopLayer g_rainHeavy(SLOT_RAIN_HEAVY, { AMBIENT + "rain_shower.wav", AMBIENT + "rain_downpour.wav" }); // (CC0 recordings)
LoopLayer g_settlement(SLOT_SETTLEMENT, { "Ambient\\ambient_village.wav" });
LoopLayer g_skylarks(SLOT_SKYLARKS, { AMBIENT + "skylarks.wav" });
LoopLayer g_frogs(SLOT_FROGS, { AMBIENT + "frogs.wav" });
LoopLayer g_seaStorm(SLOT_SEA_STORM, { AMBIENT + "surf_storm.wav" }); // (CC0: a stormy beach heard from further back)
LoopLayer* const g_worldLayers[] = { &g_seaLap, &g_seaWaves, &g_seaSurf, &g_openSea, &g_lake, &g_river, &g_forest, &g_fields,
	&g_crickets, &g_insects, &g_cicadas, &g_sand, &g_rainLight, &g_rainHeavy, &g_settlement, &g_skylarks, &g_frogs, &g_seaStorm };

// the full tile at a place (x, z in metres), or nullptr
const Terrain::Tile* TileAt(const Terrain* terrain, float x, float z, int* tx = nullptr, int* tz = nullptr)
{
	const int ix = (int)std::floor(x / 5.0f) + terrain->edge, iz = (int)std::floor(z / 5.0f) + terrain->edge;
	if (tx) *tx = ix;
	if (tz) *tz = iz;
	return terrain->getTile(ix, iz);
}

void SurveyAround(Client* client, const MapRegions* regions, float zoomOut)
{
	const Terrain* terrain = client->terrain;
	Survey sv;
	sv.radius = 120.0f + 180.0f * zoomOut;
	constexpr int N = 13; // samples a side
	struct Sample { int bed = -1; bool water = false, sea = false; Vector3 pos; };
	Sample grid[N][N];
	double sum[BED_COUNT] = {}, x[BED_COUNT] = {}, y[BED_COUNT] = {}, z[BED_COUNT] = {};
	int inside = 0;
	auto add = [&](int bed, const Vector3& p, float w) {
		sum[bed] += w; x[bed] += p.x * w; y[bed] += p.y * w; z[bed] += p.z * w;
	};
	const WaterDesign* design = terrain->waterDesign.get();
	for (int j = 0; j < N; j++)
		for (int i = 0; i < N; i++) {
			const float ox = (i - (N - 1) * 0.5f) / ((N - 1) * 0.5f), oz = (j - (N - 1) * 0.5f) / ((N - 1) * 0.5f);
			if (ox * ox + oz * oz > 1.0f)
				continue;
			Sample& s = grid[j][i];
			s.pos = Vector3(g_hearAt.x + ox * sv.radius, 0.0f, g_hearAt.z + oz * sv.radius);
			int tx, tz;
			const Terrain::Tile* tile = TileAt(terrain, s.pos.x, s.pos.z, &tx, &tz);
			if (!tile)
				continue;
			inside++;
			const float ground = terrain->getHeight(s.pos.x, s.pos.z);
			const MapRegions::Region* r = regions && regions->ready() ? regions->at(s.pos) : nullptr;
			const bool waterTile = tile->fullOfWater && tile->waterLevel > ground - 0.05f;
			s.water = waterTile || (r && (r->kind == MapRegions::Water || r->kind == MapRegions::Sea) && tile->fullOfWater);
			s.pos.y = s.water ? std::max(ground, tile->waterLevel) : ground;
			if (s.water) {
				const bool frozen = terrain->frozenAt(tx, tz);
				const char d = design ? design->at(tx, tz) : (char)WaterDesign::AUTO;
				s.sea = (r && r->kind == MapRegions::Sea) || d >= 'A';
				if (d >= 'A' && d < 'A' + 8)
					sv.seaRegion = d - 'A';
				const bool river = !s.sea && (tile->slopedWater || d == WaterDesign::RIVER);
				s.bed = frozen ? -1 : river ? BED_RIVER : s.sea ? BED_OPEN_SEA : -2; // (-2: lake water, its shore counts)
				if (s.bed == BED_RIVER)
					add(BED_RIVER, s.pos, 1.0f);
				continue;
			}
			int bed = BED_FIELDS;
			if (r)
				switch (r->kind) {
				case MapRegions::Forest: bed = BED_FOREST; break;
				case MapRegions::Mountains: bed = BED_MOUNTAINS; break;
				case MapRegions::Marsh: bed = BED_MARSH; break;
				case MapRegions::Desert: bed = BED_DESERT; break;
				default: bed = BED_FIELDS; break;
				}
			s.bed = bed;
			add(bed, s.pos, 1.0f);
		}
	// the shores: water samples beside land ones (and how the land lies from the sea's water)
	Vector3 seaSide, landSide;
	double seaShore = 0, lakeShore = 0, openSea = 0;
	for (int j = 0; j < N; j++)
		for (int i = 0; i < N; i++) {
			const Sample& s = grid[j][i];
			if (!s.water || s.bed == -1)
				continue;
			bool shore = false;
			Vector3 land;
			int lands = 0;
			for (int dj = -1; dj <= 1; dj++)
				for (int di = -1; di <= 1; di++) {
					const int a = i + di, b = j + dj;
					if ((di || dj) && a >= 0 && b >= 0 && a < N && b < N && !grid[b][a].water && grid[b][a].bed >= 0) {
						shore = true;
						land = land + grid[b][a].pos;
						lands++;
					}
				}
			if (s.sea) {
				if (shore) {
					add(BED_SEA_SHORE, s.pos, 1.0f);
					seaShore += 1;
					seaSide = seaSide + s.pos;
					landSide = landSide + land * (1.0f / lands);
				}
				else {
					add(BED_OPEN_SEA, s.pos, 1.0f);
					openSea += 1;
				}
			}
			else if (shore && s.bed == -2) {
				add(BED_LAKE_SHORE, s.pos, 1.0f);
				lakeShore += 1;
			}
		}
	if (seaShore > 0) {
		Vector3 d = landSide - seaSide;
		d.y = 0.0f;
		if (d.sqlen3() > 1e-4f)
			sv.landward = d.normal();
	}
	// shares: of the samples inside the map; a shore's by its length (a third of the circle's
	// width of shore is a full coast)
	const float n = (float)std::max(inside, 1);
	for (int b = 0; b < BED_COUNT; b++) {
		if (sum[b] > 0) {
			sv.centre[b] = Vector3((float)(x[b] / sum[b]), (float)(y[b] / sum[b]), (float)(z[b] / sum[b]));
		}
		else
			sv.centre[b] = g_survey.ready ? g_survey.centre[b] : g_hearAt; // (none: where it was, as it fades)
		sv.share[b] = (float)sum[b] / n;
	}
	sv.share[BED_SEA_SHORE] = std::min(1.0f, (float)seaShore / (N * 0.35f));
	sv.share[BED_LAKE_SHORE] = std::min(1.0f, (float)lakeShore / (N * 0.35f));
	sv.share[BED_RIVER] = std::min(1.0f, sv.share[BED_RIVER] * 4.0f);
	sv.share[BED_OPEN_SEA] = (float)openSea / n;
	sv.ready = true;
	sv.regions = regions && regions->ready();
	g_survey = sv;
}

// where each bed is heard from: its samples' middle, glided to as the survey moves (a second or
// so: walking or turning never makes a bed jump across)
Vector3 g_bedAt[BED_COUNT];
bool g_bedAtSet = false;
void GlideBeds(float dt)
{
	const float k = g_bedAtSet ? std::min(1.0f, dt / 1.2f) : 1.0f;
	for (int b = 0; b < BED_COUNT; b++)
		g_bedAt[b] = g_bedAt[b] + (g_survey.centre[b] - g_bedAt[b]) * k;
	g_bedAtSet = true;
}

// a bed's voice at its samples' middle, lifted off the ground; heard over the hearing radius
SoundPlayer::AmbientVoice BedVoice(int bed, float lowpass)
{
	SoundPlayer::AmbientVoice v;
	v.pos = g_bedAt[bed] + Vector3(0.0f, 3.0f, 0.0f);
	// not right under the ear: a bed all round comes from its middle, at least a little way off
	v.refDist = std::max(20.0f, g_survey.radius * 0.45f);
	v.rolloff = 0.6f;
	v.lowpass = lowpass;
	if (!g_settings.value("sound3D", true)) {
		v.atListener = true;
	}
	return v;
}

// the season's weights from the year's fraction (0 the start of spring)
struct SeasonWeights { float spring, summer, autumn, winter; };
SeasonWeights Seasons(float year)
{
	auto bump = [&](float centre) {
		float d = std::fabs(year - centre);
		d = std::min(d, 1.0f - d);
		return std::clamp(1.0f - (d - 0.08f) / 0.17f, 0.0f, 1.0f);
	};
	return { bump(0.125f), bump(0.375f), bump(0.625f), bump(0.875f) };
}

// ---- point voices (the rapids, the fire fronts, the buildings' own sounds) ---------------------

struct PointCandidate {
	uint64_t key;
	std::string file;
	Vector3 pos;
	float gain, refDist, score, pitch = 1.0f;
};
// the loudest few candidates heard in their slots; one keeps its slot while heard, its gain
// eased in and out
template<int COUNT> struct PointVoices {
	struct Voice { uint64_t key = 0; bool used = false, fading = false; std::string file; Vector3 pos; float gain = 0.0f, target = 0.0f, refDist = 20.0f, pitch = 1.0f; };
	Voice voices[COUNT];
	int slot0;
	explicit PointVoices(int slot0) : slot0(slot0) {}

	// candidates: this time's (empty: all fade out); every frame with the same list is fine
	void choose(std::vector<PointCandidate> candidates) {
		std::sort(candidates.begin(), candidates.end(), [](const PointCandidate& a, const PointCandidate& b) { return a.score > b.score; });
		if ((int)candidates.size() > COUNT)
			candidates.resize(COUNT);
		for (Voice& v : voices)
			if (v.used && std::none_of(candidates.begin(), candidates.end(), [&](const PointCandidate& c) { return c.key == v.key; }))
				v.fading = true;
		for (const PointCandidate& c : candidates) {
			Voice* into = nullptr;
			for (Voice& v : voices)
				if (v.used && v.key == c.key) { into = &v; break; }
			if (!into)
				for (Voice& v : voices)
					if (!v.used) { into = &v; v = Voice(); v.used = true; v.key = c.key; break; }
			if (!into)
				continue;
			into->fading = false;
			into->file = c.file;
			into->pos = c.pos;
			into->target = c.gain;
			into->refDist = c.refDist;
			into->pitch = c.pitch;
		}
	}
	void update(SoundPlayer* sp, float dt, float lowpass, float ease = 1.5f) {
		for (int k = 0; k < COUNT; k++) {
			Voice& v = voices[k];
			const float target = v.used && !v.fading ? v.target : 0.0f;
			v.gain += (target - v.gain) * std::min(1.0f, dt / ease);
			if (target == 0.0f && v.gain < 0.004f) {
				v.gain = 0.0f;
				if (v.used && v.fading)
					v = Voice();
			}
			SoundPlayer::AmbientVoice a;
			a.pos = v.pos;
			a.refDist = v.refDist;
			a.rolloff = 1.0f;
			a.gain = v.gain;
			a.pitch = v.pitch;
			a.lowpass = lowpass;
			SetLoop(sp, slot0 + k, v.gain > 0.0f ? v.file : std::string(), a);
		}
	}
	int heard() const {
		int n = 0;
		for (const Voice& v : voices)
			n += v.used && !v.fading && v.gain > 0.01f;
		return n;
	}
	void stop(SoundPlayer* sp) {
		for (int k = 0; k < COUNT; k++) {
			voices[k] = Voice();
			SetLoop(sp, slot0 + k, std::string(), SoundPlayer::AmbientVoice());
		}
	}
};
PointVoices<RAPIDS_HEARD> g_rapidVoices(SLOT_RAPIDS);
PointVoices<FIRES_HEARD> g_fireVoices(SLOT_FIRE);
PointVoices<IDLE_HEARD> g_idleVoices(SLOT_IDLE);

// the rapids: the sloped rivers' white water (SlopedRapids over 0.3), merged within 30 m
struct RapidSpot { Vector3 pos; float strength; };
std::vector<RapidSpot> g_rapids;
const Terrain* g_rapidsTerrain = nullptr;

void FindRapids(const Terrain* terrain)
{
	g_rapids.clear();
	g_rapidsTerrain = terrain;
	for (int tz = 0; tz < terrain->height; tz++)
		for (int tx = 0; tx < terrain->width; tx++) {
			const Terrain::Tile* t = terrain->getTile(tx, tz);
			if (!t || !t->slopedWater)
				continue;
			const float white = SlopedRapids(terrain, tx, tz);
			if (white < 0.3f)
				continue;
			const float x = (tx - terrain->edge + 0.5f) * 5.0f, z = (tz - terrain->edge + 0.5f) * 5.0f;
			const Vector3 at(x, terrain->waterSurfaceAt(x, z, t) + 1.0f, z);
			bool merged = false;
			for (RapidSpot& r : g_rapids)
				if ((r.pos - at).sqlen3() < 30.0f * 30.0f) {
					const float total = r.strength + white;
					r.pos = r.pos + (at - r.pos) * (white / total);
					r.strength = total;
					merged = true;
					break;
				}
			if (!merged)
				g_rapids.push_back({ at, white });
		}
	if (!g_rapids.empty())
		printf("Ambience: %zu rapids\n", g_rapids.size());
}

// ---- the objects round the listener (fires, buildings, markers), twice a second -----------------

struct IdleSound { std::string file; float refDist, maxDist; };

// The buildings' and the sound markers' own sounds: the game set's scripts give them as an
// "On_Idle" sound tag (the forge's, the church's ...), but the game set never declares that tag,
// so the lines come to nothing (the original most likely never played them). The same files by
// the blueprint's name instead (a game set declaring On_Idle has its own used first). Paths under
// Sounds\; refDist m.
struct NamedSound { const char* name; const char* file; float refDist; };
const NamedSound IDLE_BY_NAME[] = {
	{ "Blacksmith", "Ambient\\ambient_forge_1.wav", 15 }, { "Saw Mill", "Ambient\\ambient_sawmill.wav", 15 },
	{ "Dock", "Background Sounds\\ambient_dock_2.wav", 20 }, { "Cathedral", "Ambient\\ambient_church_1.wav", 30 },
	{ "Church", "Ambient\\ambient_church_2.wav", 25 }, { "Scriptorium", "Ambient\\ambient_church_2.wav", 15 },
	{ "Monastery", "Ambient\\ambient_cathedral_chant_1.wav", 20 }, { "Holy Chapter", "Ambient\\ambient_cathedral_chant_1.wav", 20 },
	{ "Temple", "Ambient\\ambient_temple_1.wav", 20 }, { "Henge", "Ambient\\ambient_henge.wav", 20 },
	{ "Alchemist", "Ambient\\ambient_alchemist.wav", 15 }, { "Village", "Ambient\\ambient_village.wav", 25 },
	// the game set's ambient sound markers (Sounds\Ambient Sound Markers.cpp), placed by map makers
	{ "Ambient Birds", "Background Sounds\\ambient_background_birds_1.wav", 25 }, { "Ambient River", "Background Sounds\\ambient_river_1.wav", 20 },
	{ "Ambient Country", "Background Sounds\\ambient_country_1.wav", 25 }, { "Ambient Dock", "Background Sounds\\ambient_dock_2.wav", 20 },
	{ "Ambient Fire", "Burning\\burn_big_1.wav", 20 }, { "lapping water", "Background Sounds\\ambient_gentle_lapping_water.wav", 20 },
};
IdleSound IdleByName(const GameObjBlueprint* bp)
{
	const std::string& n = bp->name;
	if (n.find("Foundation") != std::string::npos || n.find("Ruin") != std::string::npos)
		return {};
	for (const NamedSound& ns : IDLE_BY_NAME)
		if (n.find(ns.name) != std::string::npos)
			return { ns.file, ns.refDist, 0.0f };
	return {};
}
std::unordered_map<uint64_t, IdleSound> g_idleCache; // per blueprint and subtype ("" none)
struct ObjectScan {
	std::vector<Vector3> fires;           // the wildfires' burning patches
	std::vector<PointCandidate> idle;     // the buildings' and markers' own sounds
	int buildings = 0;                    // buildings near the focus
	Vector3 buildingsCentre;
	bool church = false;                  // a church, cathedral, monastery or chapter among them
	bool idleNearSettlement = false;      // one of their own sounds heard there
	int withIdle = 0;                     // (tests) objects round with a sound of their own, heard or not
	float nearestIdle = -1.0f, nearestReach = 0.0f;
};
ObjectScan g_scan;
double g_nextScan = 0.0;

void ScanObjects(Client* client)
{
	ObjectScan sc;
	const GameSet* gs = client->gameSet.get();
	const int onIdle = gs ? gs->soundTags.names.getIndex("On_Idle") : -1;
	const float near2 = 600.0f * 600.0f;
	const float settleR = std::max(150.0f, g_survey.radius);
	Vector3 bsum;
	for (const auto& [id, o] : client->idmap) {
		if (!o || !o->blueprint || (o->flags & CommonGameObject::fTerminated))
			continue;
		const Vector3 d = o->position - g_ear;
		if (d.x * d.x + d.z * d.z > near2)
			continue;
		const GameObjBlueprint* bp = o->blueprint;
		if (bp->bpClass == Tags::GAMEOBJCLASS_CONTAINER && bp->name.find("Burning Object") != std::string::npos) {
			sc.fires.push_back(o->position);
			continue;
		}
		if (bp->bpClass == Tags::GAMEOBJCLASS_BUILDING) {
			const Vector3 f = o->position - g_hearAt;
			if (f.x * f.x + f.z * f.z < settleR * settleR) {
				sc.buildings++;
				bsum = bsum + o->position;
				const std::string& n = bp->name;
				if (n.find("Church") != std::string::npos || n.find("Cathedral") != std::string::npos ||
					n.find("Monastery") != std::string::npos || n.find("Chapter") != std::string::npos)
					sc.church = true;
			}
		}
		const uint64_t ck = ((uint64_t)(uintptr_t)bp << 8) ^ (uint64_t)(o->subtype & 0xFF);
		auto it = g_idleCache.find(ck);
		if (it == g_idleCache.end()) {
			std::string path; float refDist = 0, maxDist = 0;
			if (onIdle >= 0)
				std::tie(path, refDist, maxDist) = bp->getSound(onIdle, o->subtype);
			IdleSound is = path.empty() ? IdleByName(bp) : IdleSound{ path, refDist, maxDist };
			if (is.maxDist <= 0.0f)
				is.maxDist = 12.0f * is.refDist; // (heard to a twelfth)
			it = g_idleCache.emplace(ck, is).first;
		}
		const IdleSound& is = it->second;
		if (is.file.empty())
			continue;
		const float reach = is.maxDist > 0.0f ? is.maxDist : 150.0f;
		const float dist = std::sqrt(d.sqlen3());
		sc.withIdle++;
		if (sc.nearestIdle < 0.0f || dist < sc.nearestIdle) {
			sc.nearestIdle = dist;
			sc.nearestReach = reach;
		}
		if (dist > reach * 1.2f)
			continue;
		const float ref = std::max(is.refDist, 8.0f);
		sc.idle.push_back({ (uint64_t)id, SOUNDS + is.file, o->position + Vector3(0, 2, 0), 0.9f, ref, ref / (ref + dist) });
	}
	if (sc.buildings > 0)
		sc.buildingsCentre = bsum * (1.0f / sc.buildings);
	for (const PointCandidate& c : sc.idle)
		if (sc.buildings > 0 && (c.pos - sc.buildingsCentre).sqlen3() < 90.0f * 90.0f)
			sc.idleNearSettlement = true;
	g_scan = std::move(sc);
}

// a fight near the focus (the chronicle's battles, sieges and raids going on)
bool FightNear(const Client* client, const GameChronicle* chronicle)
{
	if (!chronicle)
		return false;
	const float now = (float)client->timeManager.currentTime;
	for (const GameChronicle::Event& e : chronicle->events) {
		if (!e.fight() || e.endTime < now - 3.0f)
			continue;
		const Vector3 d = e.lastPosition - g_hearAt;
		if (d.x * d.x + d.z * d.z < (g_survey.radius + 150.0f) * (g_survey.radius + 150.0f))
			return true;
	}
	return false;
}

// one-shots: when each kind may call again
double g_nextBird = 0.0, g_nextCrow = 0.0, g_nextCrash = 0.0, g_nextCrackle = 0.0, g_nextChop = 0.0;
double g_nextGull = 0.0, g_nextWolf = 0.0, g_nextSheep = 0.0, g_nextOwl = 0.0, g_nextWoodpecker = 0.0, g_nextDuck = 0.0;
int g_bellDay = -1;

void PlayAt(SoundPlayer* sp, const std::string& file, const Vector3& at, float gain, float refDist, float lowpass)
{
	if (g_testPrint && file.find("Ambient\\") != std::string::npos &&
		(file.find("gull") != std::string::npos || file.find("wolf") != std::string::npos || file.find("sheep") != std::string::npos || file.find("owl_") != std::string::npos || file.find("woodpecker") != std::string::npos || file.find("duck_") != std::string::npos))
		printf("AMBIENCE call %s at %.0f m, gain %.2f\n", file.substr(file.rfind('\\') + 1).c_str(), std::sqrt((at - g_ear).sqlen3()), gain);
	SoundPlayer::AmbientVoice v;
	v.pos = at;
	v.refDist = refDist;
	v.rolloff = 1.0f;
	// its group's own volume, by what it is
	auto has = [&](const char* n) { return file.find(n) != std::string::npos; };
	const char* group = has("wave_crash") ? "ambienceWater" : has("fire_crackle") || has("Burning\\") ? "ambienceFire"
		: has("sheep") || has("Peasants\\") || has("bell") ? "ambienceSettlements" : "ambienceWildlife";
	v.gain = gain * AmbienceVolume(group);
	v.lowpass = lowpass;
	v.pitch = Random(0.94f, 1.06f);
	if (!g_settings.value("sound3D", true))
		v.atListener = true;
	sp->playAmbientSound(file, v);
}

// somewhere among a bed's samples: near its middle, spread over the radius
Vector3 AroundBed(const Client* client, int bed)
{
	const float r = g_survey.radius * 0.5f;
	Vector3 p = g_survey.centre[bed] + Vector3(Random(-r, r), 0.0f, Random(-r, r));
	p.y = client->terrain->getHeight(p.x, p.z) + Random(2.0f, 12.0f);
	return p;
}

struct WorldMix { float sea, seaS, lake, river, forest, fields, crickets, insects, cicadas, sand, rain, settlement; };
WorldMix g_mix{};

// the map's regions: the chronicle's (the timeline's), else our own copy (the chronicle is
// worked out only while its panel is drawn): the host's, or made from the map once
MapRegions g_ownRegions;
const Terrain* g_ownRegionsTerrain = nullptr;
int g_ownRegionsSerial = -1;
bool g_ownRegionsTried = false; // (made once a map, whatever came of it)
const MapRegions* Regions(Client* client, const GameChronicle* chronicle)
{
	if (chronicle && chronicle->regions.ready())
		return &chronicle->regions;
	if (g_ownRegionsTerrain != client->terrain || g_ownRegionsSerial != client->hostRegionsSerial) {
		g_ownRegions = MapRegions();
		g_ownRegionsTerrain = client->terrain;
		g_ownRegionsSerial = client->hostRegionsSerial;
		g_ownRegionsTried = false;
		if (!client->hostRegions.empty())
			g_ownRegions.fromText(client->hostRegions);
	}
	if (!g_ownRegions.ready() && !g_ownRegionsTried && client->timeManager.currentTime > 5.0) {
		g_ownRegionsTried = true;
		g_ownRegions.build(client);
	}
	return g_ownRegions.ready() ? &g_ownRegions : nullptr;
}

void UpdateWorld(SoundPlayer* sp, Client* client, const GameChronicle* chronicle, float dt, float zoomOut)
{
	const double now = NowSeconds();
	const EnvironmentView& env = g_environment;
	const bool water = AmbienceOn("ambienceWater"), wildlife = AmbienceOn("ambienceWildlife"),
		rainOn = AmbienceOn("ambienceRain"), fireOn = AmbienceOn("ambienceFire"), settlements = AmbienceOn("ambienceSettlements"),
		windOn = AmbienceOn("ambienceWind");
	if (now >= g_nextSurvey) {
		g_nextSurvey = now + 0.2;
		SurveyAround(client, Regions(client, chronicle), zoomOut);
	}
	if (now >= g_nextScan) {
		g_nextScan = now + 0.5;
		ScanObjects(client);
	}
	if (g_rapidsTerrain != client->terrain) {
		FindRapids(client->terrain);
		g_idleCache.clear(); // (a new map: perhaps another game set)
	}
	const Survey& sv = g_survey;
	if (sv.ready)
		GlideBeds(dt);
	// snow and fog muffle everything a little (as the wind)
	const float muffle = env.active ? std::clamp(1.0f - 0.35f * env.snowShown - 0.2f * env.fog, 0.35f, 1.0f) : 1.0f;
	const float daylight = env.active ? env.sun.daylight : 1.0f;
	const float night = 1.0f - Smoothstep(0.05f, 0.35f, daylight);
	const float hour = env.active ? env.dayFraction * 24.0f : 12.0f;
	const SeasonWeights season = env.active ? Seasons(env.yearFraction) : SeasonWeights{ 0.5f, 0.5f, 0.0f, 0.0f };
	const float temperature = env.active ? env.temperatureC : 15.0f;
	const float rain = env.active ? std::max(env.rainShown, env.rain) : 0.0f;
	const float heavy = env.active && (env.weather == WEATHER_HEAVY_RAIN || env.weather == WEATHER_THUNDERSTORM) ? 1.0f : Smoothstep(0.55f, 0.9f, rain);
	const float snowGround = env.active ? env.snowCover : 0.0f;
	const float flow = WaterfallFlow(env) > 0.0f ? std::clamp(env.flow, 0.3f, 2.0f) : 0.0f;
	const float windSpeed = g_wind.on ? g_wind.speed * std::max(g_wind.gust, 0.3f) : 3.0f;
	// fighting near: the wildlife quiet within seconds, back after half a minute of calm
	const bool fight = FightNear(client, chronicle);
	g_wildlife += ((fight ? 0.15f : 1.0f) - g_wildlife) * std::min(1.0f, dt / (fight ? 3.0f : 30.0f));
	// zoomed out: the broad beds, fewer one-shots
	const float detail = 1.0f - 0.6f * zoomOut;

	// ---- water
	float seaS = 0.0f;
	{
		float hs = 0.0f, tp = 0.0f;
		WindSeaState(std::max(windSpeed, 0.5f), OFFSHORE_FETCH, hs, tp);
		const float onshore = std::max(0.0f, g_wind.on ? g_wind.dir.x * sv.landward.x + g_wind.dir.z * sv.landward.z : 0.5f);
		seaS = hs * (0.4f + 0.6f * onshore);
		if (g_tide.on && g_tide.rate[std::clamp(sv.seaRegion, 0, 7)] > 0.0f)
			seaS *= 1.1f; // (the flood tide: a little more surf)
		const float shore = water ? sv.share[BED_SEA_SHORE] : 0.0f;
		const float lap = shore * (1.0f - Smoothstep(0.3f, 1.0f, seaS)) * (0.6f + 0.4f * (1.0f - zoomOut));
		const float waves = shore * Smoothstep(0.15f, 0.8f, seaS) * (1.0f - 0.5f * Smoothstep(1.5f, 3.0f, seaS));
		const float surf = shore * Smoothstep(1.0f, 2.5f, seaS);
		g_seaLap.update(sp, dt, 0.9f * lap, BedVoice(BED_SEA_SHORE, muffle));
		g_seaWaves.update(sp, dt, 1.1f * waves, BedVoice(BED_SEA_SHORE, muffle));
		g_seaSurf.update(sp, dt, 2.3f * surf * (0.7f + 0.3f * zoomOut), BedVoice(BED_SEA_SHORE, muffle));
		// in a gale: the storm's continuous roar under the breakers
		g_seaStorm.update(sp, dt, 1.4f * shore * Smoothstep(2.2f, 4.0f, seaS), BedVoice(BED_SEA_SHORE, muffle));
		// over open water: a low swell
		SoundPlayer::AmbientVoice open = BedVoice(BED_OPEN_SEA, muffle * 0.5f);
		open.pitch = 0.8f;
		g_openSea.update(sp, dt, water ? 0.5f * sv.share[BED_OPEN_SEA] * (0.3f + Smoothstep(0.3f, 2.0f, hs)) : 0.0f, open);
		// waves crashing on a rough shore, one a wave's period or so
		if (surf > 0.2f && now >= g_nextCrash) {
			g_nextCrash = now + std::max(tp, 4.0f) * Random(0.6f, 1.3f) / std::max(0.5f, detail);
			PlayAt(sp, AMBIENT + "wave_crash_" + std::to_string(1 + (int)Random(0.0f, 7.999f)) + ".wav",
				AroundBed(client, BED_SEA_SHORE), 1.2f * surf, 40.0f, muffle);
		}
		// a lake: lapping by its own small sea, never surf
		float lhs = 0.0f, ltp = 0.0f;
		WindSeaState(std::max(windSpeed, 0.5f), LAKE_EDGE_FETCH, lhs, ltp);
		g_lake.update(sp, dt, water ? 0.8f * sv.share[BED_LAKE_SHORE] * (0.5f + 0.5f * Smoothstep(0.05f, 0.4f, lhs)) : 0.0f, BedVoice(BED_LAKE_SHORE, muffle));
		// rivers by their flow
		SoundPlayer::AmbientVoice rv = BedVoice(BED_RIVER, muffle);
		rv.pitch = std::clamp(0.92f + 0.06f * flow, 0.9f, 1.05f);
		g_river.update(sp, dt, water ? 0.9f * sv.share[BED_RIVER] * std::sqrt(flow) : 0.0f, rv);
		g_mix.sea = shore; g_mix.seaS = seaS; g_mix.lake = sv.share[BED_LAKE_SHORE]; g_mix.river = sv.share[BED_RIVER];
	}
	// the rapids
	{
		std::vector<PointCandidate> c;
		if (water && flow > 0.0f)
			for (size_t i = 0; i < g_rapids.size(); i++) {
				const RapidSpot& r = g_rapids[i];
				const float p = std::min(r.strength, 6.0f) * flow;
				const float reach = 15.0f + 12.0f * std::sqrt(p);
				const float d = std::sqrt((r.pos - g_ear).sqlen3());
				if (d > 700.0f)
					continue;
				c.push_back({ (uint64_t)i, (p > 2.5f ? BACKGROUND + "ambient_river_3.wav" : AMBIENT + "rapids.wav"), r.pos,
					std::clamp(0.5f + 0.35f * std::sqrt(p), 0.4f, 1.6f), reach, p * reach / (reach + d), std::clamp(1.04f - 0.02f * p, 0.92f, 1.04f) });
			}
		g_rapidVoices.choose(std::move(c));
		g_rapidVoices.update(sp, dt, muffle);
	}

	// ---- the land
	// rain: in light rain about half the birds still call, in heavy rain or a thunderstorm none
	const float wetQuiet = (1.0f - 0.5f * Smoothstep(0.05f, 0.4f, rain)) * (1.0f - heavy);
	const float quiet = g_wildlife * wetQuiet * (1.0f - 0.7f * Smoothstep(0.2f, 0.6f, snowGround));
	{
		// the forest's birds by day, the dawn chorus, few in winter
		const float dawn = 1.0f + 0.7f * std::exp(-((hour - (env.active ? env.sun.sunrise : 6.0f)) * (hour - (env.active ? env.sun.sunrise : 6.0f))) / 1.2f);
		const float birdSeason = 1.0f * season.spring + 0.8f * season.summer + 0.5f * season.autumn + 0.15f * season.winter;
		const float birds = wildlife ? (1.0f - night) * birdSeason * dawn * quiet : 0.0f;
		const float forest = sv.share[BED_FOREST] + 0.3f * sv.share[BED_MARSH] + 0.2f * sv.share[BED_FIELDS];
		g_forest.update(sp, dt, 0.9f * birds * std::min(1.0f, forest * 1.6f), BedVoice(BED_FOREST, muffle));
		// the fields' country sound, spring to autumn by day
		const float country = wildlife ? (1.0f - night) * (season.spring + season.summer + 0.6f * season.autumn) * quiet : 0.0f;
		g_fields.update(sp, dt, 0.8f * country * std::min(1.0f, (sv.share[BED_FIELDS] + 0.5f * sv.share[BED_MARSH]) * 1.5f), BedVoice(BED_FIELDS, muffle));
		// the summer's insects by day (warm), cicadas in the heat, crickets on warm nights
		const float warm = Smoothstep(14.0f, 22.0f, temperature), hot = Smoothstep(25.0f, 31.0f, temperature);
		const float green = sv.share[BED_FIELDS] + sv.share[BED_FOREST] * 0.6f + sv.share[BED_MARSH];
		// (insects fall silent as soon as it rains: no chirping or buzzing in the rain)
		const float dry = 1.0f - Smoothstep(0.03f, 0.2f, rain);
		const float insects = wildlife ? (1.0f - night) * warm * (season.summer + 0.4f * season.spring + 0.4f * season.autumn) * quiet * dry : 0.0f;
		g_insects.update(sp, dt, 0.8f * insects * std::min(1.0f, green * 1.5f) * detail, BedVoice(BED_FIELDS, muffle));
		const int climate = client->environmentActive ? client->environmentSettings.climateClass : CLIMATE_CLASSIC;
		const bool hotClimate = climate == CLIMATE_MEDITERRANEAN || climate == CLIMATE_STEPPE || climate == CLIMATE_DESERT ||
			climate == CLIMATE_RIVER_OASIS || climate == CLIMATE_MONSOON || climate == CLIMATE_RAINFOREST;
		const float heat = std::max(hot, env.active && env.weather == WEATHER_HEATWAVE ? 1.0f : 0.0f) * (hotClimate ? 1.0f : 0.5f);
		const float cicadas = wildlife ? (1.0f - night) * heat * season.summer * quiet * dry : 0.0f;
		g_cicadas.update(sp, dt, 0.5f * cicadas * std::min(1.0f, (sv.share[BED_FOREST] + sv.share[BED_FIELDS]) * 1.5f) * detail, BedVoice(BED_FOREST, muffle));
		const float mild = Smoothstep(9.0f, 16.0f, temperature);
		const float crickets = wildlife ? night * mild * (1.0f - season.winter) * quiet * dry : 0.0f;
		g_crickets.update(sp, dt, 0.5f * crickets * std::min(1.0f, green * 1.5f) * detail, BedVoice(BED_FIELDS, muffle));
		// blown sand in a desert's strong wind
		g_sand.update(sp, dt, windOn ? 0.7f * sv.share[BED_DESERT] * Smoothstep(7.0f, 16.0f, windSpeed) * (1.0f - rain) : 0.0f, BedVoice(BED_DESERT, muffle));
		g_mix.forest = birds; g_mix.fields = country; g_mix.insects = insects; g_mix.cicadas = cicadas; g_mix.crickets = crickets;
		g_mix.sand = sv.share[BED_DESERT];
		// one-shots: a bird calling in the woods, a raven over the mountains
		if (wildlife && now >= g_nextBird) {
			g_nextBird = now + Random(4.0f, 12.0f) / std::max(0.2f, detail);
			if (birds > 0.1f && forest > 0.15f) {
				static const int calls[] = { 1, 2, 3, 5, 8, 9, 12, 20 };
				PlayAt(sp, BACKGROUND + "ambient_bird_" + std::to_string(calls[(int)Random(0.0f, 7.999f)]) + ".wav",
					AroundBed(client, BED_FOREST), 0.8f * birds, 25.0f, muffle);
			}
		}
		if (wildlife && now >= g_nextCrow) {
			g_nextCrow = now + Random(8.0f, 25.0f) / std::max(0.2f, detail);
			const float ravens = sv.share[BED_MOUNTAINS];
			if (ravens > 0.15f && (1.0f - night) > 0.3f && rain < 0.5f)
				PlayAt(sp, AMBIENT + "crow_" + std::to_string(1 + (int)Random(0.0f, 9.999f)) + ".wav", AroundBed(client, BED_MOUNTAINS) + Vector3(0, 20, 0),
					0.7f * g_wildlife, 40.0f, muffle);
		}
		// skylarks singing high over open fields, spring and early summer, by day in fair weather
		const float larks = wildlife ? (1.0f - night) * (season.spring + 0.6f * season.summer) * quiet * (1.0f - Smoothstep(8.0f, 14.0f, windSpeed)) : 0.0f;
		SoundPlayer::AmbientVoice lv = BedVoice(BED_FIELDS, muffle);
		lv.pos.y += 25.0f;
		g_skylarks.update(sp, dt, 0.45f * larks * Smoothstep(0.1f, 0.5f, sv.share[BED_FIELDS]) * detail, lv);
		// frogs croaking at marshes and still water, from dusk through warm nights, spring and summer
		const float dusk = 1.0f - Smoothstep(0.2f, 0.6f, daylight);
		const float wet = water ? sv.share[BED_MARSH] + 0.6f * sv.share[BED_LAKE_SHORE] + 0.3f * sv.share[BED_RIVER] : sv.share[BED_MARSH];
		const float frogs = wildlife ? dusk * Smoothstep(8.0f, 15.0f, temperature) * (season.spring + season.summer + 0.3f * season.autumn) *
			g_wildlife * (1.0f - 0.7f * Smoothstep(0.2f, 0.6f, snowGround)) : 0.0f;
		g_frogs.update(sp, dt, 0.6f * frogs * Smoothstep(0.05f, 0.35f, wet), BedVoice(sv.share[BED_MARSH] >= 0.6f * sv.share[BED_LAKE_SHORE] ? BED_MARSH : BED_LAKE_SHORE, muffle));
		// gulls over a sea shore (a few over a big lake), by day, not in a storm
		if (wildlife && now >= g_nextGull) {
			g_nextGull = now + Random(5.0f, 16.0f) / std::max(0.2f, detail);
			const float sea = water ? sv.share[BED_SEA_SHORE] + 0.4f * sv.share[BED_OPEN_SEA] : 0.0f;
			const float lake = water ? 0.3f * sv.share[BED_LAKE_SHORE] : 0.0f;
			if ((1.0f - night) > 0.3f && rain < 0.6f && heavy < 0.5f && windSpeed < 18.0f && Random(0.0f, 1.0f) < std::min(1.0f, 2.0f * (sea + lake))) {
				const float r = Random(0.0f, 1.0f);
				const std::string file = r < 0.15f ? "gulls_1.wav" : r < 0.3f ? "gulls_2.wav" : "gull_call.wav";
				PlayAt(sp, AMBIENT + file, AroundBed(client, sea >= lake ? BED_SEA_SHORE : BED_LAKE_SHORE) + Vector3(0, Random(8.0f, 30.0f), 0),
					0.8f * g_wildlife, 30.0f, muffle);
			}
		}
		// ducks on lakes, marshes and slow rivers by day, spring to autumn (not on ice, not in a storm)
		if (wildlife && now >= g_nextDuck) {
			g_nextDuck = now + Random(15.0f, 40.0f) / std::max(0.3f, detail);
			const float pond = water ? sv.share[BED_LAKE_SHORE] + sv.share[BED_MARSH] + 0.4f * sv.share[BED_RIVER] : 0.0f;
			const float duckSeason = season.spring + season.summer + 0.7f * season.autumn + 0.2f * season.winter;
			if ((1.0f - night) > 0.4f && rain < 0.7f && heavy < 0.5f && windSpeed < 15.0f && pond > 0.1f &&
				Random(0.0f, 1.0f) < std::min(1.0f, 1.5f * pond) * duckSeason * g_wildlife) {
				const int bed = sv.share[BED_LAKE_SHORE] >= sv.share[BED_MARSH] ? (sv.share[BED_LAKE_SHORE] >= 0.4f * sv.share[BED_RIVER] ? BED_LAKE_SHORE : BED_RIVER) : BED_MARSH;
				Vector3 at = AroundBed(client, bed);
				at.y = std::max(client->terrain->getHeight(at.x, at.z), g_survey.centre[bed].y) + 0.5f; // (on the water)
				PlayAt(sp, AMBIENT + "duck_" + std::to_string(1 + (int)Random(0.0f, 8.999f)) + ".wav", at, 0.5f, 20.0f, muffle);
			}
		}
		// a woodpecker drumming in the woods by day, most in spring (its drumming season), not in rain
		if (wildlife && now >= g_nextWoodpecker) {
			g_nextWoodpecker = now + Random(15.0f, 45.0f) / ((0.3f + season.spring + 0.4f * season.summer + 0.2f * season.autumn) * std::max(0.3f, detail));
			if (birds > 0.15f && sv.share[BED_FOREST] > 0.2f && Random(0.0f, 1.0f) < std::min(1.0f, 1.5f * sv.share[BED_FOREST]))
				PlayAt(sp, AMBIENT + "woodpecker_" + std::to_string(1 + (int)Random(0.0f, 5.999f)) + ".wav",
					AroundBed(client, BED_FOREST) + Vector3(0, Random(3.0f, 10.0f), 0), 0.55f, 25.0f, muffle);
		}
		// an owl hooting in the woods at night, all year (most in autumn and winter), not in rain
		if (wildlife && now >= g_nextOwl) {
			g_nextOwl = now + Random(12.0f, 40.0f) / ((0.7f + 0.3f * (season.autumn + season.winter)) * std::max(0.3f, detail));
			const float woods = sv.share[BED_FOREST] + 0.3f * sv.share[BED_FIELDS];
			if (night > 0.6f && rain < 0.3f && woods > 0.15f && g_wildlife > 0.5f && Random(0.0f, 1.0f) < std::min(1.0f, 2.0f * woods))
				PlayAt(sp, AMBIENT + "owl_" + std::to_string(1 + (int)Random(0.0f, 3.999f)) + ".wav",
					AroundBed(client, sv.share[BED_FOREST] > 0.05f ? BED_FOREST : BED_FIELDS) + Vector3(0, Random(4.0f, 12.0f), 0), 0.6f, 25.0f, muffle);
		}
		// a wolf howling far off in the woods or hills at night, more in winter; not in hot lands
		const bool wolfLand = !(climate == CLIMATE_DESERT || climate == CLIMATE_RIVER_OASIS || climate == CLIMATE_RAINFOREST ||
			climate == CLIMATE_MONSOON || climate == CLIMATE_MEDITERRANEAN);
		if (wildlife && now >= g_nextWolf) {
			g_nextWolf = now + Random(50.0f, 160.0f) / (0.6f + season.winter + 0.3f * season.autumn);
			const float wild = sv.share[BED_FOREST] + sv.share[BED_MOUNTAINS] + 0.5f * sv.share[BED_MARSH];
			if (wolfLand && night > 0.7f && rain < 0.4f && wild > 0.2f && g_wildlife > 0.5f) {
				// (somewhere out beyond the woods, a few hundred metres off)
				Vector3 toward = g_survey.centre[sv.share[BED_FOREST] >= sv.share[BED_MOUNTAINS] ? BED_FOREST : BED_MOUNTAINS] - g_ear;
				toward.y = 0.0f;
				const float a = std::atan2(toward.z, toward.x) + Random(-0.8f, 0.8f), d = Random(250.0f, 450.0f);
				Vector3 at = g_ear + Vector3(std::cos(a) * d, 0.0f, std::sin(a) * d);
				at.y = client->terrain->getHeight(at.x, at.z) + 2.0f;
				PlayAt(sp, AMBIENT + "wolf_" + std::to_string(1 + (int)Random(0.0f, 2.999f)) + ".wav", at, 1.0f, 90.0f, muffle * 0.75f);
			}
		}
	}

	// ---- rain at the listener
	{
		SoundPlayer::AmbientVoice v;
		v.atListener = true;
		v.lowpass = muffle;
		g_rainLight.update(sp, dt, rainOn ? 0.8f * rain * (1.0f - heavy) * (0.7f + 0.3f * (1.0f - zoomOut)) : 0.0f, v);
		g_rainHeavy.update(sp, dt, rainOn ? 1.0f * rain * heavy : 0.0f, v);
		g_mix.rain = rain;
	}

	// ---- fire fronts: the burning patches clustered within 40 m, one fire each, and crackles
	{
		struct Front { Vector3 sum; int count = 0; };
		std::vector<Front> fronts;
		for (const Vector3& f : g_scan.fires) {
			Front* into = nullptr;
			for (Front& fr : fronts)
				if ((fr.sum * (1.0f / fr.count) - f).sqlen3() < 40.0f * 40.0f) { into = &fr; break; }
			if (!into) { fronts.emplace_back(); into = &fronts.back(); }
			into->sum = into->sum + f;
			into->count++;
		}
		std::vector<PointCandidate> c;
		for (size_t i = 0; i < fronts.size(); i++) {
			const Vector3 at = fronts[i].sum * (1.0f / fronts[i].count) + Vector3(0, 2, 0);
			const float d = std::sqrt((at - g_ear).sqlen3());
			const float reach = 25.0f + 6.0f * std::sqrt((float)fronts[i].count);
			// (a front keeps its fire while it moves: its key from where it is, coarsely)
			const uint64_t key = ((uint64_t)(uint32_t)(int)std::floor(at.x / 80.0f) << 32) | (uint32_t)(int)std::floor(at.z / 80.0f);
			// (a big front, many patches burning together, roars: a CC0 recording of a house fire,
			// ~6 dB louder than the original's fire loops, so a little lower)
			static const int big[] = { 1, 3, 4, 5, 7, 8, 9, 10 };
			const bool roaring = fronts[i].count >= 6;
			c.push_back({ key, roaring ? AMBIENT + "fire_roar_" + std::to_string(1 + key % 2) + ".wav" : SOUNDS + "Burning\\burn_big_" + std::to_string(big[key % 8]) + ".wav", at,
				std::clamp(0.6f + 0.2f * std::sqrt((float)fronts[i].count), 0.6f, 2.2f) * (roaring ? 0.7f : 1.0f), reach, reach / (reach + d) * fronts[i].count });
		}
		if (!fireOn)
			c.clear();
		g_fireVoices.choose(std::move(c));
		g_fireVoices.update(sp, dt, muffle, 1.0f);
		if (fireOn && !g_scan.fires.empty() && now >= g_nextCrackle) {
			g_nextCrackle = now + Random(0.6f, 2.5f) / std::clamp(std::sqrt((float)g_scan.fires.size()) * 0.5f, 0.5f, 3.0f);
			const Vector3 at = g_scan.fires[(size_t)Random(0.0f, (float)g_scan.fires.size() - 0.001f)];
			if ((at - g_ear).sqlen3() < 350.0f * 350.0f)
				PlayAt(sp, Random(0.0f, 1.0f) < 0.35f ? SOUNDS + "Burning\\burn.wav" : AMBIENT + "fire_crackle_" + std::to_string(1 + (int)Random(0.0f, 3.999f)) + ".wav",
					at + Vector3(0, 1, 0), 0.9f, 15.0f, muffle);
		}
	}

	// ---- the buildings' and markers' own sounds, and the settlement round them
	{
		std::vector<PointCandidate> c = settlements ? g_scan.idle : std::vector<PointCandidate>();
		// (their own loops by the time of day too: the forge and the sawmill quiet at night)
		for (PointCandidate& p : c)
			p.gain *= 0.35f + 0.65f * (1.0f - night);
		g_idleVoices.choose(std::move(c));
		g_idleVoices.update(sp, dt, muffle);
		// the village's murmur where none of the buildings plays its own: by day, in season
		const float busy = (1.0f - 0.9f * night) * (0.6f + 0.4f * season.summer + 0.2f * season.spring - 0.35f * season.winter) * (1.0f - 0.5f * rain);
		const float many = Smoothstep(2.0f, 10.0f, (float)g_scan.buildings);
		const bool fillIn = !g_scan.idleNearSettlement && !fight;
		SoundPlayer::AmbientVoice v;
		v.pos = g_scan.buildingsCentre + Vector3(0, 3, 0);
		v.refDist = 60.0f;
		v.rolloff = 0.8f;
		v.lowpass = muffle * (1.0f - 0.3f * season.winter);
		if (!g_settings.value("sound3D", true))
			v.atListener = true;
		const float settle = settlements && fillIn ? 0.7f * many * busy : 0.0f;
		g_settlement.update(sp, dt, settle, v);
		g_mix.settlement = settle;
		// wood being chopped (more in winter, by day), a church's bell at dusk once a day
		if (settlements && g_scan.buildings > 0 && now >= g_nextChop) {
			g_nextChop = now + Random(15.0f, 40.0f) / (0.5f + season.winter + 0.3f * season.autumn);
			if (night < 0.5f && rain < 0.6f) {
				const Vector3 at = g_scan.buildingsCentre + Vector3(Random(-50.0f, 50.0f), 2.0f, Random(-50.0f, 50.0f));
				PlayAt(sp, SOUNDS + "Peasants\\peasant_chopwood_" + std::to_string(1 + (int)Random(0.0f, 2.999f)) + ".wav", at, 0.6f, 20.0f, muffle);
			}
		}
		// sheep bleating in the pastures round a settlement, by day, spring to autumn
		if (settlements && g_scan.buildings > 0 && now >= g_nextSheep) {
			g_nextSheep = now + Random(8.0f, 25.0f) / std::max(0.3f, detail);
			const float graze = (1.0f - night) * (season.spring + season.summer + 0.7f * season.autumn) * (1.0f - rain);
			if (sv.share[BED_FIELDS] > 0.1f && Random(0.0f, 1.0f) < graze) {
				const float a = Random(0.0f, 6.2831853f), d = Random(40.0f, 100.0f);
				Vector3 at = g_scan.buildingsCentre + Vector3(std::cos(a) * d, 0.0f, std::sin(a) * d);
				at.y = client->terrain->getHeight(at.x, at.z) + 1.0f;
				PlayAt(sp, AMBIENT + "sheep_" + std::to_string(1 + (int)Random(0.0f, 5.999f)) + ".wav", at, 0.6f, 15.0f, muffle);
			}
		}
		const float sunset = env.active ? env.sun.sunset : 18.0f;
		const int dayKey = env.active ? (int)std::floor(env.yearFraction * 1000.0f) : -1;
		if (settlements && g_scan.church && env.active && std::fabs(hour - (sunset - 0.5f)) < 0.25f && g_bellDay != dayKey) {
			g_bellDay = dayKey;
			PlayAt(sp, SOUNDS + "Building Identifiers\\church_bell_1.wav", g_scan.buildingsCentre + Vector3(0, 10, 0), 1.0f, 60.0f, muffle);
		}
	}
}

void PrintWorld()
{
	printf("AMBIENCE survey r %.0f m (regions %s; ear %.0f m above the focus):", g_survey.radius, g_survey.regions ? "yes" : "no", g_ear.y - g_focus.y);
	for (int b = 0; b < BED_COUNT; b++)
		if (g_survey.share[b] > 0.005f)
			printf(" %s %.2f", BED_NAMES[b], g_survey.share[b]);
	printf("; sea state %.2f\n", g_mix.seaS);
	printf("AMBIENCE beds:");
	const char* names[] = { "sea lap", "sea waves", "surf", "open sea", "lake", "river", "forest birds", "country", "crickets", "insects", "cicadas", "sand", "rain light", "rain heavy", "village", "skylarks", "frogs", "storm surf" };
	static_assert(std::size(names) == std::size(g_worldLayers), "a name for each bed");
	for (size_t i = 0; i < std::size(g_worldLayers); i++)
		if (g_worldLayers[i]->gain > 0.005f)
			printf(" %s %.2f", names[i], g_worldLayers[i]->gain);
	printf("; with sounds of their own %d (nearest %.0f m, reach %.0f m)", g_scan.withIdle, g_scan.nearestIdle, g_scan.nearestReach);
	printf("; rapids %d of %zu, fires %d (%zu patches), buildings' own %d of %zu, buildings %d, wildlife %.2f\n",
		g_rapidVoices.heard(), g_rapids.size(), g_fireVoices.heard(), g_scan.fires.size(), g_idleVoices.heard(), g_scan.idle.size(), g_scan.buildings, g_wildlife);
}

} // namespace

bool AmbienceOn(const char* key)
{
	return g_renderSettings.ambienceVolume > 0.0f && g_settings.value(key, true);
}

float AmbienceVolume(const char* key)
{
	return std::clamp(g_settings.value(std::string(key) + "Volume", 1.0f), 0.0f, 2.0f);
}

void AmbientThunder(const Vector3& strike)
{
	if (!AmbienceOn("ambienceThunder") || !g_focusKnown)
		return;
	// sound takes about 3 seconds a kilometre: from the listener (the camera), as it would hear it
	Vector3 d = strike - g_ear;
	const float distance = std::sqrt(d.sqlen3());
	d = distance > 1.0f ? d * (1.0f / distance) : Vector3(0, 1, 0);
	if (g_thunder.size() < 8)
		g_thunder.push_back({ NowSeconds() + distance / 343.0f, d, distance });
}

void AmbientCloudThunder(const Vector3& flash)
{
	if (!AmbienceOn("ambienceThunder") || !g_focusKnown || g_thunder.size() >= 8)
		return;
	// a rumble without a clap, muffled by the cloud (as from 2.5 km at least), heard as long after
	// the flash as the sound takes from there; the storm's next grumble of its own waits for it
	Vector3 d = flash - g_ear;
	const float distance = std::sqrt(d.sqlen3());
	d = distance > 1.0f ? d * (1.0f / distance) : Vector3(0, 1, 0);
	const double now = NowSeconds();
	Thunder t{ now + distance / 343.0f, d, std::max(distance, 2500.0f) };
	t.clap = false;
	g_thunder.push_back(t);
	g_nextRumble = now + Random(30.0f, 60.0f);
}

std::string AmbientDebugText()
{
	auto num = [](double v, int digits = 2) { return LocalNumber(v, digits); };
	const std::string places[BED_COUNT] = { Tr("dev.amb.sea-shore", "sea shore"), Tr("dev.amb.lake-shore", "lake shore"), Tr("dev.amb.river", "river"), Tr("dev.amb.open-sea", "open sea"),
		Tr("dev.amb.forest", "forest"), Tr("dev.amb.fields", "fields"), Tr("dev.amb.mountains", "mountains"), Tr("dev.amb.marsh", "marsh"), Tr("dev.amb.desert", "desert") };
	const std::string names[] = { Tr("dev.amb.sea-lap", "sea lap"), Tr("dev.amb.sea-waves", "sea waves"), Tr("dev.amb.surf", "surf"), Tr("dev.amb.open-sea", "open sea"), Tr("dev.amb.lake", "lake"),
		Tr("dev.amb.river", "river"), Tr("dev.amb.forest-birds", "forest birds"), Tr("dev.amb.country", "country"), Tr("dev.amb.crickets", "crickets"), Tr("dev.amb.insects", "insects"),
		Tr("dev.amb.cicadas", "cicadas"), Tr("dev.amb.sand", "sand"), Tr("dev.amb.rain-light", "rain light"), Tr("dev.amb.rain-heavy", "rain heavy"), Tr("dev.amb.village", "village"),
		Tr("dev.amb.skylarks", "skylarks"), Tr("dev.amb.frogs", "frogs"), Tr("dev.amb.storm-surf", "storm surf") };
	static_assert(std::size(names) == std::size(g_worldLayers), "a name for each bed");
	std::string around, beds;
	for (int b = 0; b < BED_COUNT; b++)
		if (g_survey.share[b] > 0.005f)
			around += " " + places[b] + " " + num(g_survey.share[b]);
	for (size_t i = 0; i < std::size(g_worldLayers); i++)
		if (g_worldLayers[i]->gain > 0.005f)
			beds += " " + names[i] + " " + num(g_worldLayers[i]->gain);
	const int falls = (int)std::count_if(std::begin(g_falls), std::end(g_falls), [](const FallVoice& f) { return f.roar > 0.0f || f.light > 0.0f; });
	return Tr("dev.amb.wind", "wind {speed} m/s (gust {gust}): low {low} med {medium} high {high} howl {howl} eerie {eerie}", { { "speed", num(g_wind.speed, 1) }, { "gust", num(g_wind.gust) },
			{ "low", num(g_windLow.gain) }, { "medium", num(g_windMed.gain) }, { "high", num(g_windHigh.gain) }, { "howl", num(g_windHowl.gain) }, { "eerie", num(g_windEerie.gain) } }) + "\n"
		+ (g_survey.regions ? Tr("dev.amb.around-regions", "heard round {metres} m (with regions):", { { "metres", num(g_survey.radius, 0) } })
			: Tr("dev.amb.around", "heard round {metres} m (no regions):", { { "metres", num(g_survey.radius, 0) } })) + around + "; " + Tr("dev.amb.sea-state", "sea state {state}", { { "state", num(g_mix.seaS) } }) + "\n"
		+ Tr("dev.amb.beds", "beds:") + (beds.empty() ? " " + Tr("dev.amb.none", "none") : beds) + "\n"
		+ Tr("dev.amb.voices", "waterfalls {falls}, rapids {rapids} of {all}, fires {fires} ({patches} patches), buildings' own {own} of {buildings}, wildlife {wildlife}, thunder waiting {thunder}",
			{ { "falls", std::to_string(falls) }, { "rapids", std::to_string(g_rapidVoices.heard()) }, { "all", std::to_string(g_rapids.size()) }, { "fires", std::to_string(g_fireVoices.heard()) },
			{ "patches", std::to_string(g_scan.fires.size()) }, { "own", std::to_string(g_idleVoices.heard()) }, { "buildings", std::to_string(g_scan.idle.size()) }, { "wildlife", num(g_wildlife) },
			{ "thunder", std::to_string(g_thunder.size()) } });
}

void AmbientDebugThunder(float distance)
{
	// straight ahead of the camera, level
	Vector3 ahead = g_focus - g_ear;
	ahead.y = 0.0f;
	const float len = std::sqrt(ahead.sqlen3());
	ahead = len > 1.0f ? ahead * (1.0f / len) : Vector3(0, 0, 1);
	AmbientThunder(g_ear + ahead * distance);
}

void AmbientDebugCall(const std::string& kind)
{
	SoundPlayer* sp = SoundPlayer::getSoundPlayer();
	if (!sp || !g_focusKnown)
		return;
	const float a = Random(0.0f, 6.2831853f), d = Random(10.0f, 30.0f);
	const Vector3 near = g_focus + Vector3(std::cos(a) * d, Random(2.0f, 10.0f), std::sin(a) * d);
	auto pick = [](int n) { return std::to_string(1 + (int)Random(0.0f, n - 0.001f)); };
	if (kind == "gull")
		PlayAt(sp, AMBIENT + (Random(0.0f, 1.0f) < 0.3f ? "gulls_" + pick(2) : std::string("gull_call")) + ".wav", near + Vector3(0, 15, 0), 0.8f, 30.0f, 1.0f);
	else if (kind == "owl")
		PlayAt(sp, AMBIENT + "owl_" + pick(4) + ".wav", near, 0.6f, 25.0f, 1.0f);
	else if (kind == "wolf") {
		// (as the night's: a few hundred metres off)
		const Vector3 far = g_focus + Vector3(std::cos(a) * 300.0f, 0.0f, std::sin(a) * 300.0f);
		PlayAt(sp, AMBIENT + "wolf_" + pick(3) + ".wav", far, 1.0f, 90.0f, 0.75f);
	}
	else if (kind == "woodpecker")
		PlayAt(sp, AMBIENT + "woodpecker_" + pick(6) + ".wav", near, 0.55f, 25.0f, 1.0f);
	else if (kind == "duck")
		PlayAt(sp, AMBIENT + "duck_" + pick(9) + ".wav", Vector3(near.x, g_focus.y + 0.5f, near.z), 0.5f, 20.0f, 1.0f);
	else if (kind == "sheep")
		PlayAt(sp, AMBIENT + "sheep_" + pick(6) + ".wav", Vector3(near.x, g_focus.y + 1.0f, near.z), 0.6f, 15.0f, 1.0f);
	else if (kind == "crash")
		PlayAt(sp, AMBIENT + "wave_crash_" + pick(8) + ".wav", Vector3(near.x, g_focus.y + 1.0f, near.z), 1.2f, 40.0f, 1.0f);
	else if (kind == "crackle")
		PlayAt(sp, AMBIENT + "fire_crackle_" + pick(4) + ".wav", Vector3(near.x, g_focus.y + 1.0f, near.z), 0.9f, 15.0f, 1.0f);
	else if (kind == "chop")
		PlayAt(sp, SOUNDS + "Peasants\\peasant_chopwood_" + pick(3) + ".wav", Vector3(near.x, g_focus.y + 2.0f, near.z), 0.6f, 20.0f, 1.0f);
	else if (kind == "bell")
		PlayAt(sp, SOUNDS + "Building Identifiers\\church_bell_1.wav", near + Vector3(0, 10, 0), 1.0f, 60.0f, 1.0f);
}

void UpdateAmbientAudio(Client* client, const GameChronicle* chronicle)
{
	SoundPlayer* sp = SoundPlayer::getSoundPlayer();
	if (!sp || !client)
		return;
	const double now = NowSeconds();
	const float dt = g_lastUpdate > 0.0 ? (float)std::clamp(now - g_lastUpdate, 0.0, 0.25) : 0.0f;
	g_lastUpdate = now;
	if (!client->terrain)
		return;
	g_ear = client->camera.position;
	if (g_terrain != client->terrain) {
		g_terrain = client->terrain;
		const Terrain* terrain = g_terrain;
		sp->setBlocking([terrain](const Vector3& from, const Vector3& to) { return TerrainBlocking(terrain, from, to); });
	}
	g_focus = FocusPoint(client);
	g_focusKnown = true;
	{
		const Vector3 under(g_ear.x, client->terrain->getHeight(g_ear.x, g_ear.z), g_ear.z);
		Vector3 lean = g_focus - under;
		lean.y = 0.0f;
		const float l = std::sqrt(lean.sqlen3());
		const float by = std::min(l / 3.0f, 120.0f);
		g_hearAt = l > 1e-3f ? under + lean * (by / l) : under;
		g_hearAt.y = client->terrain->getHeight(g_hearAt.x, g_hearAt.z);
	}
	// 0 close to the ground .. 1 high above it
	const float height = g_ear.y - client->terrain->getHeight(g_ear.x, g_ear.z);
	const float zoomOut = Smoothstep(25.0f, 220.0f, height);
	UpdateWind(sp, client, dt, zoomOut);
	UpdateThunder(sp, client);
	UpdateWaterfalls(sp, dt);
	UpdateWorld(sp, client, chronicle, dt, zoomOut);
	if (g_testPrint && now >= g_nextPrint) {
		PrintWorld();
		g_nextPrint = now + 2.0;
		printf("AMBIENCE waterfalls: %d on the map, flow %.2f\n", (int)g_waterfallSoundSpots.size(), WaterfallFlow(g_environment));
		// the blocking on real ground: from the first fall to 16 points round it, 150 m off, 8 m above the ground
		if (!g_waterfallSoundSpots.empty()) {
			const Vector3 at = g_waterfallSoundSpots[0].pos;
			printf("AMBIENCE blocking round fall 0:");
			for (int i = 0; i < 16; i++) {
				const float a = i * 6.2831853f / 16.0f;
				Vector3 ear(at.x + 150.0f * std::cos(a), 0.0f, at.z + 150.0f * std::sin(a));
				ear.y = client->terrain->getHeight(ear.x, ear.z) + 8.0f;
				printf(" %.2f", TerrainBlocking(client->terrain, at, ear));
			}
			printf("\n");
		}
		for (const FallVoice& f : g_falls)
			if (f.spot >= 0 && f.spot < (int)g_waterfallSoundSpots.size() && !f.fading)
				printf("AMBIENCE waterfall %d at %.0f m (strength %.2f, flow %.2f): roar %.2f, light %.2f, blocked %.2f\n", f.spot,
					std::sqrt((g_waterfallSoundSpots[f.spot].pos - g_ear).sqlen3()), g_waterfallSoundSpots[f.spot].strength,
					WaterfallFlow(g_environment), f.roar, f.light, sp->ambientLoopBlocked(SLOT_FALLS + 2 * (int)(&f - g_falls)));
		printf("AMBIENCE wind %.1f m/s (gust %.2f): low %.2f med %.2f high %.2f howl %.2f eerie %.2f; weather %d, zoom out %.2f, thunder waiting %d\n",
			g_wind.speed, g_wind.gust, g_windLow.gain, g_windMed.gain, g_windHigh.gain, g_windHowl.gain, g_windEerie.gain,
			g_environment.weather, zoomOut, (int)g_thunder.size());
	}
}
