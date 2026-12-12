// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <string>

struct SDL_Window;
struct IRenderer;

extern SDL_Window *g_sdlWindow;
extern bool g_windowQuit;
extern int g_windowWidth, g_windowHeight;
extern bool g_keyDown[512], g_keyPressed[512];
extern bool g_modCtrl, g_modShift, g_modAlt;
// The interface's scale (menus, HUD, ImGui windows): they lay out in points, the window is in
// pixels, points = pixels / g_uiScale. "uiScale" in wkconfig.json, else the display's scale when
// "dpiAware" is on (the window then has the display's real pixels), else 1.
extern float g_uiScale;
extern IRenderer *g_gfxRenderer;
extern bool g_mouseDown[16], g_mousePressed[16], g_mouseReleased[16];
extern int g_mouseX, g_mouseY, g_mouseWheel;
extern int g_mouseDoubleClicked;
// the mouse in points (window.h, g_uiScale)
inline int UiMouseX() { return (int)(g_mouseX / g_uiScale); }
inline int UiMouseY() { return (int)(g_mouseY / g_uiScale); }
// The text typed since the last frame (UTF-8)
extern std::string g_textTyped;

void InitWindow();
void HandleWindow();
// Ctrl, Shift and Alt as an SDL_Keymod: the agent's while it has the input (AgentInput), else
// the keyboard's
int InputModState();
void SetRenderer(IRenderer *gfx);
// Native handle of the game window (HWND on Windows, nullptr elsewhere)
void *WndGetNativeWindowHandle();
// The game window's native handles for a Vulkan or Direct3D surface: Windows its HWND; X11 the
// Display* and the window's number; Wayland the wl_display* and wl_surface*; macOS an NSView with
// a Metal layer (SDL's Metal view). Those of other systems stay null.
struct WndNativeHandles {
	void* hwnd = nullptr;
	void* display = nullptr; // X11 Display* or Wayland wl_display*
	unsigned long x11Window = 0;
	void* waylandSurface = nullptr;
	void* nsView = nullptr;
};
WndNativeHandles WndGetNativeHandles();

struct WndCursor;

WndCursor *WndCreateCursor(const char *path);
WndCursor *WndCreateSystemCursor(int id);
void WndSetCursor(WndCursor *cursor);
// The file a cursor was made from ("" for a system cursor)
const char *WndCursorPath(const WndCursor *cursor);
// Its picture's size in pixels (its hot spot is the top left corner)
void WndCursorSize(const WndCursor *cursor, int &width, int &height);
