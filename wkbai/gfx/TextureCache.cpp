// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "TextureCache.h"
#include "../file.h"
#include "renderer.h"
#include "bitmap.h"
#include <cstdio>
#include <cstdlib>
#include <algorithm>

texture TextureCache::loadTexture(const char * fn, int mipmaps)
{
	Bitmap bm;
	if (FileExists(fn))
		// (a .dds or .ktx2 stays block-compressed, with its own mip levels: loadBitmap decodes it to
		// RGBA, four times the memory)
		bm = Bitmap::loadBitmapExact(Bitmap::replacementFile(fn, true).c_str());
	else
		return nullptr; //bm = LoadBitmap("netexfb.tga");
	texture t = lazy ? gfx->CreateTextureLazy(bm, mipmaps) : gfx->CreateTexture(bm, mipmaps);
	return t;
}

texture TextureCache::createTexture(const char* filename, int mipmaps, const Bitmap& bmp)
{
	texture t = gfx->CreateTexture(bmp, mipmaps);
	loadedTextures[filename] = t;
	return t;
}

texture TextureCache::getTexture(const char * filename, bool mipmaps) {
	auto it = loadedTextures.find(filename);
	if (it != loadedTextures.end())
		return it->second;
	const std::string path = Bitmap::replacementFile(directory + filename, true); // a mod's .png/.dds/.ktx2 for a .tga/.pcx
	texture tex = loadTexture(path.c_str(), mipmaps ? 0 : 1); // todo
	loadedTextures[filename] = tex;
	if (tex)
		loadedFrom[filename] = { path, FileModificationTime(path.c_str()) };
	return tex;
}

int TextureCache::ReloadChangedTextures()
{
	int reloaded = 0;
	for (TextureCache* cache : allCaches())
		for (auto& [name, from] : cache->loadedFrom) {
			const uint64_t time = FileModificationTime(from.first.c_str());
			if (time == from.second || time == 0)
				continue;
			from.second = time;
			auto it = cache->loadedTextures.find(name);
			if (it == cache->loadedTextures.end() || !it->second)
				continue;
			Bitmap bm = Bitmap::loadBitmapExact(from.first.c_str());
			cache->gfx->UpdateTexture(it->second, bm);
			printf("Hot reload: texture %s\n", from.first.c_str());
			reloaded++;
		}
	return reloaded;
}

int TextureCache::dropChanged()
{
	int dropped = 0;
	for (auto* from : { &loadedFrom, &derivedFrom })
		for (auto it = from->begin(); it != from->end();) {
			if (FileModificationTime(it->second.first.c_str()) == it->second.second) {
				++it;
				continue;
			}
			if (auto t = loadedTextures.find(it->first); t != loadedTextures.end()) {
				if (t->second)
					gfx->FreeTexture(t->second);
				loadedTextures.erase(t);
			}
			it = from->erase(it);
			dropped++;
		}
	// (the files that were missing: looked for again)
	for (auto it = loadedTextures.begin(); it != loadedTextures.end();)
		it = it->second ? std::next(it) : loadedTextures.erase(it);
	return dropped;
}

void TextureCache::freeAll()
{
	for (auto& [name, t] : loadedTextures)
		if (t)
			gfx->FreeTexture(t);
	loadedTextures.clear();
	loadedFrom.clear();
	derivedFrom.clear();
}

texture TextureCache::getTextureIfCached(const char* filename) const
{
	auto it = loadedTextures.find(filename);
	if (it != loadedTextures.end())
		return it->second;
	else
		return nullptr;
}
