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

// the ambience's loop slots (SoundPlayer::AMBIENT_LOOPS): two for each of the wind's layers
enum : int {
	SLOT_WIND_LOW = 0, SLOT_WIND_MED = 2, SLOT_WIND_HIGH = 4, SLOT_WIND_HOWL = 6, SLOT_WIND_EERIE = 8,
	SLOTS_WIND_END = 10,
};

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
	const float base = 0.55f;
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
		// near: the crack and its roll, loud and clear; far: quieter, deeper, its highs gone
		static const char* const nearFiles[] = { "ambient_thunder_1.wav", "ambient_thunder_2.wav" };
		static const char* const farFiles[] = { "ambient_thunder_3.wav", "ambient_thunder_9.wav" };
		const bool nearby = t.distance < 900.0f;
		const char* file = (nearby ? nearFiles : farFiles)[(int)Random(0.0f, 1.999f)];
		const float gain = std::clamp(1.3f / (1.0f + t.distance / 700.0f), 0.08f, 1.0f);
		const float lowpass = std::clamp(1.0f - t.distance / 5000.0f, 0.12f, 1.0f);
		SoundPlayer::AmbientVoice v = FromDirection(t.dir, gain, lowpass);
		v.pitch = std::clamp(1.0f - t.distance / 30000.0f, 0.85f, 1.0f) * Random(0.96f, 1.04f);
		sp->playAmbientSound(BACKGROUND + file, v);
		if (g_testPrint)
			printf("AMBIENCE thunder %s at %.0f m: gain %.2f, lowpass %.2f\n", file, t.distance, gain, lowpass);
		g_thunder.erase(g_thunder.begin() + i);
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
	g_focus = FocusPoint(client);
	g_focusKnown = true;
	// 0 close to the ground .. 1 high above it
	const float height = g_ear.y - client->terrain->getHeight(g_ear.x, g_ear.z);
	const float zoomOut = Smoothstep(25.0f, 220.0f, height);
	UpdateWind(sp, client, dt, zoomOut);
	UpdateThunder(sp, client);
	if (g_testPrint && now >= g_nextPrint) {
		g_nextPrint = now + 2.0;
		printf("AMBIENCE wind %.1f m/s (gust %.2f): low %.2f med %.2f high %.2f howl %.2f eerie %.2f; weather %d, zoom out %.2f, thunder waiting %d\n",
			g_wind.speed, g_wind.gust, g_windLow.gain, g_windMed.gain, g_windHigh.gain, g_windHowl.gain, g_windEerie.gain,
			g_environment.weather, zoomOut, (int)g_thunder.size());
	}
}
