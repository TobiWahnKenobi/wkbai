// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "util/vecmat.h"

struct SoundPlayer {
	virtual ~SoundPlayer() = default;
	virtual void init() = 0;
	virtual void deinit() = 0;
	virtual void playSound(const std::string& filePath) = 0;
	// at the listener, at most one with this key within 0.4 s (a group order's acknowledgements)
	virtual void playSound(const std::string& filePath, const std::string& key) { playSound(filePath); }
	virtual void playSound3D(const std::string& filePath, const Vector3& pos, float refDist, float maxDist) = 0;
	virtual void setListenerPosition(const Vector3& pos, const Vector3& at) = 0;
	virtual void playMusic(const std::string& filePath) = 0;
	virtual bool isMusicPlaying() = 0;
	// the music stopped, at once or fading out over `fadeSeconds`; update() carries the fade on
	virtual void stopMusic(float fadeSeconds = 0.0f) {}
	virtual void update() {}
	// A stream of 16-bit PCM (the intro video's sound): begun with its rate and channels, fed
	// with blocks, the seconds still queued, ended
	virtual bool streamBegin(int rate, int channels) { return false; }
	virtual void streamQueue(const void* data, size_t bytes) {}
	virtual double streamQueuedSeconds() { return 0.0; }
	virtual void streamEnd() {}
	// STOP_SOUND: the sounds an object played stopped. soundOwner: the object id the next
	// playSound/playSound3D calls belong to (0: none, set back after them)
	uint32_t soundOwner = 0;
	virtual void stopSoundsOf(uint32_t owner) {}
	// Applies the music and effects volumes of g_renderSettings to what is playing (and the
	// "soundDevice" setting: the output switched to it)
	virtual void applyVolumes() {}
	// The sound outputs there are now (OpenAL Soft's names, as "soundDevice" holds them; empty
	// without sound), and the one playing
	virtual std::vector<std::string> outputDevices() { return {}; }
	virtual std::string currentOutputDevice() { return {}; }
	// A looping sound in one of MAX_LOOPS slots, set every frame: that file at that place, its
	// gain (0 stops it) and pitch: PLAY_LOOPED_SOUND's, times the effects volume (the waterfalls
	// are the ambience's: setAmbientLoop)
	static constexpr int MAX_LOOPS = 4;
	virtual void setLoop(int slot, const std::string& filePath, const Vector3& pos, float refDist, float gain, float pitch) {}

	// The ambience (interface/AmbientAudio.cpp): voices of its own, never taken from the units'
	// and the battle's sounds, all times the ambience volume (RenderSettings::ambienceVolume).
	// A loop in one of AMBIENT_LOOPS slots, set every frame (gain 0 stops it). atListener: around
	// the listener, without direction (pos ignored; a stereo file stays stereo); else at pos in
	// the world. lowpass: the high notes' gain, 1 clear .. 0 all muffled (EFX; ignored without it)
	static constexpr int AMBIENT_LOOPS = 70;
	// the ambience at 100 %: this much louder than its voices' gains (the original's ambient
	// recordings are quiet); a voice's gain may go above 1, up to AMBIENT_MAX_GAIN in all (the
	// thunder; OpenAL Soft's output limiter keeps it from clipping)
	static constexpr float AMBIENCE_LEVEL = 1.6f, AMBIENT_MAX_GAIN = 12.0f;
	struct AmbientVoice {
		Vector3 pos;
		bool atListener = false;
		float refDist = 20.0f, rolloff = 1.0f;
		float gain = 0.0f, pitch = 1.0f, lowpass = 1.0f;
		// behind the ground quieter and muffled (setBlocking); false: a sound only placed in a
		// direction round the listener (the wind), never blocked
		bool blockable = true;
		float offset = 0.0f; // a one-off's: started this far into it (seconds of the file)
	};
	virtual void setAmbientLoop(int slot, const std::string& filePath, const AmbientVoice& v) {}
	// A one-off ambient sound (a thunder clap, a bird's call; "file.wav#a-b": seconds a to b of it) in one of AMBIENT_SHOTS voices of its
	// own (all busy: the quietest replaced, if quieter than this one)
	static constexpr int AMBIENT_SHOTS = 12;
	virtual void playAmbientSound(const std::string& filePath, const AmbientVoice& v) {}
	// when a sound's first loud moment begins (a thunder's clap after its lead-in): seconds into
	// the file ("file.wav#a-b": into that slice), found when it is loaded; 0 if unknown
	virtual float soundOnset(const std::string& filePath) { return 0.0f; }
	// every ambient voice stopped (the map left)
	virtual void stopAmbience() {}

	// Sounds behind the ground: every sound placed in the world (the units', the buildings', the
	// scripts' loops, the ambience's) quieter and muffled by how much the ground stands between it
	// and the listener: blocking(from, to) gives 0 (clear) .. 1 (a mountain in the way); unset,
	// none. Worked out when a sound starts and for a few dozen playing ones a frame, eased.
	using Blocking = std::function<float(const Vector3& from, const Vector3& to)>;
	virtual void setBlocking(Blocking blocking) {}
	// how blocked an ambience loop is now (tests)
	virtual float ambientLoopBlocked(int slot) { return 0.0f; }

	static std::unique_ptr<SoundPlayer> s_soundPlayer;
	static SoundPlayer* getSoundPlayer();
};