// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

struct IRenderer;
struct Terrain;
struct Camera;

// The original's sky: the cube of the map's sky_front/back/left/right/top.tga, faded into the
// fog colour near the horizon (see docs/re/sky-and-fog.md in the RE repository). Drawn behind
// everything at the start of the frame, on Diligent.
struct DiligentSkyRenderer {
	DiligentSkyRenderer(IRenderer* gfx, const Terrain* terrain, const Camera* camera);
	~DiligentSkyRenderer();
	// the frame's sky worked out (its light, the haze's tint, the buffers): at the frame's start
	void render();
	// and drawn, before the scene: the clouds left out where the depth pre-pass has something
	// before them (DiligentGfx's shadows.lightingDepth, when there is one)
	void draw();
	// the clouds over the land for a camera above them ("Clouds from above"): after the terrain
	void drawOver();
private:
	struct Impl;
	Impl* _impl;
};
