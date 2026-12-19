// wkbai - the far land's trees (RenderSettings::farLandTrees)
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include <vector>

struct Model;
struct FarTerrain;

// Extend map's far rings carry woods as a colour alone; with this setting they get trees: each a
// picture of one of the level's own tree models (the ones the near ring's trees take, as the map
// grows them), seen from 8 sides around it and drawn as a quad facing the camera, lit as the far
// land (its sun and terrain shadows, sky, haze, snow). They cast no shadows: the woods' ground is
// darker already, and the ray-traced shadows would have to hold hundreds of thousands of them.
//
// The pictures (impostors) are drawn here on the CPU from the models' triangles and textures
// (a few models of a few hundred triangles: milliseconds), side-on (the far land is seen at a few
// degrees from above), with a rounded crown's normals for its light.

// Each model's pictures: views x cellW wide (its sides at 0, 45 ... 315 degrees around it, in its own
// space), cellH high; RGBA8, colour and coverage; normals RGBA8 (the view's right, up and towards
// the viewer, as 0-1)
struct FarTreePictures {
	static constexpr int VIEWS = 8, CELL_W = 64, CELL_H = 128;
	struct Size { float width, height, bottom; }; // the picture's frame in the model's units (bottom: its foot's height)
	int layers = 0;
	std::vector<uint32_t> colour, normal; // layers x CELL_H x (VIEWS * CELL_W)
	std::vector<Size> sizes;
};
FarTreePictures BakeFarTreePictures(const std::vector<Model*>& models);

// A far tree: its root (world units), and packed its turn (8 bits), size (8 bits, 0.75-1.35 of the
// model's), a random number (8 bits: its model by the level's mix) and the ground's slope (4
// bits along x, 4 along z, -0.6 to 0.6); its far vertex's horizon (FarVertex::horizon), for the far land's terrain shadow
struct FarTreeInstance { float x, y, z; uint32_t packed; uint32_t horizon[2]; };
// the trees of each of the far land's blocks (FarTerrain::blocks), for culling
struct FarTreeRange { uint32_t first, count; };

// The far land's trees: where its vertices' colours carry a forest share (FarVertex::colour's
// alpha, 128 + 127ths), on every triangle by its area, out to reach world units beyond the map
// (mapW x mapH world units from 0, 0); deterministic. ranges: per block of far.blocks.
void PlaceFarTrees(const FarTerrain& far, float mapW, float mapH, float reach,
	std::vector<FarTreeInstance>& trees, std::vector<FarTreeRange>& ranges);
