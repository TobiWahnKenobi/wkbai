// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>
#include "../util/vecmat.h"

struct Bitmap;

// Pointer type used to identify textures
typedef void* texture;

struct batchVertex
{
	union
	{
		struct {float x, y, z;};
		float p[3];
	};
	int color;
	float u, v;
	batchVertex() {}
	batchVertex(float _x, float _y, float _z, int _color, float _u, float _v) : x(_x), y(_y), z(_z), color(_color), u(_u), v(_v) {}
};

struct RBatch
{
	uint32_t maxverts, maxindis;
	uint32_t curverts, curindis;

	virtual ~RBatch() {}
	virtual void begin() = 0;
	virtual void end() = 0;
	virtual void flush() = 0;
	virtual void next(uint32_t nverts, uint32_t nindis, batchVertex **vpnt, uint16_t **ipnt, uint32_t *fi) = 0;
};

struct RVertexBuffer
{
	int size;
	virtual ~RVertexBuffer() {}
	virtual batchVertex *lock() = 0;
	virtual void unlock() = 0;
};

struct RIndexBuffer
{
	int size;
	virtual ~RIndexBuffer() {}
	virtual uint16_t *lock() = 0;
	virtual void unlock() = 0;
};

struct IRenderer
{
	// Initialisation
	virtual void Init() = 0;
	virtual void Reset() = 0;

	// Frame begin/end
	virtual void BeginDrawing() = 0;
	virtual void EndDrawing() = 0;
	virtual void ClearFrame(bool clearColors = true, bool clearDepth = true, uint32_t color = 0) = 0;

	// Textures management
	virtual texture CreateTexture(const Bitmap& bm, int mipmaps) = 0;
	virtual void FreeTexture(texture t) = 0;
	virtual void UpdateTexture(texture t, const Bitmap& bmp) = 0;
	// Part of an uncompressed texture without mipmaps, from RGBA pixels (stride: bytes a row):
	// ImGui's font atlas, as it gets new letters
	virtual void UpdateTextureRegion(texture t, int x, int y, int w, int h, const void* rgba, int stride) = 0;
	// The GPU memory budget (renderers that have one, the Diligent one): a lazy texture keeps its
	// pixels in RAM and goes to the GPU when first drawn (or from a background queue while there
	// is room), and may leave it again near the budget (the least recently drawn first), to come
	// back when drawn. UploadTextureNow: to the GPU at once (the level's own models' textures).
	// TouchTexture: on the GPU now and marked as drawn this frame; its generation, which changes
	// whenever it is made again (bindings holding its view must then be made again too).
	virtual texture CreateTextureLazy(const Bitmap& bm, int mipmaps) { return CreateTexture(bm, mipmaps); }
	virtual void UploadTextureNow(texture t) {}
	virtual uint32_t TouchTexture(texture t) { return 0; }

	// State changes
	virtual void SetTransformMatrix(const Matrix *m) = 0;
	virtual void SetTexture(uint32_t x, texture t) = 0;
	virtual void NoTexture(uint32_t x) = 0;
	virtual void SetFog(uint32_t color = 0, float farz = 250.0f) = 0;
	virtual void DisableFog() = 0;
	virtual void EnableAlphaTest() = 0;
	virtual void DisableAlphaTest() = 0;
	virtual void EnableColorBlend() = 0;
	virtual void DisableColorBlend() = 0;
	virtual void SetBlendColor(int c) = 0;
	virtual void EnableAlphaBlend() = 0;
	virtual void DisableAlphaBlend() = 0;
	virtual void EnableScissor() = 0;
	virtual void DisableScissor() = 0;
	virtual void SetScissorRect(int x, int y, int w, int h) = 0;
	virtual void EnableDepth() = 0;
	virtual void DisableDepth() = 0;

	// 2D Rectangles drawing
	virtual void InitRectDrawing() = 0;
	virtual void DrawRect(int x, int y, int w, int h, int c = -1, float u = 0.0f, float v = 0.0f, float o = 1.0f, float p = 1.0f) = 0;
	virtual void DrawGradientRect(int x, int y, int w, int h, int c0, int c1, int c2, int c3) = 0;
	virtual void DrawFrame(int x, int y, int w, int h, int c) = 0;

	// 3D Landscape/Heightmap drawing
	virtual void BeginMapDrawing() = 0;
	virtual void BeginLakeDrawing() = 0;

	// 3D Mesh drawing
	virtual void BeginMeshDrawing() = 0;

	// Batch drawing
	virtual RBatch *CreateBatch(int mv, int mi) = 0;
	virtual void BeginBatchDrawing() = 0;
	virtual int ConvertColor(int c) = 0;

	// Buffer drawing
	virtual RVertexBuffer *CreateVertexBuffer(int nv) = 0;
	virtual RIndexBuffer *CreateIndexBuffer(int ni) = 0;
	virtual void SetVertexBuffer(RVertexBuffer *_rv) = 0;
	virtual void SetIndexBuffer(RIndexBuffer *_ri) = 0;
	virtual void DrawBuffer(int first, int count) = 0;

	// ImGui
	virtual void InitImGuiDrawing() = 0;

	// Particles
	virtual void BeginParticles() {}
	// A lightning bolt's ribbons: light added to what is behind, unfogged, its falloff worked out
	// per pixel (PS_Bolt; texture coordinates: u 0 in the middle to 1 at the edge, v 0 the core's
	// ribbon, 1 the glow's; the colour's alpha its strength), over white in the scene's float target.
	// Until the next BeginParticles
	virtual void BeginBolt() {}
	virtual void SetLineTopology() {}
	virtual void SetTriangleTopology() {}

	// Writes what has been drawn so far in this frame to a 24-bit BMP file (call before
	// EndDrawing). Returns false if the renderer can't.
	virtual bool SaveScreenshot(const char* path) { return false; }
};

IRenderer *CreateRenderer();
IRenderer *CreateNULLRenderer();
IRenderer *CreateDiligentRenderer();
