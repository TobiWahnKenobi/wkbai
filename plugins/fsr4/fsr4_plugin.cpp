// wkbai's AMD FSR 4 upscaler plugin (wkbai_fsr4.dll): AMD FSR Upscaling 4 through the AMD FSR API,
// from AMD's signed DLLs, which the player puts beside this plugin (plugins\fsr4\); wkbai ships
// none of them. The plugin implements wkbai_upscaler_plugin.h.
//
// MIT licence (this file, unlike the rest of wkbai, which is GPL-3; see LICENSE.txt):
//   Copyright (c) 2026 the wkbai contributors.
//   Permission is hereby granted, free of charge, to any person obtaining a copy of this file,
//   to deal in it without restriction, including without limitation the rights to use, copy,
//   modify, merge, publish, distribute, sublicense, and/or sell copies of it, and to permit
//   persons to whom it is furnished to do so. THE FILE IS PROVIDED "AS IS", WITHOUT WARRANTY OF
//   ANY KIND.
//
// It uses the AMD FSR API's headers (ffx/, AMD FSR SDK 2.4.0, MIT, AMD's notice in each) and,
// at run time, AMD's DLLs:
//   amd_fidelityfx_loader_dx12.dll and amd_fidelityfx_upscaler_dx12.dll (Direct3D 12), or
//   amd_fidelityfx_loader_vk.dll and amd_fidelityfx_upscaler_vk.dll (Vulkan).
// Both are checked to be validly signed by AMD before they are loaded. The loader picks the
// upscaler version: the newest of the DLL's and the AMD driver's (FSR 4.1 on Radeon RX 6000 and
// newer with a recent driver). The plugin offers itself only when that is an FSR 4; on other
// graphics cards wkbai keeps its own FSR 3.1.

#include "wkbai_upscaler_plugin.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <softpub.h>
#include <wintrust.h>
#include <wincrypt.h>

#include "api/include/ffx_api.h"
#include "api/include/ffx_api_types.h"
#include "upscalers/include/ffx_upscale.h"
#include "api/include/dx12/ffx_api_dx12.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

// fsr4_vk.cpp (the Vulkan header can't be included beside the Direct3D 12 one)
ffxApiHeader* MakeVkBackend(void* device, void* physicalDevice, void* getDeviceProcAddr, void** queryDevice);
void FreeVkBackend(ffxApiHeader* header);

namespace {

void (*g_log)(const char*) = nullptr;

void Log(const std::string& line)
{
	if (g_log)
		g_log(line.c_str());
}

std::string Narrow(const std::wstring& w)
{
	if (w.empty())
		return {};
	const int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
	std::string s(n, '\0');
	WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
	return s;
}

std::wstring Widen(const std::string& s)
{
	if (s.empty())
		return {};
	const int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
	std::wstring w(n, L'\0');
	MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), n);
	return w;
}

// The runtime's messages (errors and warnings) into wkbai's log
void FfxMessage(uint32_t type, const wchar_t* message)
{
	Log(std::string(type == FFX_API_MESSAGE_TYPE_ERROR ? "FSR error: " : "FSR warning: ") + Narrow(message ? message : L""));
}

// Whether the file has a valid Authenticode signature by Advanced Micro Devices (no network:
// revocation isn't checked). The text says why not.
bool SignedByAmd(const std::wstring& path, std::string& why)
{
	WINTRUST_FILE_INFO file = {};
	file.cbStruct = sizeof(file);
	file.pcwszFilePath = path.c_str();
	GUID action = WINTRUST_ACTION_GENERIC_VERIFY_V2;
	WINTRUST_DATA data = {};
	data.cbStruct = sizeof(data);
	data.dwUIChoice = WTD_UI_NONE;
	data.fdwRevocationChecks = WTD_REVOKE_NONE;
	data.dwUnionChoice = WTD_CHOICE_FILE;
	data.pFile = &file;
	data.dwStateAction = WTD_STATEACTION_VERIFY;
	data.dwProvFlags = WTD_CACHE_ONLY_URL_RETRIEVAL | WTD_REVOCATION_CHECK_NONE;
	const LONG status = WinVerifyTrust(static_cast<HWND>(INVALID_HANDLE_VALUE), &action, &data);
	bool amd = false;
	if (status == ERROR_SUCCESS) {
		if (CRYPT_PROVIDER_DATA* prov = WTHelperProvDataFromStateData(data.hWVTStateData)) {
			if (CRYPT_PROVIDER_SGNR* signer = WTHelperGetProvSignerFromChain(prov, 0, FALSE, 0)) {
				if (signer->csCertChain > 0 && signer->pasCertChain && signer->pasCertChain[0].pCert) {
					wchar_t name[256] = {};
					CertGetNameStringW(signer->pasCertChain[0].pCert, CERT_NAME_SIMPLE_DISPLAY_TYPE, 0, nullptr, name, 256);
					amd = wcsstr(name, L"Advanced Micro Devices") != nullptr;
					if (!amd)
						why = "signed by " + Narrow(name) + ", not by AMD";
				}
			}
		}
		if (!amd && why.empty())
			why = "its signer can't be read";
	}
	else {
		char code[32];
		snprintf(code, sizeof(code), "0x%08lx", (unsigned long)status);
		why = status == TRUST_E_NOSIGNATURE ? "not signed" : std::string("its signature isn't valid (") + code + ")";
	}
	data.dwStateAction = WTD_STATEACTION_CLOSE;
	WinVerifyTrust(static_cast<HWND>(INVALID_HANDLE_VALUE), &action, &data);
	return amd;
}

// "FSR 4.1.2 *" -> 4, 1, 2 (0s when not found)
void ParseVersion(const char* name, int v[3])
{
	v[0] = v[1] = v[2] = 0;
	if (!name)
		return;
	const char* p = name;
	while (*p && !(*p >= '0' && *p <= '9'))
		p++;
	sscanf(p, "%d.%d.%d", &v[0], &v[1], &v[2]);
}

uint32_t SurfaceFormat(uint32_t f)
{
	switch (f) {
	case WKBAI_UP_FORMAT_RGBA8_UNORM: return FFX_API_SURFACE_FORMAT_R8G8B8A8_UNORM;
	case WKBAI_UP_FORMAT_RGBA16_FLOAT: return FFX_API_SURFACE_FORMAT_R16G16B16A16_FLOAT;
	case WKBAI_UP_FORMAT_RG16_FLOAT: return FFX_API_SURFACE_FORMAT_R16G16_FLOAT;
	case WKBAI_UP_FORMAT_R8_UNORM: return FFX_API_SURFACE_FORMAT_R8_UNORM;
	case WKBAI_UP_FORMAT_R32_FLOAT:
	case WKBAI_UP_FORMAT_D32_FLOAT: return FFX_API_SURFACE_FORMAT_R32_FLOAT;
	case WKBAI_UP_FORMAT_R11G11B10_FLOAT: return FFX_API_SURFACE_FORMAT_R11G11B10_FLOAT;
	case WKBAI_UP_FORMAT_RGB10A2_UNORM: return FFX_API_SURFACE_FORMAT_R10G10B10A2_UNORM;
	case WKBAI_UP_FORMAT_RGBA32_FLOAT: return FFX_API_SURFACE_FORMAT_R32G32B32A32_FLOAT;
	case WKBAI_UP_FORMAT_R16_FLOAT: return FFX_API_SURFACE_FORMAT_R16_FLOAT;
	default: return FFX_API_SURFACE_FORMAT_UNKNOWN;
	}
}

FfxApiResource Resource(const wkbai_up_texture& t)
{
	FfxApiResource r = {};
	if (!t.resource)
		return r;
	r.resource = t.resource;
	r.description.type = FFX_API_RESOURCE_TYPE_TEXTURE2D;
	r.description.format = SurfaceFormat(t.format);
	r.description.width = t.width;
	r.description.height = t.height;
	r.description.depth = 1;
	r.description.mipCount = 1;
	r.description.flags = FFX_API_RESOURCE_FLAGS_NONE;
	r.description.usage = t.state == WKBAI_UP_STATE_UNORDERED_ACCESS ? FFX_API_RESOURCE_USAGE_UAV : FFX_API_RESOURCE_USAGE_READ_ONLY;
	if (t.format == WKBAI_UP_FORMAT_D32_FLOAT)
		r.description.usage |= FFX_API_RESOURCE_USAGE_DEPTHTARGET;
	r.state = t.state == WKBAI_UP_STATE_UNORDERED_ACCESS ? FFX_API_RESOURCE_STATE_UNORDERED_ACCESS : FFX_API_RESOURCE_STATE_PIXEL_COMPUTE_READ;
	return r;
}

float Halton(int index, int base)
{
	float f = 1.0f, r = 0.0f;
	for (; index > 0; index /= base) {
		f /= base;
		r += f * (index % base);
	}
	return r;
}

} // namespace

struct wkbai_up_service {
	wkbai_up_host host = {};
	std::wstring folder;
	HMODULE loader = nullptr, upscaler = nullptr;
	PfnFfxCreateContext createContext = nullptr;
	PfnFfxDestroyContext destroyContext = nullptr;
	PfnFfxQuery query = nullptr;
	PfnFfxDispatch dispatch = nullptr;
	bool ok = false;
	std::string text, name;
	// the backend's description for context creation and queries
	ffxCreateBackendDX12Desc dx12 = {};
	ffxApiHeader* vk = nullptr;   // (fsr4_vk.cpp's)
	void* vkQueryDevice = nullptr; // its VkDeviceContext
	ffxContext context = nullptr;
	uint32_t renderWidth = 0, renderHeight = 0, outputWidth = 0, outputHeight = 0, flags = 0;
	bool failedOnce = false;

	ffxApiHeader* backendHeader()
	{
		return host.backend == WKBAI_UP_BACKEND_D3D12 ? &dx12.header : vk;
	}

	void destroyCtx()
	{
		if (context && destroyContext)
			destroyContext(&context, nullptr);
		context = nullptr;
	}

	~wkbai_up_service()
	{
		destroyCtx();
		if (loader)
			FreeLibrary(loader);
		if (upscaler)
			FreeLibrary(upscaler);
		if (vk)
			FreeVkBackend(vk);
	}

	void start()
	{
		const bool d3d12 = host.backend == WKBAI_UP_BACKEND_D3D12;
		if (!d3d12 && host.backend != WKBAI_UP_BACKEND_VULKAN) {
			text = "FSR 4 needs Direct3D 12 or Vulkan";
			return;
		}
		const std::wstring loaderName = d3d12 ? L"amd_fidelityfx_loader_dx12.dll" : L"amd_fidelityfx_loader_vk.dll";
		const std::wstring upscalerName = d3d12 ? L"amd_fidelityfx_upscaler_dx12.dll" : L"amd_fidelityfx_upscaler_vk.dll";
		const std::wstring loaderPath = folder + L"\\" + loaderName, upscalerPath = folder + L"\\" + upscalerName;
		const bool haveLoader = GetFileAttributesW(loaderPath.c_str()) != INVALID_FILE_ATTRIBUTES;
		const bool haveUpscaler = GetFileAttributesW(upscalerPath.c_str()) != INVALID_FILE_ATTRIBUTES;
		if (!haveLoader || !haveUpscaler) {
			text = "AMD's " + Narrow(!haveLoader ? loaderName : upscalerName) + " is not in " + Narrow(folder)
				+ " (from AMD's FSR SDK 2.4 or later: Kits\\FidelityFX\\signedbin)";
			return;
		}
		for (const std::wstring& p : { loaderPath, upscalerPath }) {
			std::string why;
			if (!SignedByAmd(p, why)) {
				text = Narrow(p) + " is not used: " + why;
				return;
			}
		}
		// The upscaler DLL first: a loader finds a module of its name already loaded (older
		// loaders look only beside the exe); then the loader
		upscaler = LoadLibraryExW(upscalerPath.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
		loader = upscaler ? LoadLibraryExW(loaderPath.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS) : nullptr;
		if (!loader) {
			char code[32];
			snprintf(code, sizeof(code), "%lu", GetLastError());
			text = std::string("AMD's DLLs can't be loaded (error ") + code + ")";
			return;
		}
		createContext = (PfnFfxCreateContext)GetProcAddress(loader, "ffxCreateContext");
		destroyContext = (PfnFfxDestroyContext)GetProcAddress(loader, "ffxDestroyContext");
		query = (PfnFfxQuery)GetProcAddress(loader, "ffxQuery");
		dispatch = (PfnFfxDispatch)GetProcAddress(loader, "ffxDispatch");
		auto configure = (PfnFfxConfigure)GetProcAddress(loader, "ffxConfigure");
		if (!createContext || !destroyContext || !query || !dispatch) {
			text = Narrow(loaderName) + " is not AMD's FSR API loader";
			return;
		}
		(void)configure;

		dx12.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_BACKEND_DX12;
		dx12.device = (ID3D12Device*)host.device;
		if (!d3d12) {
			if (!host.device || !host.physical_device || !host.get_device_proc_addr) {
				text = "wkbai gave no Vulkan device";
				return;
			}
			vk = MakeVkBackend(host.device, host.physical_device, host.get_device_proc_addr, &vkQueryDevice);
		}

		// The upscaler versions for this device (the DLL's, and the driver's marked " *")
		ffxQueryDescGetVersions versions = {};
		versions.header.type = FFX_API_QUERY_DESC_TYPE_GET_VERSIONS;
		versions.createDescType = FFX_API_CREATE_CONTEXT_DESC_TYPE_UPSCALE;
		versions.device = d3d12 ? (void*)dx12.device : vkQueryDevice;
		uint64_t count = 0;
		versions.outputCount = &count;
		if (query(nullptr, &versions.header) != FFX_API_RETURN_OK || count == 0) {
			text = "AMD's DLLs offer no upscaler for this graphics card";
			return;
		}
		std::vector<uint64_t> ids(count);
		std::vector<const char*> names(count);
		versions.versionIds = ids.data();
		versions.versionNames = names.data();
		if (query(nullptr, &versions.header) != FFX_API_RETURN_OK) {
			text = "AMD's DLLs offer no upscaler for this graphics card";
			return;
		}
		// the newest is the one a context gets (no version override)
		int best[3] = { -1, 0, 0 };
		std::string all;
		for (uint64_t i = 0; i < count; i++) {
			const char* n = names[i] ? names[i] : "?";
			all += (all.empty() ? "" : ", ") + std::string(n);
			int v[3];
			ParseVersion(n, v);
			if (std::lexicographical_compare(best, best + 3, v, v + 3)) {
				std::copy(v, v + 3, best);
				name = n;
			}
		}
		Log("FSR 4 plugin: AMD's upscalers for this device: " + all);
		if (best[0] < 4) {
			text = "FSR 4 doesn't run on this graphics card or driver (AMD's DLLs offer " + name
				+ "; FSR 4.1 needs a Radeon RX 6000 or newer and AMD Software: Adrenalin 26.10.1 or later)";
			return;
		}
		// "4.1.2 *" (the driver's) -> "FSR 4.1.2", the name in the Upscaler list
		while (!name.empty() && (name.back() == '*' || name.back() == ' '))
			name.pop_back();
		if (!name.empty() && name[0] >= '0' && name[0] <= '9')
			name = "FSR " + name;
		ok = true;
		text = name + " (AMD's DLLs in " + Narrow(folder) + ")";
	}

	// The context for these sizes and flags (the GPU is idle when they change)
	bool ensureContext(const wkbai_up_frame& f, uint32_t wantFlags)
	{
		if (context && f.render_width == renderWidth && f.render_height == renderHeight && f.output_width == outputWidth
			&& f.output_height == outputHeight && wantFlags == flags)
			return true;
		destroyCtx();
		ffxCreateContextDescUpscale desc = {};
		desc.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_UPSCALE;
		desc.flags = wantFlags;
		desc.maxRenderSize = { f.render_width, f.render_height };
		desc.maxUpscaleSize = { f.output_width, f.output_height };
		desc.fpMessage = FfxMessage;
		ffxCreateContextDescUpscaleVersion version = {};
		version.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_UPSCALE_VERSION;
		version.version = FFX_UPSCALER_VERSION;
		desc.header.pNext = &version.header;
		version.header.pNext = backendHeader();
		backendHeader()->pNext = nullptr;
		const ffxReturnCode_t rc = createContext(&context, &desc.header, nullptr);
		if (rc != FFX_API_RETURN_OK) {
			context = nullptr;
			Log("FSR 4 plugin: the upscaler's context couldn't be made (" + std::to_string(rc) + ")");
			return false;
		}
		renderWidth = f.render_width;
		renderHeight = f.render_height;
		outputWidth = f.output_width;
		outputHeight = f.output_height;
		flags = wantFlags;
		ffxQueryGetProviderVersion provider = {};
		provider.header.type = FFX_API_QUERY_DESC_TYPE_GET_PROVIDER_VERSION;
		if (query(&context, &provider.header) == FFX_API_RETURN_OK && provider.versionName)
			Log("FSR 4 plugin: " + std::string(provider.versionName) + " upscales " + std::to_string(renderWidth) + " x "
				+ std::to_string(renderHeight) + " to " + std::to_string(outputWidth) + " x " + std::to_string(outputHeight));
		return true;
	}
};

namespace {

wkbai_up_service* Create(const wkbai_up_host* host)
{
	if (!host || host->api_version != WKBAI_UP_API_VERSION)
		return nullptr;
	g_log = host->log;
	auto* s = new wkbai_up_service;
	s->host = *host;
	s->folder = Widen(host->plugin_path ? host->plugin_path : ".");
	s->start();
	if (!s->ok)
		Log("FSR 4 plugin: " + s->text);
	return s;
}

void Destroy(wkbai_up_service* s)
{
	delete s;
}

int Ready(wkbai_up_service* s, const char** text, const char** name)
{
	if (text)
		*text = s->text.c_str();
	if (name)
		*name = s->name.c_str();
	return s->ok ? 1 : 0;
}

int JitterPhaseCount(wkbai_up_service* s, uint32_t renderWidth, uint32_t outputWidth)
{
	int32_t count = 0;
	if (s->ok && s->context) {
		ffxQueryDescUpscaleGetJitterPhaseCount q = {};
		q.header.type = FFX_API_QUERY_DESC_TYPE_UPSCALE_GETJITTERPHASECOUNT;
		q.renderWidth = renderWidth;
		q.displayWidth = outputWidth;
		q.pOutPhaseCount = &count;
		if (s->query(&s->context, &q.header) == FFX_API_RETURN_OK && count > 0)
			return count;
	}
	// (the SDK's formula: 8 times the scale squared)
	const float ratio = (float)outputWidth / std::max(1u, renderWidth);
	return std::max(1, (int)(8.0f * ratio * ratio));
}

void JitterOffset(wkbai_up_service* s, int index, int phaseCount, float* x, float* y)
{
	if (s->ok && s->context) {
		ffxQueryDescUpscaleGetJitterOffset q = {};
		q.header.type = FFX_API_QUERY_DESC_TYPE_UPSCALE_GETJITTEROFFSET;
		q.index = index;
		q.phaseCount = phaseCount;
		q.pOutX = x;
		q.pOutY = y;
		if (s->query(&s->context, &q.header) == FFX_API_RETURN_OK)
			return;
	}
	const int i = index % std::max(1, phaseCount) + 1;
	*x = Halton(i, 2) - 0.5f;
	*y = Halton(i, 3) - 0.5f;
}

int Dispatch(wkbai_up_service* s, const wkbai_up_frame* f)
{
	if (!s->ok || !f || !f->command_list || !f->color.resource || !f->depth.resource || !f->motion_vectors.resource || !f->output.resource)
		return 1;
	uint32_t wantFlags = FFX_UPSCALE_ENABLE_AUTO_EXPOSURE;
	if (f->flags & WKBAI_UP_COLOR_NON_LINEAR)
		wantFlags |= FFX_UPSCALE_ENABLE_NON_LINEAR_COLORSPACE;
	if (f->flags & WKBAI_UP_DEPTH_INVERTED)
		wantFlags |= FFX_UPSCALE_ENABLE_DEPTH_INVERTED;
	if (!s->ensureContext(*f, wantFlags)) {
		// no context: don't try every frame
		s->ok = false;
		s->text = "FSR 4 couldn't start on this device";
		return 1;
	}
	ffxDispatchDescUpscale d = {};
	d.header.type = FFX_API_DISPATCH_DESC_TYPE_UPSCALE;
	d.commandList = f->command_list;
	d.color = Resource(f->color);
	d.depth = Resource(f->depth);
	d.motionVectors = Resource(f->motion_vectors);
	d.reactive = Resource(f->reactive);
	d.output = Resource(f->output);
	d.jitterOffset = { f->jitter[0], f->jitter[1] };
	d.motionVectorScale = { f->motion_vector_scale[0], f->motion_vector_scale[1] };
	d.renderSize = { f->render_width, f->render_height };
	d.upscaleSize = { f->output_width, f->output_height };
	d.enableSharpening = f->sharpness > 0.0f;
	d.sharpness = std::clamp(f->sharpness, 0.0f, 1.0f);
	d.frameTimeDelta = std::clamp(f->frame_time_ms, 0.0f, 1000.0f);
	d.preExposure = 1.0f;
	d.reset = f->reset != 0;
	d.cameraNear = f->camera_near;
	d.cameraFar = f->camera_far;
	d.cameraFovAngleVertical = f->fov_y;
	d.viewSpaceToMetersFactor = 1.0f;
	d.flags = (f->flags & WKBAI_UP_COLOR_NON_LINEAR) ? FFX_UPSCALE_FLAG_NON_LINEAR_COLOR_SRGB : 0;
	const ffxReturnCode_t rc = s->dispatch(&s->context, &d.header);
	if (rc != FFX_API_RETURN_OK) {
		if (!s->failedOnce)
			Log("FSR 4 plugin: the upscale failed (" + std::to_string(rc) + ")");
		s->failedOnce = true;
		return 1;
	}
	return 0;
}

const wkbai_up_plugin g_plugin = {
	WKBAI_UP_API_VERSION,
	"fsr4",
	"FSR 4",
	Create,
	Destroy,
	Ready,
	JitterPhaseCount,
	JitterOffset,
	Dispatch,
};

} // namespace

extern "C" WKBAI_UP_EXPORT const wkbai_up_plugin* wkbai_up_plugin_entry(uint32_t hostApiVersion)
{
	return hostApiVersion == WKBAI_UP_API_VERSION ? &g_plugin : nullptr;
}
