// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <string>
#include <map>
#include <set>
#include "renderer.h"

struct Bitmap;

struct TextureCache
{
	IRenderer *gfx;
	std::map<std::string, texture> loadedTextures;
	std::string directory;
	// its textures made lazy (IRenderer::CreateTextureLazy: under the GPU memory budget, uploaded
	// when drawn, evicted when unused): the scene's model textures
	bool lazy = false;
	// the file and its timestamp each texture was loaded from (hot reload)
	std::map<std::string, std::pair<std::string, uint64_t>> loadedFrom;

	texture loadTexture(const char *fn, int mipmaps);
	texture createTexture(const char* filename, int mipmaps, const Bitmap &bmp);

	texture getTexture(const char *filename, bool mipmaps = true);
	texture getTextureIfCached(const char* filename) const;

	// Hot reload: textures whose file changed since (a mod's or a loose file being edited) get the
	// new picture, in place, so everything that holds them shows it. Same size only (else a
	// restart). Every cache; returns how many were reloaded.
	static int ReloadChangedTextures();

	// Textures made from another file (the terrain's normal maps from its bump maps): that file and
	// its timestamp (dropChanged)
	std::map<std::string, std::pair<std::string, uint64_t>> derivedFrom;
	// Before a cache is used again (the terrain's on a restart of the same map): the textures whose
	// file changed or went since are freed and forgotten, to be loaded again; returns how many
	int dropChanged();
	// every texture freed and forgotten
	void freeAll();

	TextureCache(IRenderer *gfx, const std::string &directory = "") : gfx(gfx), directory(directory) { allCaches().insert(this); }
	~TextureCache() { allCaches().erase(this); }
	TextureCache(const TextureCache&) = delete;
	TextureCache& operator=(const TextureCache&) = delete;

private:
	static std::set<TextureCache*>& allCaches() { static std::set<TextureCache*> caches; return caches; }
};
