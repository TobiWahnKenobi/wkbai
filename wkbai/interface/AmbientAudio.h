// wkbai - the ambience: what the world sounds like around the camera (wkbai's own)
//
// The client's only: it reads the environment, the wind and the map and never changes the
// game, so it is not the simulation's (std:: math and any random numbers are fine here).
// The concept: docs/engine/ambient-audio.md. Each of its sounds can be switched off in the
// options' Ambience page (g_settings "ambienceWind", ...), all of it by its volume.
//
// Phase 1: the wind (the original's wind loops, in tiers by the wind's speed, swelling with
// its gusts, calmer in a wood's lee, a blizzard's howl) and the thunder (each lightning strike
// heard after the time its sound takes to come, a crack near, a muffled rumble far; distant
// rumbles in a thunderstorm). The waterfalls (EnvironmentView: UpdateWaterfallSounds) are
// switched with it.

#pragma once

#include "../util/vecmat.h"

struct Client;

// every frame, after the environment's view (UpdateEnvironmentView)
void UpdateAmbientAudio(Client* client);
// a lightning strike the client has just seen (EnvironmentView), for its thunder
void AmbientThunder(const Vector3& strike);
// whether one of the ambience's sounds is on (its options switch; the volume not counted)
bool AmbienceOn(const char* key);
