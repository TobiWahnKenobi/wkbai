/* wkbai upscaler plugin interface, version 1
 *
 * This header alone is under the MIT licence (the rest of wkbai is GPL-3), so that a plugin
 * may drive a closed upscaler (AMD's signed FSR DLLs, ...) that wkbai itself can't ship:
 *
 *   Copyright (c) 2026 the wkbai contributors.
 *   Permission is hereby granted, free of charge, to any person obtaining a copy of this file,
 *   to deal in it without restriction, including without limitation the rights to use, copy,
 *   modify, merge, publish, distribute, sublicense, and/or sell copies of it, and to permit
 *   persons to whom it is furnished to do so. THE FILE IS PROVIDED "AS IS", WITHOUT WARRANTY OF
 *   ANY KIND.
 *
 * A plugin is a library named wkbai_<name>.dll in its own folder under "plugins" beside wkbai's
 * exe or in the user folder (plugins\<name>\wkbai_<name>.dll), with whatever else it needs
 * beside it. It exports wkbai_up_plugin_entry, which returns its table of functions. wkbai
 * calls them on its render thread only.
 *
 * A temporal upscaler: it anti-aliases and upscales the scene in one, from the jittered colour,
 * its depth and motion vectors, into an output texture of the window's size. wkbai renders the
 * scene for it with the jitter it gives (jitter), and calls dispatch once a frame, which
 * records the upscaler's work into wkbai's own command list. Resources come as the native
 * graphics API's objects:
 *   Direct3D 12  device: ID3D12Device*, command_list: ID3D12GraphicsCommandList*,
 *                texture: ID3D12Resource*
 *   Vulkan       device: VkDevice (with physical_device, instance, get_device_proc_addr),
 *                command_list: VkCommandBuffer, texture: VkImage
 * Each texture is in its state (WKBAI_UP_STATE_*) when dispatch is called and must be in it
 * again when it returns. The plugin may set its own pipeline, root signature and descriptor
 * heaps on the command list: wkbai restores its own afterwards.
 */

#ifndef WKBAI_UPSCALER_PLUGIN_H
#define WKBAI_UPSCALER_PLUGIN_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
#define WKBAI_UP_EXPORT __declspec(dllexport)
#else
#define WKBAI_UP_EXPORT __attribute__((visibility("default")))
#endif

#define WKBAI_UP_API_VERSION 1

enum {
	WKBAI_UP_BACKEND_D3D12 = 1,
	WKBAI_UP_BACKEND_VULKAN = 2,
};

/* A texture's format (its resource may be typeless: this is how it is read) */
enum {
	WKBAI_UP_FORMAT_UNKNOWN = 0,
	WKBAI_UP_FORMAT_RGBA8_UNORM = 1,
	WKBAI_UP_FORMAT_RGBA16_FLOAT = 2,
	WKBAI_UP_FORMAT_RG16_FLOAT = 3,
	WKBAI_UP_FORMAT_R8_UNORM = 4,
	WKBAI_UP_FORMAT_R32_FLOAT = 5,
	WKBAI_UP_FORMAT_D32_FLOAT = 6,    /* a depth buffer */
	WKBAI_UP_FORMAT_R11G11B10_FLOAT = 7,
	WKBAI_UP_FORMAT_RGB10A2_UNORM = 8,
	WKBAI_UP_FORMAT_RGBA32_FLOAT = 9,
	WKBAI_UP_FORMAT_R16_FLOAT = 10,
};

enum {
	WKBAI_UP_STATE_SHADER_READ = 1,   /* D3D12: (NON_)PIXEL_SHADER_RESOURCE; Vulkan: SHADER_READ_ONLY_OPTIMAL */
	WKBAI_UP_STATE_UNORDERED_ACCESS = 2, /* D3D12: UNORDERED_ACCESS; Vulkan: GENERAL */
};

/* What wkbai gives a plugin */
typedef struct wkbai_up_host {
	uint32_t api_version;
	void (*log)(const char* line);
	const char* settings_json;   /* wkconfig.json "upscalerPlugins": { "<plugin id>": {...} } */
	const char* user_path;       /* the player's wkbai folder */
	const char* plugin_path;     /* the folder the library is in */
	uint32_t backend;            /* WKBAI_UP_BACKEND_* */
	void* device;
	void* physical_device;       /* Vulkan only */
	void* instance;              /* Vulkan only */
	void* get_device_proc_addr;  /* Vulkan only: PFN_vkGetDeviceProcAddr */
} wkbai_up_host;

typedef struct wkbai_up_service wkbai_up_service; /* the plugin's own */

typedef struct wkbai_up_texture {
	void* resource;              /* null: none (for the optional ones) */
	uint32_t format;             /* WKBAI_UP_FORMAT_* */
	uint32_t width, height;
	uint32_t state;              /* WKBAI_UP_STATE_* */
} wkbai_up_texture;

/* The colour wkbai gives: display-referred (sRGB-like, 0-1), not linear */
#define WKBAI_UP_COLOR_NON_LINEAR 1u
/* Depth: 1 near, 0 far (else 0 near, 1 far) */
#define WKBAI_UP_DEPTH_INVERTED 2u

typedef struct wkbai_up_frame {
	void* command_list;
	wkbai_up_texture color;          /* the scene, jittered (render size) */
	wkbai_up_texture depth;          /* its depth (render size) */
	wkbai_up_texture motion_vectors; /* RG: where each pixel was in the last frame minus where it is, unjittered */
	wkbai_up_texture reactive;       /* optional, R 0-1: how much to trust this frame over the history */
	wkbai_up_texture output;         /* the upscaled frame (output size), written */
	uint32_t render_width, render_height, output_width, output_height;
	float motion_vector_scale[2];    /* multiplies the motion vectors into render pixels */
	float jitter[2];                 /* the projection's jitter in render pixels (+y down) */
	float camera_near, camera_far, fov_y; /* fov_y in radians */
	float frame_time_ms;
	float sharpness;                 /* 0 none to 1 sharpest */
	uint32_t flags;                  /* WKBAI_UP_COLOR_NON_LINEAR, WKBAI_UP_DEPTH_INVERTED */
	int reset;                       /* a new view: no history */
} wkbai_up_frame;

typedef struct wkbai_up_plugin {
	uint32_t api_version;      /* WKBAI_UP_API_VERSION */
	const char* id;            /* short, unique: "fsr4" */
	const char* title;         /* in the Upscaler list when it has no version name: "FSR 4" */

	/* Null when it can't run at all; when it can't run on this device, ready says why */
	wkbai_up_service* (*create)(const wkbai_up_host* host);
	/* The GPU is idle when wkbai calls it */
	void (*destroy)(wkbai_up_service* s);
	/* 1 if it can upscale on this device; else 0 and a text for the player. name: what to
	 * call it in the Upscaler list ("FSR 4.1.2"). Both valid until the next call. */
	int (*ready)(wkbai_up_service* s, const char** text, const char** name);
	/* The jitter sequence's length for this upscale, and its offset at index (render pixels,
	 * -0.5 to 0.5) */
	int (*jitter_phase_count)(wkbai_up_service* s, uint32_t render_width, uint32_t output_width);
	void (*jitter_offset)(wkbai_up_service* s, int index, int phase_count, float* x, float* y);
	/* Records the upscale into frame->command_list; 0 when done, else nothing was recorded
	 * (wkbai uses its own upscaler for the frame). When the sizes change wkbai has made the GPU
	 * idle before the call. */
	int (*dispatch)(wkbai_up_service* s, const wkbai_up_frame* frame);
} wkbai_up_plugin;

/* The one export: the plugin's table for this interface version, or null if it can't serve it */
typedef const wkbai_up_plugin* (*wkbai_up_plugin_entry_fn)(uint32_t host_api_version);
#define WKBAI_UP_PLUGIN_ENTRY "wkbai_up_plugin_entry"

#ifdef __cplusplus
}
#endif

#endif
