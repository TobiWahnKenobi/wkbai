// wkbai - upscalers from plugin libraries (wkbai_upscaler_plugin.h) on the Diligent renderer
// Licensed under the GNU General Public License 3
//
// A plugin records its upscale into the renderer's own command list (Direct3D 12) or command
// buffer (Vulkan), from the native objects behind Diligent's: the inputs are put in the states
// the interface names first (Diligent tracks them; the plugin leaves them so), and afterwards the
// context is flushed and its state forgotten, since the plugin set its own pipeline, root
// signature and descriptor heaps (Diligent keeps the heaps it bound per command list).

#include "UpscalerPlugin.h"
#include "wkbai_upscaler_plugin.h"
#include "../file.h"
#include "../settings.h"
#include "RefCntAutoPtr.hpp"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cstdio>
#include <mutex>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <SDL3/SDL_loadso.h>
#include <vulkan/vulkan.h>
#if D3D12_SUPPORTED
#include <d3d12.h>
#include "RenderDeviceD3D12.h"
#include "DeviceContextD3D12.h"
#include "TextureD3D12.h"
#endif
#include "RenderDeviceVk.h"
#include "DeviceContextVk.h"
#include "TextureVk.h"
#endif

using namespace Diligent;

namespace {
std::mutex g_choiceMutex;
std::string g_choice;

void SetChoice(const std::string& name)
{
	std::lock_guard<std::mutex> lock(g_choiceMutex);
	g_choice = name;
}

void PluginLog(const char* line) { printf("Upscaler plugin: %s\n", line); }

uint32_t PluginFormat(TEXTURE_FORMAT f)
{
	switch (f) {
	case TEX_FORMAT_RGBA8_UNORM: return WKBAI_UP_FORMAT_RGBA8_UNORM;
	case TEX_FORMAT_RGBA16_FLOAT: return WKBAI_UP_FORMAT_RGBA16_FLOAT;
	case TEX_FORMAT_RG16_FLOAT: return WKBAI_UP_FORMAT_RG16_FLOAT;
	case TEX_FORMAT_R8_UNORM: return WKBAI_UP_FORMAT_R8_UNORM;
	case TEX_FORMAT_R32_FLOAT: return WKBAI_UP_FORMAT_R32_FLOAT;
	case TEX_FORMAT_D32_FLOAT: return WKBAI_UP_FORMAT_D32_FLOAT;
	case TEX_FORMAT_R11G11B10_FLOAT: return WKBAI_UP_FORMAT_R11G11B10_FLOAT;
	case TEX_FORMAT_RGB10A2_UNORM: return WKBAI_UP_FORMAT_RGB10A2_UNORM;
	case TEX_FORMAT_RGBA32_FLOAT: return WKBAI_UP_FORMAT_RGBA32_FLOAT;
	case TEX_FORMAT_R16_FLOAT: return WKBAI_UP_FORMAT_R16_FLOAT;
	default: return WKBAI_UP_FORMAT_UNKNOWN;
	}
}
} // namespace

std::string UpscalerPluginChoice()
{
	std::lock_guard<std::mutex> lock(g_choiceMutex);
	return g_choice;
}

struct UpscalerPlugin::Impl {
	IRenderDevice* device = nullptr;
	bool vulkan = false;
	void* library = nullptr;
	const wkbai_up_plugin* api = nullptr;
	wkbai_up_service* service = nullptr;
	std::string settingsText, userPath, pluginPath, name;
	wkbai_up_host host = {};
	bool usable = false;
	RefCntAutoPtr<ITexture> output;
	uint32_t renderWidth = 0, renderHeight = 0, outputWidth = 0, outputHeight = 0;

	~Impl()
	{
		if (api && service) {
			device->IdleGPU();
			api->destroy(service);
		}
#ifdef _WIN32
		if (library)
			FreeLibrary((HMODULE)library);
#endif
	}

	void* nativeTexture(ITexture* t)
	{
#ifdef _WIN32
		if (!t)
			return nullptr;
		if (vulkan) {
			RefCntAutoPtr<ITextureVk> vk(t, IID_TextureVk);
			return vk ? (void*)vk->GetVkImage() : nullptr;
		}
#if D3D12_SUPPORTED
		RefCntAutoPtr<ITextureD3D12> d3d(t, IID_TextureD3D12);
		return d3d ? (void*)d3d->GetD3D12Texture() : nullptr;
#endif
#endif
		return nullptr;
	}

	wkbai_up_texture texture(ITexture* t, uint32_t state)
	{
		wkbai_up_texture r = {};
		if (!t)
			return r;
		const TextureDesc& d = t->GetDesc();
		r.resource = nativeTexture(t);
		r.format = PluginFormat(d.Format);
		r.width = d.Width;
		r.height = d.Height;
		r.state = state;
		return r;
	}
};

#ifdef _WIN32
namespace {
// A plugin's library: plugins\<name>\wkbai_<name>.dll; the first ready one is kept
std::unique_ptr<UpscalerPlugin::Impl> LoadOne(const std::filesystem::path& path, IRenderDevice* device)
{
	HMODULE lib = LoadLibraryExW(path.wstring().c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
	if (!lib) {
		printf("Upscaler plugin: %s can't be loaded (%lu)\n", PathToUtf8(path).c_str(), GetLastError());
		return nullptr;
	}
	auto entry = (wkbai_up_plugin_entry_fn)GetProcAddress(lib, WKBAI_UP_PLUGIN_ENTRY);
	const wkbai_up_plugin* api = entry ? entry(WKBAI_UP_API_VERSION) : nullptr;
	if (!api || api->api_version != WKBAI_UP_API_VERSION || !api->id || !api->create || !api->destroy || !api->ready
		|| !api->jitter_phase_count || !api->jitter_offset || !api->dispatch) {
		printf("Upscaler plugin: %s is not a wkbai upscaler plugin (of interface version %d)\n", PathToUtf8(path).c_str(), WKBAI_UP_API_VERSION);
		FreeLibrary(lib);
		return nullptr;
	}
	auto m = std::make_unique<UpscalerPlugin::Impl>();
	m->device = device;
	m->library = lib;
	m->api = api;
	const nlohmann::json all = g_settings.value("upscalerPlugins", nlohmann::json::object());
	m->settingsText = (all.is_object() ? all.value(api->id, nlohmann::json::object()) : nlohmann::json::object()).dump();
	m->userPath = PathToUtf8(g_userPath);
	m->pluginPath = PathToUtf8(path.parent_path());
	m->host.api_version = WKBAI_UP_API_VERSION;
	m->host.log = PluginLog;
	m->host.settings_json = m->settingsText.c_str();
	m->host.user_path = m->userPath.c_str();
	m->host.plugin_path = m->pluginPath.c_str();
	m->vulkan = device->GetDeviceInfo().IsVulkanDevice();
	if (m->vulkan) {
		RefCntAutoPtr<IRenderDeviceVk> vk(device, IID_RenderDeviceVk);
		// vkGetDeviceProcAddr from the Vulkan library Diligent's device uses
		SDL_SharedObject* vulkanLib = SDL_LoadObject("vulkan-1.dll");
		auto getInstanceProc = vulkanLib ? (PFN_vkGetInstanceProcAddr)SDL_LoadFunction(vulkanLib, "vkGetInstanceProcAddr") : nullptr;
		if (!vk || !getInstanceProc) {
			printf("Upscaler plugin: no Vulkan device for %s\n", api->id);
			m->api = nullptr;
			return nullptr;
		}
		m->host.backend = WKBAI_UP_BACKEND_VULKAN;
		m->host.device = vk->GetVkDevice();
		m->host.physical_device = vk->GetVkPhysicalDevice();
		m->host.instance = vk->GetVkInstance();
		m->host.get_device_proc_addr = (void*)getInstanceProc(vk->GetVkInstance(), "vkGetDeviceProcAddr");
	}
	else {
#if D3D12_SUPPORTED
		RefCntAutoPtr<IRenderDeviceD3D12> d3d(device, IID_RenderDeviceD3D12);
		if (!d3d) {
			m->api = nullptr;
			return nullptr;
		}
		m->host.backend = WKBAI_UP_BACKEND_D3D12;
		m->host.device = d3d->GetD3D12Device();
#else
		m->api = nullptr;
		return nullptr;
#endif
	}
	m->service = api->create(&m->host);
	if (!m->service) {
		printf("Upscaler plugin: %s didn't start\n", api->id);
		m->api = nullptr; // nothing to destroy
		return nullptr;
	}
	const char* text = nullptr;
	const char* name = nullptr;
	if (!api->ready(m->service, &text, &name)) {
		printf("Upscaler plugin: %s is not used: %s\n", api->id, text ? text : "");
		return nullptr;
	}
	m->name = name && *name ? name : (api->title ? api->title : api->id);
	m->usable = true;
	printf("Upscaler plugin: %s ready (%s)\n", m->name.c_str(), text ? text : PathToUtf8(path).c_str());
	return m;
}
} // namespace
#endif

std::unique_ptr<UpscalerPlugin> UpscalerPlugin::load(IRenderDevice* device)
{
	SetChoice("");
#ifdef _WIN32
	// "upscalerPlugins": { "load": false } loads none
	const nlohmann::json settings = g_settings.value("upscalerPlugins", nlohmann::json::object());
	if (!device || (settings.is_object() && !settings.value("load", true)))
		return nullptr;
	std::vector<std::filesystem::path> folders;
	wchar_t exe[MAX_PATH] = {};
	if (GetModuleFileNameW(nullptr, exe, MAX_PATH))
		folders.push_back(std::filesystem::path(exe).parent_path() / "plugins");
	folders.push_back(g_userPath / "plugins");
	for (const auto& folder : folders) {
		std::error_code ec;
		for (const auto& sub : std::filesystem::directory_iterator(folder, ec)) {
			if (!sub.is_directory(ec))
				continue;
			// plugins\<name>\wkbai_<name>.dll (AMD's own DLLs beside it are never loaded here)
			const std::filesystem::path p = sub.path() / (L"wkbai_" + sub.path().filename().wstring() + L".dll");
			if (!std::filesystem::is_regular_file(p, ec))
				continue;
			if (auto impl = LoadOne(p, device)) {
				std::unique_ptr<UpscalerPlugin> plugin(new UpscalerPlugin);
				plugin->_impl = std::move(impl);
				SetChoice(plugin->_impl->name);
				return plugin;
			}
		}
	}
#else
	(void)device;
#endif
	return nullptr;
}

UpscalerPlugin::~UpscalerPlugin()
{
	SetChoice("");
}

const std::string& UpscalerPlugin::name() const
{
	return _impl->name;
}

bool UpscalerPlugin::usable() const
{
	return _impl->usable;
}

int UpscalerPlugin::jitterPhaseCount(uint32_t renderWidth, uint32_t outputWidth)
{
	return std::max(1, _impl->api->jitter_phase_count(_impl->service, renderWidth, outputWidth));
}

void UpscalerPlugin::jitterOffset(int index, int phaseCount, float& x, float& y)
{
	x = y = 0.0f;
	_impl->api->jitter_offset(_impl->service, index, phaseCount, &x, &y);
}

ITexture* UpscalerPlugin::dispatch(IDeviceContext* ctx, const DiligentFsr3::Frame& f)
{
#ifdef _WIN32
	Impl& m = *_impl;
	if (!m.usable || !f.color || !f.depth || !f.motionVectors)
		return nullptr;
	// new sizes: the GPU idle (the plugin makes its context again), the output at the new size
	if (!m.output || f.renderWidth != m.renderWidth || f.renderHeight != m.renderHeight || f.outputWidth != m.outputWidth || f.outputHeight != m.outputHeight) {
		ctx->Flush();
		m.device->IdleGPU();
		TextureDesc desc;
		desc.Name = "Upscaler plugin output";
		desc.Type = RESOURCE_DIM_TEX_2D;
		desc.Width = f.outputWidth;
		desc.Height = f.outputHeight;
		desc.Format = TEX_FORMAT_RGBA16_FLOAT;
		desc.BindFlags = BIND_SHADER_RESOURCE | BIND_UNORDERED_ACCESS;
		m.output.Release();
		m.device->CreateTexture(desc, nullptr, &m.output);
		if (!m.output) {
			m.usable = false;
			SetChoice("");
			return nullptr;
		}
		m.renderWidth = f.renderWidth;
		m.renderHeight = f.renderHeight;
		m.outputWidth = f.outputWidth;
		m.outputHeight = f.outputHeight;
	}
	// the inputs readable by shaders, the output writable, as the interface says
	StateTransitionDesc barriers[5];
	uint32_t n = 0;
	for (ITexture* t : { f.color, f.depth, f.motionVectors, f.reactive })
		if (t)
			barriers[n++] = StateTransitionDesc(t, RESOURCE_STATE_UNKNOWN, RESOURCE_STATE_SHADER_RESOURCE, STATE_TRANSITION_FLAG_UPDATE_STATE);
	barriers[n++] = StateTransitionDesc(m.output, RESOURCE_STATE_UNKNOWN, RESOURCE_STATE_UNORDERED_ACCESS, STATE_TRANSITION_FLAG_UPDATE_STATE);
	ctx->TransitionResourceStates(n, barriers);

	wkbai_up_frame frame = {};
	if (m.vulkan) {
		RefCntAutoPtr<IDeviceContextVk> vk(ctx, IID_DeviceContextVk);
		frame.command_list = vk ? (void*)vk->GetVkCommandBuffer() : nullptr;
	}
#if D3D12_SUPPORTED
	else {
		RefCntAutoPtr<IDeviceContextD3D12> d3d(ctx, IID_DeviceContextD3D12);
		frame.command_list = d3d ? (void*)d3d->GetD3D12CommandList() : nullptr;
	}
#endif
	frame.color = m.texture(f.color, WKBAI_UP_STATE_SHADER_READ);
	frame.depth = m.texture(f.depth, WKBAI_UP_STATE_SHADER_READ);
	frame.motion_vectors = m.texture(f.motionVectors, WKBAI_UP_STATE_SHADER_READ);
	frame.reactive = m.texture(f.reactive, WKBAI_UP_STATE_SHADER_READ);
	frame.output = m.texture(m.output, WKBAI_UP_STATE_UNORDERED_ACCESS);
	frame.render_width = f.renderWidth;
	frame.render_height = f.renderHeight;
	frame.output_width = f.outputWidth;
	frame.output_height = f.outputHeight;
	// the motion vectors are in UV: times the render size, pixels
	frame.motion_vector_scale[0] = (float)f.renderWidth;
	frame.motion_vector_scale[1] = (float)f.renderHeight;
	frame.jitter[0] = f.jitterX;
	frame.jitter[1] = f.jitterY;
	frame.camera_near = f.cameraNear;
	frame.camera_far = f.cameraFar;
	frame.fov_y = f.fovY;
	frame.frame_time_ms = f.frameTimeMs;
	frame.sharpness = f.sharpness;
	// the scene's colour is display-referred (an RGBA8 back buffer, not sRGB); depth 0 near
	frame.flags = WKBAI_UP_COLOR_NON_LINEAR;
	frame.reset = f.reset ? 1 : 0;
	const bool missing = !frame.command_list || !frame.color.resource || !frame.depth.resource || !frame.motion_vectors.resource
		|| !frame.output.resource || !frame.color.format || !frame.depth.format || !frame.motion_vectors.format;
	const int rc = missing ? -1 : m.api->dispatch(m.service, &frame);
	// the plugin's bindings and descriptor heaps on the command list: Diligent's own again
	ctx->Flush();
	ctx->InvalidateState();
	if (rc != 0) {
		const char* text = nullptr;
		m.api->ready(m.service, &text, nullptr);
		printf("Upscaler plugin: %s failed (%s); FSR 3.1 takes over\n", m.name.c_str(), missing ? "an input it can't take" : (text ? text : ""));
		m.usable = false;
		SetChoice("");
		return nullptr;
	}
	return m.output;
#else
	(void)ctx;
	(void)f;
	return nullptr;
#endif
}
