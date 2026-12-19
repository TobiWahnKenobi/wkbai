// wkbai - the ambience (AmbientAudio.h; docs/engine/ambient-audio.md)

#include "AmbientAudio.h"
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

// the ambience's loop slots (SoundPlayer::AMBIENT_LOOPS): two for each of the wind's layers, two
// for each waterfall heard (its roar and its lighter splashing)
enum : int {
	SLOT_WIND_LOW = 0, SLOT_WIND_MED = 2, SLOT_WIND_HIGH = 4, SLOT_WIND_HOWL = 6, SLOT_WIND_EERIE = 8,
	SLOTS_WIND_END = 10,
	SLOT_FALLS = 10, FALLS_HEARD = 4,
	SLOTS_FALLS_END = SLOT_FALLS + 2 * FALLS_HEARD,
};
static_assert(SLOTS_FALLS_END <= SoundPlayer::AMBIENT_LOOPS, "the ambience's loops");

std::mt19937 g_rng{ 0x5EEDu };
float Random(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g_rng); }

float Smoothstep(float a, float b, float x)
{
	const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
	return t * t * (3.0f - 2.0f * t);
}

double NowSeconds() { return SDL_GetTicks() / 1000.0; }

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
		for (auto& n : names)
			files.push_back(BACKGROUND + n);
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
			sp->setAmbientLoop(slot, "", v);
			sp->setAmbientLoop(slot + 1, "", v);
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
			sp->setAmbientLoop(slot + k, g[k] > 0.002f ? files[file[k]] : std::string(), vk);
		}
	}
	void stop(SoundPlayer* sp) {
		gain = 0.0f;
		SoundPlayer::AmbientVoice v;
		sp->setAmbientLoop(slot, "", v);
		sp->setAmbientLoop(slot + 1, "", v);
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

// the thunder still on its way: where it struck, when it is heard
struct Thunder {
	double at;
	Vector3 dir;    // from the listener, unit
	float distance; // m
};
std::vector<Thunder> g_thunder;
double g_nextRumble = 0.0;
Vector3 g_focus;      // the ground the camera looks at
Vector3 g_ear;        // the listener (the camera)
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
// 1 a mountain in the way. Sampled along the line (at most 160 samples, the 4 m at either end
// skipped: the ground the sound and the listener stand on); by how far the line passes under the
// ground at its deepest: a shallow ridge only shades it (sound bends round an edge), 25 m under
// it is fully blocked. Through the air above water only the ground counts.
float TerrainBlocking(const Terrain* terrain, const Vector3& from, const Vector3& to)
{
	if (!terrain)
		return 0.0f;
	const Vector3 d = to - from;
	const float len = std::sqrt(d.sqlen3());
	if (len < 10.0f)
		return 0.0f;
	const int n = std::clamp((int)(len / 4.0f), 4, 160);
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
	// louder the stronger it blows, swelling with the gusts
	float loud = (0.35f + 0.65f * std::clamp(speed / 18.0f, 0.0f, 1.0f)) * gainScale;
	loud *= 1.0f + gustSwell * std::clamp(g_wind.gust - 1.0f, -0.5f, 1.0f);
	// near the ground: calmer in a wood's or a hill's lee, harder on a crest (less so from high up),
	// and more of it the higher the camera is
	const float shelter = std::clamp(g_windShelter.at(g_focus.x, g_focus.z), 0.25f, 1.35f);
	const float local = shelter + (1.0f - shelter) * 0.6f * zoomOut;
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
			g_thunder.push_back({ now, Vector3(std::cos(a), 0.15f, std::sin(a)).normal(), Random(2500.0f, 6000.0f) });
			g_nextRumble = now + Random(20.0f, 60.0f);
		}
	}
	else
		g_nextRumble = 0.0;
	for (size_t i = 0; i < g_thunder.size();) {
		const Thunder& t = g_thunder[i];
		if (now < t.at) { i++; continue; }
		// Three layers. The crack and boom (near: the bolt's rip and bang, a sub thump under it),
		// one of the original's peals rolling on (its recordings hold several each, with nothing
		// below 80 Hz and above 1 kHz), and a deep rumble that carries furthest of all. Near: loud
		// and clear; far: quieter, muffled, mostly the rumble.
		static const char* const peals[] = {
			"ambient_thunder_1.wav#0-12.5",  // sudden
			"ambient_thunder_1.wav#16-31.5", // swelling
			"ambient_thunder_2.wav#0-16",    // swelling
			"ambient_thunder_2.wav#18-38",   // long rolling
		};
		const float d = t.distance;
		const float near = 1.0f / (1.0f + d / 800.0f);
		const float lowpass = std::clamp(1.0f - d / 4500.0f, 0.1f, 1.0f);
		const float pitch = std::clamp(1.0f - d / 30000.0f, 0.85f, 1.0f) * Random(0.96f, 1.04f);
		const float crack = d < 1800.0f ? 2.6f * near * (1.0f - Smoothstep(500.0f, 1800.0f, d)) : 0.0f;
		const float peal = std::max(0.3f, 4.5f * near);
		const float low = 2.8f / (1.0f + d / 3000.0f);
		const int which = d < 700.0f ? 0 : (int)Random(d < 2000.0f ? 0.0f : 1.0f, 3.999f);
		const int variant = (int)Random(1.0f, 3.999f);
		auto play = [&](const std::string& file, float gain, float lp) {
			SoundPlayer::AmbientVoice v = FromDirection(t.dir, gain, lp);
			v.pitch = pitch;
			sp->playAmbientSound(file, v);
		};
		if (crack > 0.01f)
			play(AMBIENT + "thunder_crack_" + std::to_string(variant) + ".wav", crack, lowpass);
		play(BACKGROUND + peals[which], peal, lowpass);
		play(AMBIENT + "thunder_low_" + std::to_string(variant) + ".wav", low, 1.0f);
		if (g_testPrint)
			printf("AMBIENCE thunder %s at %.0f m: crack %.2f, peal %.2f, low %.2f, lowpass %.2f\n", peals[which], d, crack, peal, low, lowpass);
		g_thunder.erase(g_thunder.begin() + i);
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
	float blocked = 0.0f; // TerrainBlocking, eased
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
		if (spot >= 0 && spot < (int)g_waterfallSoundSpots.size()) {
			const WaterfallSoundSpot& s = g_waterfallSoundSpots[spot];
			// behind a mountain: quieter (-14 dB fully blocked) and dull (the high splashing lost
			// first); eased, so that moving the camera over a ridge doesn't switch it
			f.blocked += (TerrainBlocking(g_terrain, s.pos, g_ear) - f.blocked) * std::min(1.0f, dt / 0.4f);
			v.lowpass = 1.0f - 0.85f * f.blocked;
			v.pos = s.pos; // (the foot, in the open: DiligentWaterfalls)
			v.refDist = reach(std::max(p, power(s)));
			v.rolloff = 1.0f;
			v.pitch = std::clamp(1.06f - 0.05f * std::max(p, 0.1f), 0.86f, 1.06f);
		}
		v.gain = f.roar * (1.0f - 0.8f * f.blocked);
		sp->setAmbientLoop(SLOT_FALLS + 2 * k, v.gain > 0.0f ? AMBIENT + "waterfall_roar.wav" : std::string(), v);
		v.gain = f.light * (1.0f - 0.8f * f.blocked);
		v.pitch = std::clamp(v.pitch + 0.06f, 0.9f, 1.15f);
		sp->setAmbientLoop(SLOT_FALLS + 2 * k + 1, v.gain > 0.0f ? AMBIENT + "waterfall_light.wav" : std::string(), v);
	}
}

} // namespace

bool AmbienceOn(const char* key)
{
	return g_renderSettings.ambienceVolume > 0.0f && g_settings.value(key, true);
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

void UpdateAmbientAudio(Client* client)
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
	g_terrain = client->terrain;
	g_focus = FocusPoint(client);
	g_focusKnown = true;
	// 0 close to the ground .. 1 high above it
	const float height = g_ear.y - client->terrain->getHeight(g_ear.x, g_ear.z);
	const float zoomOut = Smoothstep(25.0f, 220.0f, height);
	UpdateWind(sp, client, dt, zoomOut);
	UpdateThunder(sp, client);
	UpdateWaterfalls(sp, dt);
	if (g_testPrint && now >= g_nextPrint) {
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
					WaterfallFlow(g_environment), f.roar, f.light, f.blocked);
		printf("AMBIENCE wind %.1f m/s (gust %.2f): low %.2f med %.2f high %.2f howl %.2f eerie %.2f; weather %d, zoom out %.2f, thunder waiting %d\n",
			g_wind.speed, g_wind.gust, g_windLow.gain, g_windMed.gain, g_windHigh.gain, g_windHowl.gain, g_windEerie.gain,
			g_environment.weather, zoomOut, (int)g_thunder.size());
	}
}
