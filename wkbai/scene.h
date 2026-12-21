// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <functional>
#include <map>
#include <unordered_map>
#include <vector>
#include "util/vecmat.h"
#include "mesh.h"
#include "gfx/renderer.h"
#include "gfx/TextureCache.h"

struct Model;
struct ModelCache;

struct SceneEntity {
	Matrix transform;
	Model *model = nullptr;
	int color = 0;
	uint32_t animTime = 0;
	uint32_t flags = 0;
	// The renderer's, for motion vectors (FSR 3.1): the transform and animation time when the
	// entity was drawn in frame drawnFrame, and in the frame before that if previousValid
	Matrix drawnTransform, previousTransform;
	uint32_t drawnAnimTime = 0, previousAnimTime = 0;
	uint64_t drawnFrame = ~0ull;
	bool previousValid = false;
	// the ray-traced shadows' frame (DiligentRayShadows::frame) the entity was added to their
	// casters in: once a frame, though it is in a list per material
	uint64_t rtFrame = ~0ull;

	enum Flags {
		SEFLAG_NOLIGHTING = 1, // disable light shading on entity
		SEFLAG_ANIM_CLAMP_END = 2, // clamp to last anim frame instead of repeating animation from the beginning
		SEFLAG_STATIC_SHADOW = 4, // casts the original's static shadow on the terrain (HAS_STATIC_SHADOW)
		SEFLAG_BLOCKED = 8, // a building to be placed where it can't stand: drawn red
		SEFLAG_PLACEABLE = 16, // a field to be placed where it can be: drawn green
		SEFLAG_DYNAMIC_SHADOW = 32, // a unit drawn into the sun's shadow map (realCharacterShadows) instead of a blob
		SEFLAG_FALLOW = 64, // a field in winter (wkbai's seasons): drawn as bare soil
		SEFLAG_LEAVES = 128, // a broadleaf tree or bush (wkbai's seasons: autumn colours, dry in heat)
		SEFLAG_CHARRED = 256, // a tree or bush a wildfire burned: drawn black (and bare)
		SEFLAG_BARE = 512, // a tree without its leaves (winter, burnt): the materials other than its bark not drawn
		SEFLAG_WIND = 1024, // a tree or bush: bends in the wind (Wind.h; RenderSettings::windTrees)
		// (bits 11-15: the wind group, the renderer's; bits 16-19: how far a burning tree has charred,
		// 0-15, its colour that far towards SEFLAG_CHARRED's)
		SEFLAG_SCORCH_SHIFT = 16,
		// a ruin or an abandoned city's building (the Neutral Player's): no light out of its emissive
		// maps' windows and fires, though its textures are the standing buildings' (bit 20)
		SEFLAG_DARK = 1 << 20,
	};
};

struct Scene {
	//struct MaterialLess {
	//	bool operator() (const Material &a, const Material &b) const {
	//		int r = StrCICompare(a.textureFilename.c_str(), b.textureFilename.c_str());
	//		if (r == 0) return a.alphaTest < b.alphaTest;
	//		return r < 0;
	//	}
	//};

	struct MaterialInst {
		std::vector<SceneEntity*> list;
		texture tex;
	};

	struct MaterialKeyHash {
		size_t operator()(const std::pair<uint32_t, Model*>& k) const {
			return std::hash<Model*>()(k.second) ^ ((size_t)k.first * 0x9E3779B97F4A7C15ull);
		}
	};
	// a hash map: added to for every drawn object each frame
	std::unordered_map<std::pair<uint32_t, Model*>, MaterialInst, MaterialKeyHash> matInsts;
	TextureCache texCache;
	ModelCache *modelCache;

	Vector3 sunDirection = Vector3(1,1,1);
	uint32_t sunColor = 0xFFFFFF; // 0xRRGGBB

	void add(SceneEntity *ent);
	// Loads the model and its materials' textures without drawing it
	// a model's textures loaded (into RAM: the texture cache is lazy); upload: on the GPU at once
	// too (the level's own models)
	void prewarm(Model* model, bool upload = false);
	void clear();

	Scene(IRenderer *gfx, ModelCache *modelCache) : texCache(gfx, "Warrior Kings Game Set\\Textures\\"), modelCache(modelCache) { texCache.lazy = true; }
};