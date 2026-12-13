// wkbai's AMD FSR 4 upscaler plugin: the Vulkan backend's description, in a file of its own
// (AMD's ffx_api_vk.h and ffx_api_dx12.h declare the same allocator types differently, so no file
// can include both). MIT, as fsr4_plugin.cpp (see LICENSE.txt):
//   Copyright (c) 2026 the wkbai contributors.
//   Permission is hereby granted, free of charge, to any person obtaining a copy of this file,
//   to deal in it without restriction, including without limitation the rights to use, copy,
//   modify, merge, publish, distribute, sublicense, and/or sell copies of it, and to permit
//   persons to whom it is furnished to do so. THE FILE IS PROVIDED "AS IS", WITHOUT WARRANTY OF
//   ANY KIND.

#include "api/include/vk/ffx_api_vk.h"

// A Vulkan backend description for context creation (freed with FreeVkBackend); *device: what
// device-taking queries want (its VkDeviceContext)
ffxApiHeader* MakeVkBackend(void* device, void* physicalDevice, void* getDeviceProcAddr, void** queryDevice)
{
	auto* d = new ffxCreateBackendVKDesc();
	d->header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_BACKEND_VK;
	d->deviceContext.vkDevice = (VkDevice)device;
	d->deviceContext.vkPhysicalDevice = (VkPhysicalDevice)physicalDevice;
	d->deviceContext.vkDeviceProcAddr = (PFN_vkGetDeviceProcAddr)getDeviceProcAddr;
	*queryDevice = &d->deviceContext;
	return &d->header;
}

void FreeVkBackend(ffxApiHeader* header)
{
	delete reinterpret_cast<ffxCreateBackendVKDesc*>(header);
}
