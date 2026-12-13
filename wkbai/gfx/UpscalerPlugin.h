// wkbai - upscalers from plugin libraries (wkbai_upscaler_plugin.h) on the Diligent renderer
// Licensed under the GNU General Public License 3

#pragma once

#include "DiligentFsr3.h"
#include <memory>
#include <string>

// A temporal upscaler from a plugin (AMD FSR 4 through AMD's own DLLs, which wkbai doesn't ship):
// the same inputs as the built-in FSR 3.1 (DiligentFsr3::Frame), its work recorded into the
// renderer's command list. Windows only (the plugins folder's plugins\<name>\wkbai_<name>.dll);
// elsewhere load finds none.
struct UpscalerPlugin {
	// The first plugin that can upscale on this device, or null (none there, or none ready: the
	// log says why). Called on the render thread once the device is made.
	static std::unique_ptr<UpscalerPlugin> load(Diligent::IRenderDevice* device);
	~UpscalerPlugin(); // makes the GPU idle first

	// what the Upscaler list calls it ("FSR 4.1.2"); whether it still works (a failed dispatch
	// turns it off for good: the built-in FSR 3.1 takes over)
	const std::string& name() const;
	bool usable() const;

	int jitterPhaseCount(uint32_t renderWidth, uint32_t outputWidth);
	void jitterOffset(int index, int phaseCount, float& x, float& y);
	// The upscaled frame (output size, RGBA16F), or null when the plugin failed (nothing drawn)
	Diligent::ITexture* dispatch(Diligent::IDeviceContext* ctx, const DiligentFsr3::Frame& frame);

	struct Impl;
private:
	std::unique_ptr<Impl> _impl;
	UpscalerPlugin() = default;
};

// The Upscaler option's plugin choice: its name while a plugin is loaded and usable, else ""
// (any thread)
std::string UpscalerPluginChoice();
