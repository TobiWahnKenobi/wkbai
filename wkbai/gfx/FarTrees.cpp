// wkbai - the far land's trees (RenderSettings::farLandTrees)
// Licensed under the GNU General Public License 3

#include "FarTrees.h"
#include "../ExtendMap.h"
#include "../Model.h"
#include "../file.h"
#include "bitmap.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>

namespace {
	struct V3 { float x, y, z; };
	V3 sub(V3 a, V3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
	V3 cross(V3 a, V3 b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
	float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
	V3 norm(V3 a) { const float l = std::sqrt(std::max(dot(a, a), 1e-12f)); return { a.x / l, a.y / l, a.z / l }; }

	uint64_t Mix64(uint64_t x)
	{
		x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
		x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
		return x ^ (x >> 31);
	}
	float Unit(uint64_t r) { return (float)(r >> 40) / (float)(1ull << 24); }
	uint32_t Bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

	// a texture of the models', as RGBA8 (Warrior Kings Game Set\Textures, as the scene renderer's
	// texture cache finds them); empty: missing
	const Bitmap& Texture(std::map<std::string, Bitmap>& cache, const std::string& name)
	{
		auto it = cache.find(name);
		if (it == cache.end()) {
			const std::string path = "Warrior Kings Game Set\\Textures\\" + name;
			Bitmap b;
			if (!name.empty() && FileExists(path.c_str()))
				b = Bitmap::loadBitmap(path.c_str()).convertToR8G8B8A8();
			it = cache.emplace(name, std::move(b)).first;
		}
		return it->second;
	}
}

FarTreePictures BakeFarTreePictures(const std::vector<Model*>& models)
{
	constexpr int SS = 3; // samples per pixel across
	constexpr int CW = FarTreePictures::CELL_W, CH = FarTreePictures::CELL_H, NV = FarTreePictures::VIEWS;
	constexpr int W = CW * SS, H = CH * SS;
	FarTreePictures out;
	std::map<std::string, Bitmap> textures;
	const int rowW = CW * NV;
	for (Model* model : models) {
		StaticModel* sm = model ? model->getStaticModel() : nullptr;
		if (!sm)
			continue;
		sm->prepare();
		const Mesh& mesh = sm->mesh;
		if (mesh.polyLists.size() == 0 || mesh.uvLists.size() == 0)
			continue;
		// the triangles: positions, UVs, material
		struct Tri { V3 p[3]; float uv[3][2]; int mat; };
		std::vector<Tri> tris;
		const PolygonList& pl = mesh.polyLists[0];
		for (size_t g = 0; g < pl.groups.size() && g < mesh.groupIndices.size(); g++)
			for (const auto& t : pl.groups[g].tupleIndex) {
				Tri tr;
				tr.mat = (int)g;
				bool ok = true;
				for (int k = 0; k < 3; k++) {
					if (t[k] >= mesh.groupIndices[g].size()) {
						ok = false;
						break;
					}
					const IndexTuple& it = mesh.groupIndices[g][t[k]];
					if ((size_t)it.vertex * 3 + 2 >= mesh.vertices.size() || (size_t)it.uv * 2 + 1 >= mesh.uvLists[0].size()) {
						ok = false;
						break;
					}
					tr.p[k] = { mesh.vertices[3 * it.vertex], mesh.vertices[3 * it.vertex + 1], mesh.vertices[3 * it.vertex + 2] };
					tr.uv[k][0] = mesh.uvLists[0][2 * it.uv];
					tr.uv[k][1] = mesh.uvLists[0][2 * it.uv + 1];
				}
				if (ok)
					tris.push_back(tr);
			}
		if (tris.empty())
			continue;
		// the frame: round the model's upright axis (its root), its whole height
		float r = 0.01f, ylo = 1e30f, yhi = -1e30f;
		for (const Tri& t : tris)
			for (const V3& p : t.p) {
				r = std::max(r, std::sqrt(p.x * p.x + p.z * p.z));
				ylo = std::min(ylo, p.y);
				yhi = std::max(yhi, p.y);
			}
		ylo = std::min(ylo, 0.0f);
		const float hgt = std::max(yhi - ylo, 0.01f);
		// (pixels per unit: a little room round it, so the filtered picture doesn't bleed into the next side's)
		const float scale = std::min(W / (2.1f * r), H / (hgt * 1.03f));
		const float fw = W / scale, fh = H / scale;
		// (the crown's centre, for its rounded normals)
		const V3 crown = { 0.0f, ylo + hgt * 0.62f, 0.0f };
		const size_t layer = (size_t)out.layers;
		out.layers++;
		out.sizes.push_back({ fw, fh, ylo });
		out.colour.resize((size_t)out.layers * CH * rowW, 0);
		out.normal.resize((size_t)out.layers * CH * rowW, 0x80FF8080u);
		std::vector<float> depth((size_t)W * H), col((size_t)W * H * 3), nrm((size_t)W * H * 3);
		std::vector<uint8_t> cover((size_t)W * H);
		for (int v = 0; v < NV; v++) {
			const float th = v * 6.2831853f / NV;
			// the viewer's side (in the model's space, as Matrix::getRotationYMatrix turns it: the
			// world's angle of a direction is the model's less its turn) and its right
			const V3 d = { std::cos(th), 0.0f, std::sin(th) };
			const V3 right = { -d.z, 0.0f, d.x };
			std::fill(depth.begin(), depth.end(), -1e30f);
			std::fill(cover.begin(), cover.end(), (uint8_t)0);
			for (const Tri& t : tris) {
				float sx[3], sy[3], sz[3];
				for (int k = 0; k < 3; k++) {
					sx[k] = (dot(t.p[k], right) / fw + 0.5f) * W;
					sy[k] = (1.0f - (t.p[k].y - ylo) / fh) * H;
					sz[k] = dot(t.p[k], d);
				}
				const float area = (sx[1] - sx[0]) * (sy[2] - sy[0]) - (sx[2] - sx[0]) * (sy[1] - sy[0]);
				if (std::abs(area) < 1e-6f)
					continue;
				const Material& mat = mesh.materials[std::min((size_t)t.mat, mesh.materials.size() - 1)];
				const Bitmap& tex = Texture(textures, mat.textureFilename);
				V3 fn = norm(cross(sub(t.p[1], t.p[0]), sub(t.p[2], t.p[0])));
				if (dot(fn, d) < 0)
					fn = { -fn.x, -fn.y, -fn.z };
				const int x0 = std::max((int)std::floor(std::min({ sx[0], sx[1], sx[2] })), 0), x1 = std::min((int)std::ceil(std::max({ sx[0], sx[1], sx[2] })), W - 1);
				const int y0 = std::max((int)std::floor(std::min({ sy[0], sy[1], sy[2] })), 0), y1 = std::min((int)std::ceil(std::max({ sy[0], sy[1], sy[2] })), H - 1);
				for (int y = y0; y <= y1; y++)
					for (int x = x0; x <= x1; x++) {
						const float px = x + 0.5f, py = y + 0.5f;
						const float w0 = ((sx[1] - px) * (sy[2] - py) - (sx[2] - px) * (sy[1] - py)) / area;
						const float w1 = ((sx[2] - px) * (sy[0] - py) - (sx[0] - px) * (sy[2] - py)) / area;
						const float w2 = 1.0f - w0 - w1;
						if (w0 < 0 || w1 < 0 || w2 < 0)
							continue;
						const float z = w0 * sz[0] + w1 * sz[1] + w2 * sz[2];
						const size_t i = (size_t)y * W + x;
						if (z <= depth[i])
							continue;
						float rgb[3] = { 0.35f, 0.4f, 0.25f };
						if (tex.width > 0 && tex.height > 0) {
							float u = w0 * t.uv[0][0] + w1 * t.uv[1][0] + w2 * t.uv[2][0];
							float vv = w0 * t.uv[0][1] + w1 * t.uv[1][1] + w2 * t.uv[2][1];
							u -= std::floor(u);
							vv -= std::floor(vv);
							const int tx = std::min((int)(u * tex.width), tex.width - 1), ty = std::min((int)(vv * tex.height), tex.height - 1);
							const uint8_t* px4 = &tex.pixels[((size_t)ty * tex.width + tx) * 4];
							if (mat.alphaTest && px4[3] < 128)
								continue;
							for (int q = 0; q < 3; q++)
								rgb[q] = px4[q] / 255.0f;
						}
						depth[i] = z;
						cover[i] = 1;
						const V3 p = { w0 * t.p[0].x + w1 * t.p[1].x + w2 * t.p[2].x, w0 * t.p[0].y + w1 * t.p[1].y + w2 * t.p[2].y, w0 * t.p[0].z + w1 * t.p[1].z + w2 * t.p[2].z };
						// a rounded crown's normal, a little of the face's
						const V3 c = norm(sub(p, crown));
						const V3 n = norm({ 0.75f * c.x + 0.25f * fn.x, 0.75f * c.y * 0.8f + 0.25f * fn.y + 0.1f, 0.75f * c.z + 0.25f * fn.z });
						for (int q = 0; q < 3; q++)
							col[i * 3 + q] = std::clamp(rgb[q] * mat.colour[q], 0.0f, 1.0f);
						nrm[i * 3] = dot(n, right);
						nrm[i * 3 + 1] = n.y;
						nrm[i * 3 + 2] = dot(n, d);
					}
			}
			// down to the cell: the coverage as alpha, the colours of the covered samples
			std::vector<float> cc((size_t)CW * CH * 4, 0.0f);
			for (int y = 0; y < CH; y++)
				for (int x = 0; x < CW; x++) {
					float s[7] = { 0, 0, 0, 0, 0, 0, 0 };
					for (int sy = 0; sy < SS; sy++)
						for (int sx = 0; sx < SS; sx++) {
							const size_t i = (size_t)(y * SS + sy) * W + x * SS + sx;
							if (!cover[i])
								continue;
							s[0] += col[i * 3]; s[1] += col[i * 3 + 1]; s[2] += col[i * 3 + 2];
							s[3] += nrm[i * 3]; s[4] += nrm[i * 3 + 1]; s[5] += nrm[i * 3 + 2];
							s[6] += 1;
						}
					float* o = &cc[((size_t)y * CW + x) * 4];
					if (s[6] > 0) {
						o[0] = s[0] / s[6]; o[1] = s[1] / s[6]; o[2] = s[2] / s[6];
						o[3] = s[6] / (SS * SS);
					}
					const V3 n = s[6] > 0 ? norm({ s[3], s[4], s[5] }) : V3{ 0, 1, 0 };
					const size_t oi = (layer * CH + y) * rowW + (size_t)v * CW + x;
					auto b = [](float f) { return (uint32_t)std::clamp((int)std::lround(f * 255.0f), 0, 255); };
					out.normal[oi] = b(n.x * 0.5f + 0.5f) | (b(n.y * 0.5f + 0.5f) << 8) | (b(n.z * 0.5f + 0.5f) << 16) | (255u << 24);
				}
			// the empty pixels take their covered neighbours' colours (no dark fringes as the
			// picture is filtered and made smaller)
			for (int pass = 0; pass < 8; pass++) {
				std::vector<float> next = cc;
				bool any = false;
				for (int y = 0; y < CH; y++)
					for (int x = 0; x < CW; x++) {
						float* o = &next[((size_t)y * CW + x) * 4];
						if (cc[((size_t)y * CW + x) * 4 + 3] > 0 || (o[0] + o[1] + o[2]) > 0)
							continue;
						float s[4] = { 0, 0, 0, 0 };
						for (int dy = -1; dy <= 1; dy++)
							for (int dx = -1; dx <= 1; dx++) {
								const int X = x + dx, Y = y + dy;
								if (X < 0 || Y < 0 || X >= CW || Y >= CH)
									continue;
								const float* q = &cc[((size_t)Y * CW + X) * 4];
								if (q[0] + q[1] + q[2] > 0) {
									s[0] += q[0]; s[1] += q[1]; s[2] += q[2]; s[3] += 1;
								}
							}
						if (s[3] > 0) {
							o[0] = s[0] / s[3]; o[1] = s[1] / s[3]; o[2] = s[2] / s[3];
							any = true;
						}
					}
				cc.swap(next);
				if (!any)
					break;
			}
			for (int y = 0; y < CH; y++)
				for (int x = 0; x < CW; x++) {
					const float* o = &cc[((size_t)y * CW + x) * 4];
					auto b = [](float f) { return (uint32_t)std::clamp((int)std::lround(f * 255.0f), 0, 255); };
					out.colour[(layer * CH + y) * rowW + (size_t)v * CW + x] = b(o[0]) | (b(o[1]) << 8) | (b(o[2]) << 16) | (b(o[3]) << 24);
				}
		}
	}
	return out;
}

void PlaceFarTrees(const FarTerrain& far, float mapW, float mapH, float reach,
	std::vector<FarTreeInstance>& trees, std::vector<FarTreeRange>& ranges)
{
	// a full wood's trees per square unit (one per 9 x 9 units: a far wood's pictures close
	// enough to read as a canopy)
	constexpr float DENSITY = 1.0f / 81.0f;
	constexpr size_t LIMIT = 3000000;
	trees.clear();
	ranges.assign(far.blocks.size(), FarTreeRange{ 0, 0 });
	auto alphaOf = [&](uint32_t vi) { return far.vertices[vi].colour >> 24; };
	size_t landTris = 0, woodTris = 0, nearTris = 0;
	double woodSum = 0;
	for (size_t b = 0; b < far.blocks.size(); b++) {
		const FarBlock& blk = far.blocks[b];
		ranges[b].first = (uint32_t)trees.size();
		for (uint32_t i = blk.first; i + 2 < blk.first + blk.count && i + 2 < far.indices.size(); i += 3) {
			const uint32_t ia = far.indices[i], ib = far.indices[i + 1], ic = far.indices[i + 2];
			if (ia >= far.vertices.size() || ib >= far.vertices.size() || ic >= far.vertices.size())
				continue;
			const uint32_t aa = alphaOf(ia), ab = alphaOf(ib), ac = alphaOf(ic);
			// (water at any corner: none)
			if (aa < 128 || ab < 128 || ac < 128)
				continue;
			const float wood = ((aa - 128) + (ab - 128) + (ac - 128)) / (3.0f * 127.0f);
			landTris++;
			woodSum += wood;
			if (wood < 0.005f)
				continue;
			woodTris++;
			const FarVertex& A = far.vertices[ia];
			const FarVertex& B = far.vertices[ib];
			const FarVertex& C = far.vertices[ic];
			const float cx = (A.x + B.x + C.x) / 3.0f, cz = (A.z + B.z + C.z) / 3.0f;
			const float ox = std::max({ -cx, cx - mapW, 0.0f }), oz = std::max({ -cz, cz - mapH, 0.0f });
			const float out = std::sqrt(ox * ox + oz * oz);
			if (out > reach)
				continue;
			nearTris++;
			// (thinning out over the last 30% of the reach: no line where the trees end)
			const float keepOut = std::clamp((reach - out) / (0.3f * reach), 0.0f, 1.0f);
			const float area = 0.5f * std::abs((B.x - A.x) * (C.z - A.z) - (C.x - A.x) * (B.z - A.z));
			const float expected = area * DENSITY * wood;
			uint64_t h = Mix64(((uint64_t)Bits(A.x) << 32 | Bits(A.z)) ^ Mix64((uint64_t)Bits(C.x) << 32 | Bits(C.z)));
			int count = (int)expected;
			if (Unit(h) < expected - count)
				count++;
			count = std::min(count, 4096);
			// the ground's slope here (the triangle's plane), 4 bits a way for -0.6 to 0.6: the
			// trees' ground shadows lie on it
			uint32_t slope = 0;
			{
				const float ux = B.x - A.x, uy = B.y - A.y, uz = B.z - A.z, vx = C.x - A.x, vy = C.y - A.y, vz = C.z - A.z;
				const float nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
				const float gx = std::abs(ny) > 1e-6f ? -nx / ny : 0.0f, gz = std::abs(ny) > 1e-6f ? -nz / ny : 0.0f;
				auto q = [](float g) { return (uint32_t)std::clamp((int)std::lround(g / 0.6f * 7.0f) + 8, 0, 15); };
				slope = q(gx) | q(gz) << 4;
			}
			for (int k = 0; k < count && trees.size() < LIMIT; k++) {
				h = Mix64(h + 0x9E3779B97F4A7C15ull);
				float u = Unit(h), v = Unit(Mix64(h ^ 0x51));
				if (u + v > 1.0f) {
					u = 1.0f - u;
					v = 1.0f - v;
				}
				// (each corner's own wood share: the trees thin out towards the wood's edge)
				const float wa = (aa - 128) / 127.0f, wb = (ab - 128) / 127.0f, wc = (ac - 128) / 127.0f;
				const float here = wa * (1 - u - v) + wb * u + wc * v;
				if (Unit(Mix64(h ^ 0x77)) * wood > here || Unit(Mix64(h ^ 0x99)) > keepOut)
					continue;
				FarTreeInstance t;
				t.x = A.x + (B.x - A.x) * u + (C.x - A.x) * v;
				t.y = A.y + (B.y - A.y) * u + (C.y - A.y) * v;
				t.z = A.z + (B.z - A.z) * u + (C.z - A.z) * v;
				const FarVertex& nearest = (1 - u - v) >= u && (1 - u - v) >= v ? A : u >= v ? B : C;
				t.horizon[0] = nearest.horizon[0];
				t.horizon[1] = nearest.horizon[1];
				const uint64_t r = Mix64(h ^ 0xABCD);
				t.packed = (uint32_t)(r & 0xFFFFFF) | slope << 24;
				trees.push_back(t);
			}
		}
		ranges[b].count = (uint32_t)trees.size() - ranges[b].first;
	}
	printf("Far trees: %zu land triangles (mean wood %.3f), %zu with wood, %zu of them within reach\n", landTris, landTris ? woodSum / landTris : 0.0, woodTris, nearTris);
}
