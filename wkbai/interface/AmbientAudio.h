// wkbai - the ambience: what the world sounds like around the camera (wkbai's own)
//
// The client's only: it reads the environment, the wind and the map and never changes the
// game, so it is not the simulation's (std:: math and any random numbers are fine here).
// The concept: docs/engine/ambient-audio.md. Each of its sounds can be switched off in the
// options' Ambience page (g_settings "ambienceWind", ...), all of it by its volume.
//
// The wind (the original's wind loops by the wind's speed, its gusts, the shelter, a blizzard's
// howl), the thunder (each strike after its sound's travel time: crack, peal, rumble), the
// waterfalls and rapids, the sea's shore by the waves and the wind, lakes and rivers, the land's
// birds and insects by day, night and season, rain, wildfire fronts, the buildings' own sounds and
// the village round them. Every sound in the world is muffled by the ground between it and the
// listener (SoundPlayer::setBlocking with TerrainBlocking).

#pragma once

#include "../util/vecmat.h"
#include <string>

struct Client;
struct GameChronicle;

// every frame, after the environment's view (UpdateEnvironmentView); the chronicle: the map's
// regions (forest, fields, mountains ...) and the fights going on (nullptr: none known)
void UpdateAmbientAudio(Client* client, const GameChronicle* chronicle);
// a lightning strike the client has just seen (EnvironmentView), for its thunder
void AmbientThunder(const Vector3& strike);
// a flash inside a thundercloud, without a bolt (EnvironmentView.cpp): its rumble, no clap
void AmbientCloudThunder(const Vector3& flash);
// whether one of the ambience's sounds is on (its options switch; the volume not counted)
bool AmbienceOn(const char* key);
// one of those groups' own volume (setting key + "Volume": 0..2, 1 by default), times the
// ambience volume as all are
float AmbienceVolume(const char* key);

// The F2 debugger's ambience tests (ClientInterface): what plays now, a few lines (the test runs'
// AMBIENCE lines); thunder from that far off ahead of the camera (no strike, no flash); one of the
// calls near the camera's focus: "gull", "owl", "wolf", "woodpecker", "duck", "sheep", "crash"
// (a wave), "crackle" (a fire's), "chop" (wood), "bell" (a church's)
std::string AmbientDebugText();
void AmbientDebugThunder(float distance);
void AmbientDebugCall(const std::string& kind);
