// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "SoundPlayer.h"

#include "AL/al.h"
#include "AL/alc.h"
#include "AL/alext.h"
#include "AL/efx.h"
#include "AL/efx-presets.h"
#include <SDL3/SDL_timer.h>

#include <cassert>
#include <cmath>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <array>
#include <thread>
#include <atomic>
#include <algorithm>
#include <optional>
#include <chrono>
#include <unordered_map>

#include "WavDocument.h"
#include "file.h"
#include "util/BinaryReader.h"
#include "util/DynArray.h"

#include <mpg123.h>

#include "settings.h"
#include "gfx/RenderSettings.h"
#include <nlohmann/json.hpp>

struct OALSoundPlayer : SoundPlayer {
	// the units', the buildings' and the battle's sounds (OpenAL Soft mixes them in software: a
	// hundred cost little); the context is asked for enough (init: MONO_SOURCES, STEREO_SOURCES)
	static constexpr size_t MAX_SOURCES = 128;
	static constexpr ALCint MONO_SOURCES = 240, STEREO_SOURCES = 16;

	bool initialised = false;
	ALCdevice* device = nullptr;
	ALCcontext* context = nullptr;

	std::map<std::string, ALuint> sndBufCache;
	std::map<std::string, float> sndOnset; // (soundOnset)
	std::array<ALuint, MAX_SOURCES> sources;
	std::array<uint32_t, MAX_SOURCES> sourceOwners{}; // the object each played for (STOP_SOUND)
	// where each plays (its distance to the listener when started; -1 at the listener): with every
	// source busy, a new sound takes the farthest one playing farther than it is
	std::array<float, MAX_SOURCES> sourceDistance{};
	std::map<std::string, std::chrono::steady_clock::time_point> lastKeyPlayed;
	ALuint musicSource; ALuint musicBuffer = 0;
	std::array<ALuint, MAX_LOOPS> loopSources;
	std::array<std::string, MAX_LOOPS> loopFiles;
	// the ambience's own voices (setAmbientLoop, playAmbientSound)
	std::array<ALuint, AMBIENT_LOOPS> ambientLoopSources;
	std::array<std::string, AMBIENT_LOOPS> ambientLoopFiles;
	std::array<bool, AMBIENT_LOOPS> ambientLoopAtListener{};
	std::array<ALuint, AMBIENT_SHOTS> ambientShotSources;
	std::array<float, AMBIENT_SHOTS> ambientShotGain{}; // how loud each started (to replace the quietest)

	Vector3 listenerPosition{ 0.0f, 0.0f, 0.0f };
	Vector3 listenerForward{ 0.0f, 0.0f, 1.0f }; // flat, unit
	bool sound3D = true; // (the "sound3D" setting, read when the options are applied)

	char* streamBytes; int streamSize;
	char* streamPtr;
	mpg123_handle* mHandle;

	std::thread musicLoadingThread;
	std::atomic<bool> isMusicLoading{ false };

	std::unordered_map<std::string, std::chrono::time_point<std::chrono::steady_clock>> lastTimePlayedMap;

	// OpenAL Soft's own extras, both options (off by default):
	// - "soundHRTF", Headphone 3D sound: ALC_SOFT_HRTF, set with alcResetDeviceSOFT
	// - "soundReverb", Reverb: an EFX effect slot with an open-plain reverb, fed by the
	//   world's sounds (send 0); the interface's sounds and the music stay dry
	LPALCRESETDEVICESOFT alcResetDeviceSOFT_ = nullptr;
	int hrtfApplied = -1; // (-1: not set yet)

	// The output (setting "soundDevice": an OpenAL Soft device name; empty, the system's default).
	// The default followed: when the system's default changes (headphones plugged in) or the
	// device playing goes (unplugged), the device is reopened on the one wanted now, with
	// alcReopenDeviceSOFT, which keeps the sources, buffers and what is playing. OpenAL Soft says
	// so with its system events (WASAPI, CoreAudio, PipeWire/PulseAudio; on another thread: only a
	// flag set there); without them, the device's ALC_CONNECTED looked at now and then.
	LPALCREOPENDEVICESOFT alcReopenDeviceSOFT_ = nullptr;
	std::string openedAs = "-"; // the "soundDevice" the device was opened for ("": the default)
	std::atomic<bool> devicesChanged{ false }, defaultChanged{ false };
	uint64_t nextConnectedCheck = 0;
	static void ALC_APIENTRY onSystemEvent(ALCenum eventType, ALCenum deviceType, ALCdevice*, ALCsizei, const ALCchar*, void* user) noexcept {
		auto* self = (OALSoundPlayer*)user;
		if (deviceType != ALC_PLAYBACK_DEVICE_SOFT)
			return;
		if (eventType == ALC_EVENT_TYPE_DEFAULT_DEVICE_CHANGED_SOFT)
			self->defaultChanged = true;
		self->devicesChanged = true;
	}
	static std::vector<std::string> listDevices() {
		std::vector<std::string> names;
		const bool all = alcIsExtensionPresent(nullptr, "ALC_ENUMERATE_ALL_EXT");
		const ALCchar* list = alcGetString(nullptr, all ? ALC_ALL_DEVICES_SPECIFIER : ALC_DEVICE_SPECIFIER);
		for (const ALCchar* p = list; p && *p; p += strlen(p) + 1)
			names.emplace_back(p);
		return names;
	}
	std::vector<std::string> outputDevices() override { return listDevices(); }
	std::string currentOutputDevice() override {
		if (!device)
			return {};
		const bool all = alcIsExtensionPresent(nullptr, "ALC_ENUMERATE_ALL_EXT");
		const ALCchar* name = alcGetString(device, all ? ALC_ALL_DEVICES_SPECIFIER : ALC_DEVICE_SPECIFIER);
		return name ? name : "";
	}
	std::vector<ALCint> deviceAttributes(int hrtf) const {
		std::vector<ALCint> a = { ALC_MONO_SOURCES, MONO_SOURCES, ALC_STEREO_SOURCES, STEREO_SOURCES, ALC_OUTPUT_LIMITER_SOFT, ALC_TRUE };
		if (hrtf >= 0)
			a.insert(a.end(), { ALC_HRTF_SOFT, hrtf ? ALC_TRUE : ALC_FALSE });
		a.push_back(0);
		return a;
	}
	// the "soundDevice" wanted now: the one set if it is there, else the default
	std::string wantedDevice(bool lookItUp) {
		std::string want = g_settings.value("soundDevice", std::string());
		if (!want.empty() && lookItUp) {
			const auto names = listDevices();
			if (std::find(names.begin(), names.end(), want) == names.end())
				want.clear();
		}
		return want;
	}
	// the device reopened on the output wanted, when it is another, the default moved, or the
	// device playing is gone
	void followOutput(bool force) {
		if (!initialised || !alcReopenDeviceSOFT_)
			return;
		const bool changed = devicesChanged.exchange(false), moved = defaultChanged.exchange(false);
		ALCint connected = ALC_TRUE;
		const uint64_t now = SDL_GetTicks();
		if (now >= nextConnectedCheck || changed) {
			nextConnectedCheck = now + 2000;
			if (alcIsExtensionPresent(device, "ALC_EXT_disconnect"))
				alcGetIntegerv(device, ALC_CONNECTED, 1, &connected);
		}
		if (!force && !changed && !moved && connected)
			return;
		const std::string want = wantedDevice(true);
		if (!force && connected && want == openedAs && !(moved && want.empty()))
			return;
		const auto attrs = deviceAttributes(hrtfApplied < 0 ? 0 : hrtfApplied);
		const bool ok = alcReopenDeviceSOFT_(device, want.empty() ? nullptr : want.c_str(), attrs.data());
		const char* why = !connected ? "the output playing gone" : moved && want.empty() ? "the system's default changed" : "another output chosen";
		printf("Sound: output %s (%s)%s\n", currentOutputDevice().c_str(), why, ok ? "" : ", reopening failed");
		if (ok)
			openedAs = want;
		else if (!want.empty() && alcReopenDeviceSOFT_(device, nullptr, attrs.data()))
			openedAs.clear();
	}
	bool efx = false;
	LPALGENEFFECTS alGenEffects_ = nullptr;
	LPALDELETEEFFECTS alDeleteEffects_ = nullptr;
	LPALEFFECTI alEffecti_ = nullptr;
	LPALEFFECTF alEffectf_ = nullptr;
	LPALEFFECTFV alEffectfv_ = nullptr;
	LPALGENAUXILIARYEFFECTSLOTS alGenAuxiliaryEffectSlots_ = nullptr;
	LPALDELETEAUXILIARYEFFECTSLOTS alDeleteAuxiliaryEffectSlots_ = nullptr;
	LPALAUXILIARYEFFECTSLOTI alAuxiliaryEffectSloti_ = nullptr;
	ALuint reverbEffect = 0, reverbSlot = 0;
	bool reverbOn = false;
	// a low-pass filter (the ambience's muffling: distance, snow, fog), its settings copied into a
	// source when set on it
	LPALGENFILTERS alGenFilters_ = nullptr;
	LPALDELETEFILTERS alDeleteFilters_ = nullptr;
	LPALFILTERI alFilteri_ = nullptr;
	LPALFILTERF alFilterf_ = nullptr;
	ALuint lowpassFilter = 0;

	// Sounds behind the ground (setBlocking): per source, where it plays in the world and its own
	// gain and muffling, to which the blocking is applied (world false: at the listener, none)
	struct Placed {
		Vector3 pos;
		float gain = 1.0f, hf = 1.0f;
		float blocked = 0.0f, target = 0.0f;
		bool world = false;
	};
	std::unordered_map<ALuint, Placed> placed;
	std::vector<ALuint> allSources; // the sources the blocking looks at, in turn
	size_t blockingNext = 0;
	uint32_t blockingTicks = 0;
	Blocking blocking;
	static constexpr float BLOCKED_GAIN = 0.8f, BLOCKED_HF = 0.85f; // fully blocked: -14 dB, dull
	static constexpr float BEHIND_GAIN = 0.3f, BEHIND_HF = 0.55f; // right behind: -3 dB, the highs down
	static constexpr size_t BLOCKING_PER_FRAME = 24;

	// how far behind the listener a place is: 0 ahead or beside .. 1 right behind (flat; a
	// place within a few metres counts less: heard all round)
	float behind(const Vector3& pos) const {
		Vector3 d = pos - listenerPosition;
		d.y = 0.0f;
		const float l = std::sqrt(d.sqlen3());
		if (l < 1e-3f)
			return 0.0f;
		const float c = (d.x * listenerForward.x + d.z * listenerForward.z) / l;
		return std::clamp(-c, 0.0f, 1.0f) * std::clamp((l - 3.0f) / 12.0f, 0.0f, 1.0f);
	}
	void applyPlaced(ALuint src) {
		const Placed& p = placed[src];
		const float b = p.world ? p.blocked : 0.0f;
		// with 3D sound, what is behind is a little quieter and duller, as the ears hear it (the
		// more so the further round), so that turning away fades a sound rather than only moving it
		const float back = p.world && sound3D ? behind(p.pos) : 0.0f;
		alSourcef(src, AL_GAIN, p.gain * (1.0f - BLOCKED_GAIN * b) * (1.0f - BEHIND_GAIN * back));
		setLowpass(src, p.hf * (1.0f - BLOCKED_HF * b) * (1.0f - BEHIND_HF * back));
	}
	// a source placed in the world at pos (fresh: a sound starting: its blocking now, not eased in)
	void placeWorld(ALuint src, const Vector3& pos, float gain, float hf, bool fresh) {
		Placed& p = placed[src];
		p.world = true;
		p.pos = pos;
		p.gain = gain;
		p.hf = hf;
		if (fresh || !blocking) {
			p.target = blocking ? blocking(pos, listenerPosition) : 0.0f;
			p.blocked = p.target;
		}
		applyPlaced(src);
	}
	// a source at the listener: never blocked
	void placeDry(ALuint src, float gain, float hf) {
		Placed& p = placed[src];
		p.world = false;
		p.gain = gain;
		p.hf = hf;
		p.blocked = p.target = 0.0f;
		applyPlaced(src);
	}
	// a few of the playing sources' blocking worked out anew, all eased toward theirs
	void updateBlocking() {
		const uint32_t now = SDL_GetTicks();
		const float dt = blockingTicks ? std::min((now - blockingTicks) / 1000.0f, 0.25f) : 0.0f;
		blockingTicks = now;
		if (!blocking || allSources.empty())
			return;
		for (size_t n = 0; n < std::min(BLOCKING_PER_FRAME, allSources.size()); n++) {
			const ALuint src = allSources[blockingNext++ % allSources.size()];
			auto it = placed.find(src);
			if (it == placed.end() || !it->second.world)
				continue;
			ALint state;
			alGetSourcei(src, AL_SOURCE_STATE, &state);
			if (state == AL_PLAYING)
				it->second.target = blocking(it->second.pos, listenerPosition);
		}
		const float ease = std::min(1.0f, dt / 0.3f);
		for (auto& [src, p] : placed) {
			if (!p.world || std::abs(p.target - p.blocked) < 0.002f)
				continue;
			p.blocked += (p.target - p.blocked) * ease;
			if (std::abs(p.target - p.blocked) < 0.01f)
				p.blocked = p.target;
			applyPlaced(src);
		}
	}

	void setBlocking(Blocking b) override { blocking = std::move(b); }
	float ambientLoopBlocked(int slot) override {
		if (slot < 0 || slot >= AMBIENT_LOOPS)
			return 0.0f;
		auto it = placed.find(ambientLoopSources[slot]);
		return it != placed.end() && it->second.world ? it->second.blocked : 0.0f;
	}

	void initFilter() {
		if (!alcIsExtensionPresent(device, ALC_EXT_EFX_NAME))
			return;
		alGenFilters_ = (LPALGENFILTERS)alGetProcAddress("alGenFilters");
		alDeleteFilters_ = (LPALDELETEFILTERS)alGetProcAddress("alDeleteFilters");
		alFilteri_ = (LPALFILTERI)alGetProcAddress("alFilteri");
		alFilterf_ = (LPALFILTERF)alGetProcAddress("alFilterf");
		if (!alGenFilters_ || !alDeleteFilters_ || !alFilteri_ || !alFilterf_)
			return;
		alGetError();
		alGenFilters_(1, &lowpassFilter);
		alFilteri_(lowpassFilter, AL_FILTER_TYPE, AL_FILTER_LOWPASS);
		if (alGetError() != AL_NO_ERROR) {
			alDeleteFilters_(1, &lowpassFilter);
			lowpassFilter = 0;
		}
	}
	// the source's direct path: muffled to hf (1: no filter)
	void setLowpass(ALuint src, float hf) {
		if (!lowpassFilter)
			return;
		if (hf >= 0.999f) {
			alSourcei(src, AL_DIRECT_FILTER, AL_FILTER_NULL);
			return;
		}
		alFilterf_(lowpassFilter, AL_LOWPASS_GAIN, 1.0f);
		alFilterf_(lowpassFilter, AL_LOWPASS_GAINHF, std::clamp(hf, 0.0f, 1.0f));
		alSourcei(src, AL_DIRECT_FILTER, (ALint)lowpassFilter);
	}

	void initEfx() {
		if (!alcIsExtensionPresent(device, ALC_EXT_EFX_NAME))
			return;
		alGenEffects_ = (LPALGENEFFECTS)alGetProcAddress("alGenEffects");
		alDeleteEffects_ = (LPALDELETEEFFECTS)alGetProcAddress("alDeleteEffects");
		alEffecti_ = (LPALEFFECTI)alGetProcAddress("alEffecti");
		alEffectf_ = (LPALEFFECTF)alGetProcAddress("alEffectf");
		alEffectfv_ = (LPALEFFECTFV)alGetProcAddress("alEffectfv");
		alGenAuxiliaryEffectSlots_ = (LPALGENAUXILIARYEFFECTSLOTS)alGetProcAddress("alGenAuxiliaryEffectSlots");
		alDeleteAuxiliaryEffectSlots_ = (LPALDELETEAUXILIARYEFFECTSLOTS)alGetProcAddress("alDeleteAuxiliaryEffectSlots");
		alAuxiliaryEffectSloti_ = (LPALAUXILIARYEFFECTSLOTI)alGetProcAddress("alAuxiliaryEffectSloti");
		if (!alGenEffects_ || !alDeleteEffects_ || !alEffecti_ || !alEffectf_ || !alEffectfv_ ||
			!alGenAuxiliaryEffectSlots_ || !alDeleteAuxiliaryEffectSlots_ || !alAuxiliaryEffectSloti_)
			return;
		alGetError();
		alGenEffects_(1, &reverbEffect);
		// the reverb of an open plain (EFX's PLAIN preset): a short, faint tail, no hall
		EFXEAXREVERBPROPERTIES r = EFX_REVERB_PRESET_PLAIN;
		alEffecti_(reverbEffect, AL_EFFECT_TYPE, AL_EFFECT_EAXREVERB);
		if (alGetError() == AL_NO_ERROR) {
			alEffectf_(reverbEffect, AL_EAXREVERB_DENSITY, r.flDensity);
			alEffectf_(reverbEffect, AL_EAXREVERB_DIFFUSION, r.flDiffusion);
			alEffectf_(reverbEffect, AL_EAXREVERB_GAIN, r.flGain);
			alEffectf_(reverbEffect, AL_EAXREVERB_GAINHF, r.flGainHF);
			alEffectf_(reverbEffect, AL_EAXREVERB_GAINLF, r.flGainLF);
			alEffectf_(reverbEffect, AL_EAXREVERB_DECAY_TIME, r.flDecayTime);
			alEffectf_(reverbEffect, AL_EAXREVERB_DECAY_HFRATIO, r.flDecayHFRatio);
			alEffectf_(reverbEffect, AL_EAXREVERB_DECAY_LFRATIO, r.flDecayLFRatio);
			alEffectf_(reverbEffect, AL_EAXREVERB_REFLECTIONS_GAIN, r.flReflectionsGain);
			alEffectf_(reverbEffect, AL_EAXREVERB_REFLECTIONS_DELAY, r.flReflectionsDelay);
			alEffectfv_(reverbEffect, AL_EAXREVERB_REFLECTIONS_PAN, r.flReflectionsPan);
			alEffectf_(reverbEffect, AL_EAXREVERB_LATE_REVERB_GAIN, r.flLateReverbGain);
			alEffectf_(reverbEffect, AL_EAXREVERB_LATE_REVERB_DELAY, r.flLateReverbDelay);
			alEffectfv_(reverbEffect, AL_EAXREVERB_LATE_REVERB_PAN, r.flLateReverbPan);
			alEffectf_(reverbEffect, AL_EAXREVERB_ECHO_TIME, r.flEchoTime);
			alEffectf_(reverbEffect, AL_EAXREVERB_ECHO_DEPTH, r.flEchoDepth);
			alEffectf_(reverbEffect, AL_EAXREVERB_MODULATION_TIME, r.flModulationTime);
			alEffectf_(reverbEffect, AL_EAXREVERB_MODULATION_DEPTH, r.flModulationDepth);
			alEffectf_(reverbEffect, AL_EAXREVERB_AIR_ABSORPTION_GAINHF, r.flAirAbsorptionGainHF);
			alEffectf_(reverbEffect, AL_EAXREVERB_HFREFERENCE, r.flHFReference);
			alEffectf_(reverbEffect, AL_EAXREVERB_LFREFERENCE, r.flLFReference);
			alEffectf_(reverbEffect, AL_EAXREVERB_ROOM_ROLLOFF_FACTOR, r.flRoomRolloffFactor);
			alEffecti_(reverbEffect, AL_EAXREVERB_DECAY_HFLIMIT, r.iDecayHFLimit);
		}
		else {
			// (no EAX reverb: the standard one, with the same numbers it has)
			alEffecti_(reverbEffect, AL_EFFECT_TYPE, AL_EFFECT_REVERB);
			alEffectf_(reverbEffect, AL_REVERB_DENSITY, r.flDensity);
			alEffectf_(reverbEffect, AL_REVERB_DIFFUSION, r.flDiffusion);
			alEffectf_(reverbEffect, AL_REVERB_GAIN, r.flGain);
			alEffectf_(reverbEffect, AL_REVERB_GAINHF, r.flGainHF);
			alEffectf_(reverbEffect, AL_REVERB_DECAY_TIME, r.flDecayTime);
			alEffectf_(reverbEffect, AL_REVERB_DECAY_HFRATIO, r.flDecayHFRatio);
			alEffectf_(reverbEffect, AL_REVERB_REFLECTIONS_GAIN, r.flReflectionsGain);
			alEffectf_(reverbEffect, AL_REVERB_REFLECTIONS_DELAY, r.flReflectionsDelay);
			alEffectf_(reverbEffect, AL_REVERB_LATE_REVERB_GAIN, r.flLateReverbGain);
			alEffectf_(reverbEffect, AL_REVERB_LATE_REVERB_DELAY, r.flLateReverbDelay);
			alEffectf_(reverbEffect, AL_REVERB_AIR_ABSORPTION_GAINHF, r.flAirAbsorptionGainHF);
			alEffectf_(reverbEffect, AL_REVERB_ROOM_ROLLOFF_FACTOR, r.flRoomRolloffFactor);
			alEffecti_(reverbEffect, AL_REVERB_DECAY_HFLIMIT, r.iDecayHFLimit);
		}
		alGenAuxiliaryEffectSlots_(1, &reverbSlot);
		alAuxiliaryEffectSloti_(reverbSlot, AL_EFFECTSLOT_EFFECT, (ALint)reverbEffect);
		efx = alGetError() == AL_NO_ERROR;
		if (!efx)
			printf("WARNING: the reverb could not be set up (EFX)\n");
	}

	// a source's send 0: into the reverb (a sound of the world, with Reverb on) or dry
	void setReverbSend(ALuint src, bool world) {
		if (!efx)
			return;
		const bool wet = world && reverbOn;
		alSource3i(src, AL_AUXILIARY_SEND_FILTER, wet ? (ALint)reverbSlot : AL_EFFECTSLOT_NULL, 0, AL_FILTER_NULL);
		// distance takes the highs away (only with the reverb: the original had no such thing)
		alSourcef(src, AL_AIR_ABSORPTION_FACTOR, wet ? 1.0f : 0.0f);
	}

	// the two options applied: HRTF by resetting the device (only when it changed), the reverb
	// to the sounds playing now and to every later one
	void applySpatialSettings() {
		if (!initialised)
			return;
		const int hrtf = g_settings.value("soundHRTF", false) ? 1 : 0;
		if (hrtf != hrtfApplied && alcResetDeviceSOFT_) {
			alcResetDeviceSOFT_(device, deviceAttributes(hrtf).data());
			ALCint status = 0;
			alcGetIntegerv(device, ALC_HRTF_STATUS_SOFT, 1, &status);
			const char* name = status == ALC_HRTF_ENABLED_SOFT ? alcGetString(device, ALC_HRTF_SPECIFIER_SOFT) : nullptr;
			printf("Sound: HRTF %s (status 0x%X%s%s)\n", hrtf ? "asked for" : "off", status,
				name ? ", " : "", name ? name : "");
		}
		hrtfApplied = hrtf;
		sound3D = g_settings.value("sound3D", true);
		const bool reverb = g_settings.value("soundReverb", false);
		if (reverb != reverbOn) {
			reverbOn = reverb;
			for (size_t i = 0; i < MAX_SOURCES; i++) {
				ALint rel = AL_TRUE;
				alGetSourcei(sources[i], AL_SOURCE_RELATIVE, &rel);
				setReverbSend(sources[i], rel == AL_FALSE);
			}
			for (auto src : loopSources)
				setReverbSend(src, true);
			for (int i = 0; i < AMBIENT_LOOPS; i++)
				setReverbSend(ambientLoopSources[i], !ambientLoopAtListener[i]);
			for (auto src : ambientShotSources) {
				ALint rel = AL_TRUE;
				alGetSourcei(src, AL_SOURCE_RELATIVE, &rel);
				setReverbSend(src, rel == AL_FALSE);
			}
		}
	}

	// When a sound's first loud moment begins (a thunder's clap after its quiet lead-in), seconds:
	// in 10 ms steps, the first within 10 dB of its loudest, back to where it rose (15 dB below
	// that, at most 0.3 s before)
	static float FindOnset(const std::vector<int16_t>& samples, size_t ch, uint32_t rate) {
		const size_t step = std::max<size_t>(1, rate / 100), frames = samples.size() / ch, n = frames / step;
		if (n == 0)
			return 0.0f;
		std::vector<float> db(n);
		float top = -200.0f;
		for (size_t k = 0; k < n; k++) {
			double sum = 0.0;
			for (size_t f = k * step; f < (k + 1) * step; f++) {
				const double v = samples[f * ch] / 32768.0;
				sum += v * v;
			}
			db[k] = 10.0f * std::log10((float)(sum / step) + 1e-10f);
			top = std::max(top, db[k]);
		}
		size_t i = 0;
		while (i < n && db[i] < top - 10.0f)
			i++;
		size_t j = i;
		while (j > 0 && i - j < 30 && db[j - 1] > db[i] - 15.0f)
			j--;
		return (float)(j * step) / (float)rate;
	}

	// stereo: a two-channel file kept in stereo (for a sound around the listener; a stereo buffer
	// is never placed in the world), else its first channel
	// A sound's buffer, loaded once. "file.wav#a-b": only the seconds a to b of it (one peal out of
	// a recording of several), faded in and out over 10 ms
	std::optional<ALuint> getSoundBuf(const std::string& fileSpec, bool stereo = false) {
		const std::string key = stereo ? fileSpec + "|stereo" : fileSpec;
		std::string filePath = fileSpec;
		float sliceFrom = 0.0f, sliceTo = -1.0f;
		if (const size_t hash = fileSpec.rfind('#'); hash != std::string::npos) {
			filePath = fileSpec.substr(0, hash);
			if (sscanf(fileSpec.c_str() + hash + 1, "%f-%f", &sliceFrom, &sliceTo) != 2)
				sliceFrom = 0.0f, sliceTo = -1.0f;
		}
		auto it = sndBufCache.find(key);
		ALuint buf;
		if (it != sndBufCache.end()) {
			if (!it->second)
				return std::nullopt;
			buf = it->second;
		}
		else {
			char* wavdata; int wavsize;
			if (!FileExists(filePath.c_str())) {
				// (said once: the missing file is cached as missing)
				printf("Sound: %s not found\n", filePath.c_str());
				sndBufCache[key] = 0;
				return std::nullopt;
			}
			LoadFile(filePath.c_str(), &wavdata, &wavsize);

			WavDocument wav;
			BinaryReader br(wavdata);
			br.end = wavdata + wavsize;
			wav.read(br);
			free(wavdata);

			std::vector<int16_t> samples;
			WavSampleReader wsr(&wav);
			const bool two = stereo && wav.numChannels == 2;
			while (wsr.available()) {
				samples.push_back((int16_t)(wsr.nextSample() * 32767.0f));
				if (two)
					samples.push_back((int16_t)(wsr.secondChannel() * 32767.0f));
			}

			if (sliceTo > sliceFrom) {
				const size_t ch = two ? 2 : 1, frames = samples.size() / ch;
				const size_t a = std::min(frames, (size_t)(sliceFrom * wav.samplesPerSec));
				const size_t b = std::min(frames, (size_t)(sliceTo * wav.samplesPerSec));
				samples = std::vector<int16_t>(samples.begin() + a * ch, samples.begin() + std::max(a, b) * ch);
				const size_t n = samples.size() / ch, ramp = std::min(n / 2, (size_t)(wav.samplesPerSec / 100));
				for (size_t i = 0; i < ramp; i++)
					for (size_t c = 0; c < ch; c++) {
						const float g = (float)i / (float)ramp;
						samples[i * ch + c] = (int16_t)(samples[i * ch + c] * g);
						samples[(n - 1 - i) * ch + c] = (int16_t)(samples[(n - 1 - i) * ch + c] * g);
					}
			}
			if (samples.empty())
				return std::nullopt;
			sndOnset[fileSpec] = FindOnset(samples, two ? 2 : 1, wav.samplesPerSec);
			alGenBuffers(1, &buf);
			alBufferData(buf, two ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16, samples.data(), samples.size() * 2, wav.samplesPerSec);
			sndBufCache[key] = buf;
		}
		return buf;
	}

	~OALSoundPlayer() {
		if (musicLoadingThread.joinable())
			musicLoadingThread.join();
		deinit();
	}

	void init() override {
		if (initialised) return;
		const std::string want = wantedDevice(true);
		device = alcOpenDevice(want.empty() ? nullptr : want.c_str());
		openedAs = want;
		if (!device && !want.empty()) {
			device = alcOpenDevice(nullptr);
			openedAs.clear();
		}
		if (!device) {
			printf("Sound: no output to play on\n");
			return;
		}
		// enough sources for every voice (OpenAL Soft's own default: 256 together); the output
		// limiter on, so that a loud thunder clap on top of a battle is squashed, not clipped
		const ALCint attrs[] = { ALC_MONO_SOURCES, MONO_SOURCES, ALC_STEREO_SOURCES, STEREO_SOURCES, ALC_OUTPUT_LIMITER_SOFT, ALC_TRUE, 0 };
		context = alcCreateContext(device, attrs);
		if (!context)
			context = alcCreateContext(device, nullptr);
		alcMakeContextCurrent(context);
		alGenSources(MAX_SOURCES, sources.data());
		alGenSources(1, &musicSource);
		alGenSources(MAX_LOOPS, loopSources.data());
		alGenSources(AMBIENT_LOOPS, ambientLoopSources.data());
		alGenSources(AMBIENT_SHOTS, ambientShotSources.data());
		// the world's sources the blocking looks at in turn: the ambience's and the scripts' loops
		// first (always heard), then the rest
		allSources.clear();
		allSources.insert(allSources.end(), ambientLoopSources.begin(), ambientLoopSources.end());
		allSources.insert(allSources.end(), loopSources.begin(), loopSources.end());
		allSources.insert(allSources.end(), ambientShotSources.begin(), ambientShotSources.end());
		allSources.insert(allSources.end(), sources.begin(), sources.end());
		placed.clear();
		// the music as it is, without HRTF's virtual speakers
		alSourcei(musicSource, AL_DIRECT_CHANNELS_SOFT, AL_TRUE);
		if (alcIsExtensionPresent(device, "ALC_SOFT_HRTF"))
			alcResetDeviceSOFT_ = (LPALCRESETDEVICESOFT)alcGetProcAddress(device, "alcResetDeviceSOFT");
		if (alcIsExtensionPresent(device, "ALC_SOFT_reopen_device"))
			alcReopenDeviceSOFT_ = (LPALCREOPENDEVICESOFT)alcGetProcAddress(device, "alcReopenDeviceSOFT");
		if (alcIsExtensionPresent(nullptr, "ALC_SOFT_system_events")) {
			auto control = (LPALCEVENTCONTROLSOFT)alcGetProcAddress(nullptr, "alcEventControlSOFT");
			auto callback = (LPALCEVENTCALLBACKSOFT)alcGetProcAddress(nullptr, "alcEventCallbackSOFT");
			if (control && callback) {
				const ALCenum events[] = { ALC_EVENT_TYPE_DEFAULT_DEVICE_CHANGED_SOFT, ALC_EVENT_TYPE_DEVICE_ADDED_SOFT, ALC_EVENT_TYPE_DEVICE_REMOVED_SOFT };
				callback(&OALSoundPlayer::onSystemEvent, this);
				control(3, events, ALC_TRUE);
			}
		}
		printf("Sound: output %s%s%s\n", currentOutputDevice().c_str(), openedAs.empty() ? " (the system's default, followed)" : "",
			alcReopenDeviceSOFT_ ? "" : " (switching outputs needs a restart: no ALC_SOFT_reopen_device)");
		for (const std::string& n : listDevices())
			printf("Sound: an output there: %s\n", n.c_str());
		initEfx();
		initFilter();
		initialised = true;
		{
			ALCint mono = 0, stereo = 0;
			alcGetIntegerv(device, ALC_MONO_SOURCES, 1, &mono);
			alcGetIntegerv(device, ALC_STEREO_SOURCES, 1, &stereo);
			printf("Sound: %d mono and %d stereo sources, low-pass filter %s\n", mono, stereo, lowpassFilter ? "on" : "off");
		}
		// (HRTF off at the start: the device left as OpenAL Soft opened it)
		hrtfApplied = 0;
		applySpatialSettings();
	}
	void deinit() override {
		if (!initialised) return;
		alDeleteSources(sources.size(), sources.data());
		alDeleteSources(1, &musicSource);
		alDeleteSources(MAX_LOOPS, loopSources.data());
		for (auto& f : loopFiles)
			f.clear();
		alDeleteSources(AMBIENT_LOOPS, ambientLoopSources.data());
		alDeleteSources(AMBIENT_SHOTS, ambientShotSources.data());
		for (auto& f : ambientLoopFiles)
			f.clear();
		if (lowpassFilter) {
			alDeleteFilters_(1, &lowpassFilter);
			lowpassFilter = 0;
		}
		for (auto& e : sndBufCache) {
			alDeleteBuffers(1, &e.second);
		}
		sndBufCache.clear();
		if (musicBuffer)
			alDeleteBuffers(1, &musicBuffer);
		if (efx) {
			alDeleteAuxiliaryEffectSlots_(1, &reverbSlot);
			alDeleteEffects_(1, &reverbEffect);
			efx = false;
		}
		reverbOn = false;
		hrtfApplied = -1;
		if (alcIsExtensionPresent(nullptr, "ALC_SOFT_system_events"))
			if (auto callback = (LPALCEVENTCALLBACKSOFT)alcGetProcAddress(nullptr, "alcEventCallbackSOFT"))
				callback(nullptr, nullptr);
		alcReopenDeviceSOFT_ = nullptr;
		openedAs = "-";
		alcDestroyContext(context);
		alcCloseDevice(device);
		device = nullptr;
		initialised = false;
	}

	bool checkSoundPlayedRecently(const std::string& filePath) {
		const auto currentTime = std::chrono::steady_clock::now();
		if (auto it = lastTimePlayedMap.find(filePath); it != lastTimePlayedMap.end()) {
			if (currentTime - it->second < std::chrono::milliseconds(75)) {
				return true;
			}
		}
		lastTimePlayedMap[filePath] = currentTime;
		return false;
	}

	// a free source, or the one playing the farthest sound beyond `distance`; -1: none
	int takeSource(float distance) {
		int farthest = -1;
		for (size_t i = 0; i < MAX_SOURCES; i++) {
			ALint val;
			alGetSourcei(sources[i], AL_SOURCE_STATE, &val);
			if (val != AL_PLAYING)
				return (int)i;
			if (sourceDistance[i] > distance && (farthest < 0 || sourceDistance[i] > sourceDistance[farthest]))
				farthest = (int)i;
		}
		if (farthest >= 0)
			alSourceStop(sources[farthest]);
		return farthest;
	}

	void playSound(const std::string& filePath, const std::string& key) override {
		const auto now = std::chrono::steady_clock::now();
		if (auto it = lastKeyPlayed.find(key); it != lastKeyPlayed.end() && now - it->second < std::chrono::milliseconds(400))
			return;
		lastKeyPlayed[key] = now;
		playSound(filePath);
	}

	void playSound(const std::string& filePath) override {
		if (checkSoundPlayedRecently(filePath))
			return;

		const auto optBuffer = getSoundBuf(filePath);
		if (!optBuffer) {
			printf("WARNING: Sound \"%s\" not found\n", filePath.c_str());
			return;
		}

		const int took = takeSource(0.0f);
		for (size_t i = (size_t)std::max(took, 0); took >= 0 && i == (size_t)took; i++) {
			{
				sourceDistance[i] = 0.0f;
				auto src = sources[i];
				alSourcei(src, AL_BUFFER, *optBuffer);
				alSourcef(src, AL_MIN_GAIN, 1.0f);
				placeDry(src, g_renderSettings.effectsVolume, 1.0f);
				alSourcei(src, AL_SOURCE_RELATIVE, AL_TRUE);
				alSource3f(src, AL_POSITION, 0.0f, 0.0f, 0.0f);
				setReverbSend(src, false);
				alSourcePlay(src);
				sourceOwners[i] = soundOwner;
				break;
			}
		}
	}

	void stopSoundsOf(uint32_t owner) override {
		if (!owner)
			return;
		for (size_t i = 0; i < MAX_SOURCES; i++)
			if (sourceOwners[i] == owner) {
				alSourceStop(sources[i]);
				sourceOwners[i] = 0;
			}
	}

	void playSound3D(const std::string& filePath, const Vector3& pos, float refDist, float maxDist) override {
		if ((pos - listenerPosition).sqlen3() > maxDist * maxDist)
			return;

		if (checkSoundPlayedRecently(filePath))
			return;

		const auto optBuffer = getSoundBuf(filePath);
		if (!optBuffer) {
			printf("WARNING: Sound \"%s\" not found\n", filePath.c_str());
			return;
		}

		const float distance = std::sqrt((pos - listenerPosition).sqlen3());
		const int took = takeSource(distance);
		for (size_t i = (size_t)std::max(took, 0); took >= 0 && i == (size_t)took; i++) {
			{
				sourceDistance[i] = distance;
				auto src = sources[i];
				alSourcei(src, AL_BUFFER, *optBuffer);
				alSourcef(src, AL_MIN_GAIN, 0.0f);
				alSourcef(src, AL_GAIN, g_renderSettings.effectsVolume);
				alSourcei(src, AL_SOURCE_RELATIVE, AL_FALSE);
				// the options' 3D Sound off: at the listener, as loud as the distance makes it
				if (!g_settings.value("sound3D", true)) {
					const float d = std::sqrt((pos - listenerPosition).sqlen3());
					const float nearDist = std::max(refDist, 1.0f);
					const float gain = d <= nearDist ? 1.0f : std::clamp(nearDist / d, 0.0f, 1.0f);
					alSourcei(src, AL_SOURCE_RELATIVE, AL_TRUE);
					alSource3f(src, AL_POSITION, 0.0f, 0.0f, 0.0f);
					placeWorld(src, pos, g_renderSettings.effectsVolume * gain, 1.0f, true);
					setReverbSend(src, false);
					sourceOwners[i] = soundOwner;
					alSourcePlay(src);
					break;
				}
				alSourcef(src, AL_REFERENCE_DISTANCE, refDist);
				//alSourcef(src, AL_MAX_DISTANCE, maxDist);
				Vector3 fpos = pos * Vector3(1, 1, -1);
				alSourcefv(src, AL_POSITION, &fpos.x);
				placeWorld(src, pos, g_renderSettings.effectsVolume, 1.0f, true);
				setReverbSend(src, true);
				alSourcePlay(src);
				sourceOwners[i] = soundOwner;
				break;
			}
		}
	}

	void setLoop(int slot, const std::string& filePath, const Vector3& pos, float refDist, float gain, float pitch) override {
		if (!initialised || slot < 0 || slot >= MAX_LOOPS)
			return;
		const ALuint src = loopSources[slot];
		if (gain <= 0.0f || filePath.empty()) {
			alSourceStop(src);
			return;
		}
		const bool fresh = loopFiles[slot] != filePath;
		if (fresh) {
			const auto buf = getSoundBuf(filePath);
			if (!buf)
				return;
			alSourceStop(src);
			alSourcei(src, AL_BUFFER, *buf);
			loopFiles[slot] = filePath;
			setReverbSend(src, true);
		}
		alSourcei(src, AL_LOOPING, AL_TRUE);
		alSourcei(src, AL_SOURCE_RELATIVE, AL_FALSE);
		alSourcef(src, AL_MIN_GAIN, 0.0f);
		alSourcef(src, AL_REFERENCE_DISTANCE, refDist);
		alSourcef(src, AL_ROLLOFF_FACTOR, 1.5f);
		placeWorld(src, pos, gain * g_renderSettings.effectsVolume, 1.0f, fresh);
		alSourcef(src, AL_PITCH, pitch);
		Vector3 fpos = pos * Vector3(1, 1, -1);
		alSourcefv(src, AL_POSITION, &fpos.x);
		ALint state;
		alGetSourcei(src, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING)
			alSourcePlay(src);
	}

	// a voice of the ambience set as v asks (its buffer already on it)
	void placeAmbient(ALuint src, const AmbientVoice& v, bool fresh) {
		alSourcef(src, AL_MIN_GAIN, 0.0f);
		alSourcef(src, AL_MAX_GAIN, AMBIENT_MAX_GAIN);
		const float gain = std::max(0.0f, v.gain) * g_renderSettings.ambienceVolume * AMBIENCE_LEVEL;
		alSourcef(src, AL_PITCH, std::clamp(v.pitch, 0.5f, 2.0f));
		if (v.atListener || !v.blockable)
			placeDry(src, gain, v.lowpass);
		else
			placeWorld(src, v.pos, gain, v.lowpass, fresh);
		if (v.atListener) {
			alSourcei(src, AL_SOURCE_RELATIVE, AL_TRUE);
			alSource3f(src, AL_POSITION, 0.0f, 0.0f, 0.0f);
			alSourcef(src, AL_ROLLOFF_FACTOR, 0.0f);
		}
		else {
			alSourcei(src, AL_SOURCE_RELATIVE, AL_FALSE);
			alSourcef(src, AL_REFERENCE_DISTANCE, std::max(v.refDist, 0.1f));
			alSourcef(src, AL_ROLLOFF_FACTOR, v.rolloff);
			Vector3 fpos = v.pos * Vector3(1, 1, -1);
			alSourcefv(src, AL_POSITION, &fpos.x);
		}
	}

	void setAmbientLoop(int slot, const std::string& filePath, const AmbientVoice& v) override {
		if (!initialised || slot < 0 || slot >= AMBIENT_LOOPS)
			return;
		const ALuint src = ambientLoopSources[slot];
		if (v.gain <= 0.0f || filePath.empty()) {
			ALint state;
			alGetSourcei(src, AL_SOURCE_STATE, &state);
			if (state == AL_PLAYING)
				alSourceStop(src);
			return;
		}
		ALint playing;
		alGetSourcei(src, AL_SOURCE_STATE, &playing);
		const bool fresh = ambientLoopFiles[slot] != filePath || ambientLoopAtListener[slot] != v.atListener || playing != AL_PLAYING;
		if (ambientLoopFiles[slot] != filePath || ambientLoopAtListener[slot] != v.atListener) {
			const auto buf = getSoundBuf(filePath, v.atListener);
			if (!buf)
				return;
			alSourceStop(src);
			alSourcei(src, AL_BUFFER, *buf);
			alSourcei(src, AL_LOOPING, AL_TRUE);
			ambientLoopFiles[slot] = filePath;
			ambientLoopAtListener[slot] = v.atListener;
			setReverbSend(src, !v.atListener);
		}
		placeAmbient(src, v, fresh);
		ALint state;
		alGetSourcei(src, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING) {
			// (a loop started anywhere in it, so that two of the same file never play in step)
			alSourcePlay(src);
			ALint size = 0, bits = 16, channels = 1;
			ALint buf = 0;
			alGetSourcei(src, AL_BUFFER, &buf);
			alGetBufferi((ALuint)buf, AL_SIZE, &size);
			alGetBufferi((ALuint)buf, AL_BITS, &bits);
			alGetBufferi((ALuint)buf, AL_CHANNELS, &channels);
			const ALint frames = size / std::max(1, bits / 8 * channels);
			if (frames > 1)
				alSourcei(src, AL_SAMPLE_OFFSET, (ALint)((uint32_t)(src * 2654435761u + SDL_GetTicks() * 40503u) % (uint32_t)frames));
		}
	}

	void playAmbientSound(const std::string& filePath, const AmbientVoice& v) override {
		if (!initialised || v.gain <= 0.0f || g_renderSettings.ambienceVolume <= 0.0f)
			return;
		// how loud it is at the listener (to choose which to replace)
		float heard = v.gain;
		if (!v.atListener) {
			const float d = std::sqrt((v.pos - listenerPosition).sqlen3());
			const float ref = std::max(v.refDist, 0.1f);
			heard *= ref / (ref + v.rolloff * std::max(0.0f, d - ref));
		}
		int slot = -1;
		for (int i = 0; i < AMBIENT_SHOTS; i++) {
			ALint state;
			alGetSourcei(ambientShotSources[i], AL_SOURCE_STATE, &state);
			if (state != AL_PLAYING) { slot = i; break; }
			if (ambientShotGain[i] < heard && (slot < 0 || ambientShotGain[i] < ambientShotGain[slot]))
				slot = i;
		}
		if (slot < 0)
			return;
		const auto buf = getSoundBuf(filePath, v.atListener);
		if (!buf) {
			printf("WARNING: Sound \"%s\" not found\n", filePath.c_str());
			return;
		}
		const ALuint src = ambientShotSources[slot];
		alSourceStop(src);
		alSourcei(src, AL_BUFFER, *buf);
		alSourcei(src, AL_LOOPING, AL_FALSE);
		placeAmbient(src, v, true);
		setReverbSend(src, !v.atListener);
		ambientShotGain[slot] = heard;
		alSourcePlay(src);
		if (v.offset > 0.0f)
			alSourcef(src, AL_SEC_OFFSET, v.offset);
	}

	float soundOnset(const std::string& filePath) override {
		if (!initialised || !getSoundBuf(filePath))
			return 0.0f;
		const auto it = sndOnset.find(filePath);
		return it != sndOnset.end() ? it->second : 0.0f;
	}

	void stopAmbience() override {
		if (!initialised)
			return;
		for (auto src : ambientLoopSources)
			alSourceStop(src);
		for (auto src : ambientShotSources)
			alSourceStop(src);
	}

	virtual void setListenerPosition(const Vector3& pos, const Vector3& at) override {
		Vector3 fpos = pos * Vector3(1, 1, -1);
		alListenerfv(AL_POSITION, &fpos.x);
		float orient[6] = { at.x, at.y, -at.z, 0.0f, 1.0f, 0.0f };
		alListenerfv(AL_ORIENTATION, orient);
		listenerPosition = pos;
		Vector3 f(at.x, 0.0f, at.z);
		if (f.sqlen3() > 1e-6f)
			listenerForward = f.normal();
	}

	void playMusicImp(const std::string& filePath) {
		if (!FileExists(filePath.c_str()))
			return;
		LoadFile(filePath.c_str(), &streamBytes, &streamSize);
		streamPtr = streamBytes;

		mpg123_init();
		mHandle = mpg123_new(nullptr, nullptr);
		mpg123_replace_reader_handle(mHandle,
			[](void* file, void* out, size_t len) -> ptrdiff_t {
				OALSoundPlayer* self = (OALSoundPlayer*)file;
				size_t clen = len;
				if (self->streamPtr - self->streamBytes + len > self->streamSize)
					clen = self->streamSize - (self->streamPtr - self->streamBytes);
				memcpy(out, self->streamPtr, clen);
				self->streamPtr += clen;
				return clen;
			},
			[](void* file, off_t off, int mode) -> off_t {
				OALSoundPlayer* self = (OALSoundPlayer*)file;
				if (mode == SEEK_SET) self->streamPtr = self->streamBytes + off;
				else if (mode == SEEK_CUR) self->streamPtr += off;
				else if (mode == SEEK_END) self->streamPtr = self->streamBytes + self->streamSize + off;
				return self->streamPtr - self->streamBytes;
			},
			nullptr
		);
		
		// allowed formats
		const long* supRates; size_t numSupRates;
		mpg123_rates(&supRates, &numSupRates);
		mpg123_format_none(mHandle);
		for (size_t i = 0; i < numSupRates; i++)
			mpg123_format(mHandle, supRates[i], MPG123_MONO | MPG123_STEREO, MPG123_ENC_SIGNED_16);

		mpg123_open_handle(mHandle, this);
		long mRate; int mChannels, mEncoding;
		mpg123_getformat(mHandle, &mRate, &mChannels, &mEncoding);
		mpg123_format_none(mHandle);
		mpg123_format(mHandle, mRate, mChannels, mEncoding);

		int numSamples;
		numSamples = mpg123_length(mHandle);
		int16_t* samples = new int16_t[numSamples * mChannels];
		size_t rread = 0;
		mpg123_read(mHandle, (unsigned char*)samples, numSamples * mChannels * 2, &rread);

		alSourceStop(musicSource);
		alSourcei(musicSource, AL_BUFFER, 0);

		if (musicBuffer) {
			alDeleteBuffers(1, &musicBuffer);
		}
		alGenBuffers(1, &musicBuffer);
		alBufferData(musicBuffer, (mChannels == 2) ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16, samples, numSamples * mChannels * 2, mRate);
		delete [] samples;
		// the decoder and the file's bytes: done with once the samples are in the buffer (each
		// track had kept its own for good)
		mpg123_close(mHandle);
		mpg123_delete(mHandle);
		mHandle = nullptr;
		free(streamBytes);
		streamBytes = streamPtr = nullptr;
		streamSize = 0;

		alSourcei(musicSource, AL_BUFFER, musicBuffer);
		alSourcei(musicSource, AL_SOURCE_RELATIVE, AL_TRUE);
		alSource3f(musicSource, AL_POSITION, 0.0f, 0.0f, 0.0f);
		alSourcef(musicSource, AL_GAIN, g_renderSettings.musicVolume);
		alSourcePlay(musicSource);
	}

	// the Music switch (Options > Sound): off, the music playing stops at once and none starts;
	// on again, the last track asked for (by the menus or the game's scripts) plays from its start
	std::string lastMusicPath;
	bool musicWasEnabled = true;
	virtual void playMusic(const std::string& filePath) override {
		lastMusicPath = filePath;
		if (!g_settings.value<bool>("musicEnabled", true))
			return;
		if (musicLoadingThread.joinable())
			musicLoadingThread.join();
		isMusicLoading = true;
		fadeStart = fadeEnd = 0; // (a fade-out still going: the new music plays at its volume)
		musicLoadingThread = std::thread([this,filePath]() {
			playMusicImp(filePath);
			isMusicLoading = false;
		});
	}

	virtual void applyVolumes() override {
		if (!initialised)
			return;
		const bool musicEnabled = g_settings.value<bool>("musicEnabled", true);
		if (!musicEnabled && musicWasEnabled)
			stopMusic(0.0f);
		else if (musicEnabled && !musicWasEnabled && !lastMusicPath.empty() && !isMusicPlaying()) {
			musicWasEnabled = true;
			playMusic(lastMusicPath);
		}
		musicWasEnabled = musicEnabled;
		alSourcef(musicSource, AL_GAIN, g_renderSettings.musicVolume);
		for (auto src : sources) {
			placed[src].gain = g_renderSettings.effectsVolume;
			applyPlaced(src);
		}
		applySpatialSettings();
		followOutput(false);
		if (wantedDevice(false) != openedAs)
			followOutput(true);
	}

	// the music's fade-out (stopMusic): from its volume to nothing between these SDL ticks
	uint32_t fadeStart = 0, fadeEnd = 0;
	virtual void stopMusic(float fadeSeconds) override {
		if (!initialised)
			return;
		if (musicLoadingThread.joinable())
			musicLoadingThread.join();
		if (fadeSeconds <= 0.0f) {
			alSourceStop(musicSource);
			fadeStart = fadeEnd = 0;
			return;
		}
		fadeStart = SDL_GetTicks();
		fadeEnd = fadeStart + (uint32_t)(fadeSeconds * 1000.0f);
	}
	virtual void update() override {
		if (!initialised)
			return;
		followOutput(false);
		updateBlocking();
		if (!fadeEnd)
			return;
		const uint32_t now = SDL_GetTicks();
		if (now >= fadeEnd) {
			alSourceStop(musicSource);
			alSourcef(musicSource, AL_GAIN, g_renderSettings.musicVolume);
			fadeStart = fadeEnd = 0;
			return;
		}
		const float left = (float)(fadeEnd - now) / (float)(fadeEnd - fadeStart);
		alSourcef(musicSource, AL_GAIN, g_renderSettings.musicVolume * left);
	}

	// the PCM stream (streamBegin): its own source, a buffer per block, deleted once played
	ALuint streamSource = 0;
	int streamRate = 0, streamChannels = 0;
	double streamSeconds = 0.0; // queued and not yet played
	std::vector<std::pair<ALuint, double>> streamBuffers; // in the order queued, with their seconds
	void streamUnqueue() {
		ALint processed = 0;
		alGetSourcei(streamSource, AL_BUFFERS_PROCESSED, &processed);
		while (processed-- > 0 && !streamBuffers.empty()) {
			ALuint buf = 0;
			alSourceUnqueueBuffers(streamSource, 1, &buf);
			for (auto it = streamBuffers.begin(); it != streamBuffers.end(); ++it)
				if (it->first == buf) {
					streamSeconds -= it->second;
					streamBuffers.erase(it);
					break;
				}
			alDeleteBuffers(1, &buf);
		}
	}
	virtual bool streamBegin(int rate, int channels) override {
		if (!initialised || rate <= 0 || (channels != 1 && channels != 2))
			return false;
		streamEnd();
		alGenSources(1, &streamSource);
		alSourcei(streamSource, AL_DIRECT_CHANNELS_SOFT, AL_TRUE);
		alSourcei(streamSource, AL_SOURCE_RELATIVE, AL_TRUE);
		alSource3f(streamSource, AL_POSITION, 0.0f, 0.0f, 0.0f);
		// (a video's sound: at the music's volume)
		alSourcef(streamSource, AL_GAIN, std::max(g_renderSettings.musicVolume, g_renderSettings.effectsVolume));
		streamRate = rate;
		streamChannels = channels;
		streamSeconds = 0.0;
		return true;
	}
	virtual void streamQueue(const void* data, size_t bytes) override {
		if (!streamSource || !bytes)
			return;
		streamUnqueue();
		ALuint buf = 0;
		alGenBuffers(1, &buf);
		alBufferData(buf, streamChannels == 2 ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16, data, (ALsizei)bytes, streamRate);
		alSourceQueueBuffers(streamSource, 1, &buf);
		const double seconds = (double)bytes / (2.0 * streamChannels * streamRate);
		streamBuffers.emplace_back(buf, seconds);
		streamSeconds += seconds;
		ALint state = 0;
		alGetSourcei(streamSource, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING)
			alSourcePlay(streamSource);
	}
	virtual double streamQueuedSeconds() override {
		if (!streamSource)
			return 0.0;
		streamUnqueue();
		return streamSeconds;
	}
	virtual void streamEnd() override {
		if (!streamSource)
			return;
		alSourceStop(streamSource);
		ALint queued = 0;
		alGetSourcei(streamSource, AL_BUFFERS_QUEUED, &queued);
		while (queued-- > 0) {
			ALuint buf = 0;
			alSourceUnqueueBuffers(streamSource, 1, &buf);
			alDeleteBuffers(1, &buf);
		}
		alDeleteSources(1, &streamSource);
		streamSource = 0;
		streamBuffers.clear();
		streamSeconds = 0.0;
	}

	virtual bool isMusicPlaying() override {
		ALint val;
		alGetSourcei(musicSource, AL_SOURCE_STATE, &val);
		return val == AL_PLAYING || isMusicLoading;
	}
};

std::unique_ptr<SoundPlayer> SoundPlayer::s_soundPlayer = nullptr;
SoundPlayer* SoundPlayer::getSoundPlayer() {
	if (!s_soundPlayer) {
		s_soundPlayer = std::make_unique<OALSoundPlayer>();
		s_soundPlayer->init();
	}
	return s_soundPlayer.get();
}
