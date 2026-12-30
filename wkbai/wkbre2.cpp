// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

// wkbre2.cpp : définit le point d'entrée de l'application.
//

#include "AgentServer.h"
#include "wkbre2.h"
#include <cstdlib>
#include <string>
#include <typeinfo>
#if !defined(_WIN32) && __has_include(<execinfo.h>)
#include <execinfo.h>
#endif
#include <atomic>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <thread>
#include "settings.h"
#include "interface/KeyBindings.h"
#include "interface/MenuOptions.h"
#include "file.h"
#include "util/util.h"
#include <exception>
#include <fstream>
#include <vector>
#include <nlohmann/json.hpp>

#include "interface/QuickStartMenu.h"
#include "interface/FrontEnd.h"
#include "interface/IntroVideo.h"
#include "gfx/renderer.h"
#include "window.h"
#include <SDL3/SDL_mouse.h>
#include "imguiimpl.h"
#include "Localization.h"
#include "gfx/bitmap.h"
#include "gfx/RenderSettings.h"
#include "gfx/GraphicsPresets.h"
#include "mesh.h"
#include "util/StriCompare.h"
#include "MapFolder.h"
#include "Campaign.h"
#include "Mission.h"
#include "Version.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <DbgHelp.h>
#include <csignal>
#include <typeinfo>
#include <cstdlib>
#undef LoadBitmap
#pragma comment(lib, "dbghelp.lib")

// What PrintCrash's box says, translated at the start: a crash is no time for look-ups
static std::string g_crashText[2] = { "wkbai has crashed. A crash report was saved to",
	"Please attach it (and wkbai's log) when you report the problem." };

// Prints the exception and a symbolized stack to stdout (the log of scripted runs), then lets
// Windows handle the crash as usual.
static LONG WINAPI PrintCrash(EXCEPTION_POINTERS* info)
{
	const EXCEPTION_RECORD* rec = info->ExceptionRecord;
	printf("\nCRASH: exception 0x%08lX at %p", rec->ExceptionCode, rec->ExceptionAddress);
	if (rec->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && rec->NumberParameters >= 2)
		printf(" (%s address %p)", rec->ExceptionInformation[0] ? "writing" : "reading", (void*)rec->ExceptionInformation[1]);
	printf("\n");
	HANDLE process = GetCurrentProcess();
	SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
	SymInitialize(process, nullptr, TRUE);
	CONTEXT ctx = *info->ContextRecord;
	STACKFRAME64 frame{};
	frame.AddrPC.Offset = ctx.Rip; frame.AddrPC.Mode = AddrModeFlat;
	frame.AddrFrame.Offset = ctx.Rbp; frame.AddrFrame.Mode = AddrModeFlat;
	frame.AddrStack.Offset = ctx.Rsp; frame.AddrStack.Mode = AddrModeFlat;
	for (int i = 0; i < 32 && StackWalk64(IMAGE_FILE_MACHINE_AMD64, process, GetCurrentThread(), &frame, &ctx, nullptr,
		SymFunctionTableAccess64, SymGetModuleBase64, nullptr); i++) {
		char buffer[sizeof(SYMBOL_INFO) + 256] = {};
		SYMBOL_INFO* symbol = (SYMBOL_INFO*)buffer;
		symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
		symbol->MaxNameLen = 255;
		DWORD64 displacement = 0;
		IMAGEHLP_LINE64 line{ sizeof(IMAGEHLP_LINE64) };
		DWORD lineDisplacement = 0;
		const bool hasSymbol = SymFromAddr(process, frame.AddrPC.Offset, &displacement, symbol);
		const bool hasLine = SymGetLineFromAddr64(process, frame.AddrPC.Offset, &lineDisplacement, &line);
		printf("  #%02d %s", i, hasSymbol ? symbol->Name : "?");
		if (hasLine)
			printf("  %s:%lu", line.FileName, line.LineNumber);
		printf("\n");
	}
	fflush(stdout);

	// A crash report: a minidump in the user folder's "crashes" (for a debugger), and in normal
	// play a message saying where it is (test and benchmark runs leave no dialog on the screen)
	std::error_code ec;
	const std::filesystem::path dir = g_userPath / "crashes";
	std::filesystem::create_directories(dir, ec);
	char name[64];
	SYSTEMTIME st;
	GetLocalTime(&st);
	snprintf(name, sizeof(name), "crash-%04d%02d%02d-%02d%02d%02d.dmp", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
	const std::filesystem::path dumpPath = dir / name;
	HANDLE file = CreateFileW(dumpPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (file != INVALID_HANDLE_VALUE) {
		MINIDUMP_EXCEPTION_INFORMATION mei{ GetCurrentThreadId(), info, FALSE };
		const bool ok = MiniDumpWriteDump(process, GetCurrentProcessId(), file,
			(MINIDUMP_TYPE)(MiniDumpWithThreadInfo | MiniDumpWithIndirectlyReferencedMemory), &mei, nullptr, nullptr);
		CloseHandle(file);
		printf("Crash report %s: %s\n", ok ? "written" : "failed", PathToUtf8(dumpPath).c_str());
		fflush(stdout);
		const bool scripted = g_settings.value("test", false) || g_settings.contains("benchmark") || g_settings.contains("menuTest")
			|| g_settings.contains("lobbyTest") || g_settings.contains("campaignTest");
		if (ok && !scripted) {
			ShowErrorBox("wkbai", g_crashText[0] + "\n\n" + PathToUtf8(dumpPath) + "\n\n" + g_crashText[1]);
		}
	}
	return EXCEPTION_CONTINUE_SEARCH;
}

// The game folder when wkconfig.json's "gamePath" has no data.bcp: the Steam install of Warrior
// Kings: Battles (Steam's folder from the registry, its other library folders from
// steamapps\libraryfolders.vdf). Empty if not found.
static std::filesystem::path FindSteamGameFolder()
{
	wchar_t steam[MAX_PATH] = {};
	DWORD size = sizeof(steam);
	if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath", RRF_RT_REG_SZ, nullptr, steam, &size) != ERROR_SUCCESS)
		return {};
	std::vector<std::filesystem::path> libraries = { std::filesystem::path(steam) };
	std::ifstream vdf(std::filesystem::path(steam) / "steamapps" / "libraryfolders.vdf");
	std::string line;
	while (std::getline(vdf, line)) {
		// "path"		"D:\\SteamLibrary"
		const size_t key = line.find("\"path\"");
		if (key == std::string::npos)
			continue;
		const size_t a = line.find('"', key + 6), b = line.rfind('"');
		if (a == std::string::npos || b <= a)
			continue;
		std::string path = line.substr(a + 1, b - a - 1);
		for (size_t i = 0; (i = path.find("\\\\", i)) != std::string::npos; i++)
			path.erase(i, 1);
		libraries.push_back(PathFromUtf8(path));
	}
	for (const auto& library : libraries) {
		const auto folder = library / "steamapps" / "common" / "Warrior Kings Battles";
		std::error_code ec;
		if (std::filesystem::exists(folder / "data.bcp", ec))
			return folder;
	}
	return {};
}
#endif

void LaunchTest();
extern int g_testExitCode; // 1 when the test failed (test.cpp)

// "exportGltf": [paths] in wkconfig.json: each Mesh3 model (or every one in a folder and its
// subfolders, in data.bcp or a mod) written as .glb under the user folder's "exported" folder, at
// its own path ("Buildings\Manor\Fully Built\DEFAULT.glb"); then wkbre2 exits. A modder edits
// one and puts it in "saved" at the same path, where it replaces the model (docs/engine/gltf.md).
static void ExportGltfModels(const nlohmann::json& list)
{
	LoadBCP("data.bcp");
	std::vector<std::string> meshes;
	auto isMesh = [](const std::string& f) { return f.size() > 6 && StrCICompare(f.substr(f.size() - 6).c_str(), ".mesh3") == 0; };
	auto walk = [&](const std::string& dir, auto& self) -> void {
		std::unique_ptr<std::vector<std::string>> files(ListFiles(dir.c_str()));
		for (const std::string& f : *files)
			if (isMesh(f))
				meshes.push_back(dir + "\\" + f);
		std::unique_ptr<std::vector<std::string>> dirs(ListDirectories(dir.c_str()));
		for (const std::string& d : *dirs)
			self(dir + "\\" + d, self);
	};
	for (const auto& item : list.is_array() ? list : nlohmann::json::array({ list })) {
		const std::string path = item.get<std::string>();
		if (isMesh(path))
			meshes.push_back(path);
		else
			walk(path, walk);
	}
	int written = 0;
	for (const std::string& path : meshes) {
		Mesh mesh;
		mesh.load(path.c_str());
		std::filesystem::path out = g_userPath / "exported" / PathFromUtf8(path);
		out.replace_extension(".glb");
		std::filesystem::create_directories(out.parent_path());
		if (mesh.saveGltf(PathToUtf8(out).c_str())) {
			printf("Exported %s\n", PathToUtf8(out).c_str());
			written++;
		}
		else
			printf("Could not export %s\n", path.c_str());
	}
	printf("Exported %d of %zu models\n", written, meshes.size());
}

void LaunchQSM() {
	LoadBCP("data.bcp");
	Loc::Init(); // the player's language (after the mods, which may bring one)
#ifdef _WIN32
	g_crashText[0] = Tr("box.crash", "wkbai has crashed. A crash report was saved to");
	g_crashText[1] = Tr("box.crash-report", "Please attach it (and wkbai's log) when you report the problem.");
#endif
	InitWindow();
	AgentServer::ApplySettings(); // agent control, if the option is on (off by default)
	ImGuiImpl_Init();
	IRenderer* gfx = CreateRenderer();
	gfx->Init();
	SetRenderer(gfx);
	ImGuiImpl_CreateFontsTexture(gfx);
	// the first start: the graphics quality for this graphics card (GraphicsPresets.h)
	ApplyFirstStartPreset();
	UpgradeSavedPreset(); // (or a quality saved by an earlier version brought up to date)
	ApplyBenchmarkPreset(); // (test runs: the benchmark's "preset")

	// The menus (redata/FrontEndUI.lua), with the game's cursor
	FrontEnd frontEnd{ gfx };
	WndSetCursor(WndCreateCursor("Interface\\C_DEFAULT.TGA"));

	// the original's intro video, before the menus (and their music); "introVideoFile" plays
	// another file instead (test runs)
	PlayIntroVideo(gfx, PathFromUtf8(g_settings.value("introVideoFile", std::string())));

	QuickStartMenu qsm{ gfx };

	// Test runs: "menuTest": { "open": [screens], "frames": n, "screenshot": path } opens the
	// screens, saves a screenshot after n frames and quits
	const nlohmann::json menuTest = g_settings.value("menuTest", nlohmann::json());
	int menuFrame = 0;

	while (!g_windowQuit) {
		// "menuTest": { ..., "hold": { "x", "y", "from", "to", "shift" } }: the left button held
		// there from frame "from" to frame "to" (window pixels), as a player holding a button,
		// with Shift held as well if "shift" is true; "button": 3 holds the right button instead;
		// "holds": [ ... ] for several in turn
		nlohmann::json holds = nlohmann::json::array();
		if (menuTest.is_object() && menuTest.contains("hold"))
			holds.push_back(menuTest["hold"]);
		if (menuTest.is_object() && menuTest.contains("holds"))
			for (const auto& h : menuTest["holds"])
				holds.push_back(h);
		for (const nlohmann::json& hold : holds) {
			const int from = hold.value("from", 30), to = hold.value("to", 90);
			const int button = hold.value("button", (int)SDL_BUTTON_LEFT) == SDL_BUTTON_RIGHT ? SDL_BUTTON_RIGHT : SDL_BUTTON_LEFT;
			if (menuFrame + 1 >= from && menuFrame + 1 <= to) {
				g_mouseX = hold.value("x", 0);
				g_mouseY = hold.value("y", 0);
				g_mousePressed[button] = menuFrame + 1 == from;
				g_mouseDown[button] = true;
				g_modShift = hold.value("shift", false);
			}
			else if (menuFrame + 1 == to + 1) {
				g_mouseDown[button] = false;
				g_mouseReleased[button] = true;
				g_modShift = false;
			}
		}
		ImGuiImpl_NewFrame();
		qsm.draw();
		frontEnd.frame(FrontEnd::Place::MAIN_MENU);
		for (const FrontEnd::Request& request : frontEnd.takeRequests())
			qsm.handleRequest(request);

		gfx->ClearFrame();
		gfx->BeginDrawing();
		gfx->InitImGuiDrawing();
		ImGuiImpl_Render(gfx);
		if (menuTest.is_object()) {
			menuFrame++;
			if (menuFrame == 2)
				for (const auto& screen : menuTest.value("open", nlohmann::json::array()))
					frontEnd.open(screen.get<std::string>());
			if (menuFrame == menuTest.value("frames", 60)) {
				gfx->SaveScreenshot(menuTest.value("screenshot", std::string("menu.bmp")).c_str());
				g_windowQuit = true;
			}
		}
		gfx->EndDrawing();
		HandleWindow();

		qsm.launchGame();
	}
}

// The log (stdout) kept a whole line at a time, and on the disk within 10 ms. Unbuffered, the C
// runtime wrote a redirected log a character at a time, and another writer of the same file (a
// library's stderr: the tests put both in one log) could land in a line's middle: a lockstep
// test's chat line read 3 letters short. A buffer, emptied every 10 ms by a thread of its own (a
// test that kills the program loses no more than those), at a crash (PrintCrash) and at the exit.
static std::atomic<bool> g_logFlushing{ false };
static void BufferLog()
{
	static char buffer[1 << 16];
	setvbuf(stdout, buffer, _IOFBF, sizeof(buffer));
	g_logFlushing = true;
	std::thread([]() {
		while (g_logFlushing) {
			std::this_thread::sleep_for(std::chrono::milliseconds(10));
			if (g_logFlushing)
				fflush(stdout);
		}
	}).detach();
	// (registered first, so the exit's handlers run it last: after their lines, before the C
	// runtime closes the streams)
	atexit([]() { g_logFlushing = false; fflush(stdout); });
}

int main(int argc, char** argv)
//int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR cmdArgs, int showMode)
{
	BufferLog();
#ifdef _WIN32
	// A window that handles no messages for 5 s (a map or the game set loading, shaders being
	// compiled) is replaced by Windows with a frozen "ghost" copy at its windowed size: a
	// borderless fullscreen game seemed to shrink to half its size and grow again
	DisableProcessWindowsGhosting();
	SetUnhandledExceptionFilter(PrintCrash);
	// also first: an access violation in a 25-minute AI game ended the process without the filter
	// running (no report, no dump). Reported once; the search goes on as before.
	// A stack overflow leaves the handler no stack to report on (it died itself, as an access
	// violation): stack kept back for it, and overflows reported too
	ULONG guarantee = 256 * 1024;
	SetThreadStackGuarantee(&guarantee);
	AddVectoredExceptionHandler(1, [](EXCEPTION_POINTERS* info) -> LONG {
		static bool reported = false;
		const DWORD code = info->ExceptionRecord->ExceptionCode;
		// also heap corruption, an illegal instruction and division by zero, which end the
		// process without reaching the filter
		if ((code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_STACK_OVERFLOW || code == 0xC0000374 /* heap corruption */
			|| code == EXCEPTION_ILLEGAL_INSTRUCTION || code == EXCEPTION_INT_DIVIDE_BY_ZERO) && !reported) {
			reported = true;
			PrintCrash(info);
		}
		return EXCEPTION_CONTINUE_SEARCH;
	});
	// The ends that are no exception: an uncaught C++ exception (std::terminate), abort(), a
	// C runtime error (an invalid parameter, a pure virtual call). A multiplayer game on Flynn's
	// Fjords closed during loading with no report at all: each now reports where it was, with
	// a dump, as a crash does.
	static auto reportEnd = [](const char* what) {
		static bool reported = false;
		if (reported)
			return;
		reported = true;
		printf("\nCRASH: %s\n", what);
		CONTEXT ctx{};
		RtlCaptureContext(&ctx);
		EXCEPTION_RECORD rec{};
		rec.ExceptionCode = 0xE0000001; // ours: no exception
		rec.ExceptionAddress = (void*)ctx.Rip;
		EXCEPTION_POINTERS pointers{ &rec, &ctx };
		PrintCrash(&pointers);
	};
	std::set_terminate([]() {
		std::string what = "std::terminate (an uncaught C++ exception)";
		if (std::exception_ptr e = std::current_exception()) {
			try { std::rethrow_exception(e); }
			catch (const std::exception& ex) { what += std::string(": ") + typeid(ex).name() + ": " + ex.what(); }
			catch (...) { what += ": not a std::exception"; }
		}
		reportEnd(what.c_str());
		_exit(3);
	});
	signal(SIGABRT, [](int) { reportEnd("abort()"); });
	_set_invalid_parameter_handler([](const wchar_t* expression, const wchar_t* function, const wchar_t* file, unsigned line, uintptr_t) {
		char buf[512];
		snprintf(buf, sizeof(buf), "a C runtime function was given an invalid parameter (%ls in %ls, %ls:%u)",
			expression ? expression : L"?", function ? function : L"?", file ? file : L"?", line);
		reportEnd(buf);
		_exit(3);
	});
	_set_purecall_handler([]() { reportEnd("a pure virtual function was called"); _exit(3); });
	atexit([]() { printf("wkbai: exiting\n"); });
#else
	// An uncaught C++ exception, or one a thread or a destructor let out: where it was, as on
	// Windows (a macOS test run ended with "mutex lock failed" at its exit, and no word where).
	// The stack is still the thrower's here
	static const std::thread::id mainThread = std::this_thread::get_id();
	std::set_terminate([]() {
		std::string what = "std::terminate";
		if (std::exception_ptr e = std::current_exception()) {
			try { std::rethrow_exception(e); }
			catch (const std::exception& ex) { what += std::string(": ") + typeid(ex).name() + ": " + ex.what(); }
			catch (...) { what += ": not a std::exception"; }
		}
		printf("\nCRASH: %s (%s thread)\n", what.c_str(), std::this_thread::get_id() == mainThread ? "the main" : "another");
		fflush(stdout);
#if __has_include(<execinfo.h>)
		void* frames[24];
		backtrace_symbols_fd(frames, backtrace(frames, 24), 1);
#endif
		abort();
	});
#endif
	printf("Welcome to wkbai " WKBAI_VERSION_TEXT " ! :)\n\n");

	// the menus' texts for the translation tools (tools/lang/status.py), without the game's files
	if (argc >= 3 && std::string(argv[1]) == "--lang-texts")
		return WriteInterfaceTexts(argv[2]);

	LoadSettings();
	// (lobby tests stop the program from outside: the log is on the disk within 10 ms, BufferLog)
	g_renderSettings.load();
	LoadKeyBindings();
	g_gamePath = PathFromUtf8(g_settings.value<std::string>("gamePath", "."));
	if (g_settings.contains("userPath"))
		g_userPath = PathFromUtf8(g_settings.at("userPath").get<std::string>());
	else if (const char* appData = getenv("APPDATA")) {
		// %APPDATA%\wkbai; the first time, a copy of the former %APPDATA%\wkbre2 (settings, saves,
		// mods), which stays as it was
		g_userPath = PathFromUtf8(appData) / "wkbai";
		const std::filesystem::path former = PathFromUtf8(appData) / "wkbre2";
		std::error_code ec;
		if (!std::filesystem::exists(g_userPath, ec) && std::filesystem::is_directory(former, ec)) {
			std::filesystem::copy(former, g_userPath, std::filesystem::copy_options::recursive, ec);
			printf("User folder copied from %s to %s%s\n", PathToUtf8(former).c_str(), PathToUtf8(g_userPath).c_str(), ec ? " (incomplete)" : "");
		}
	}

#ifdef _WIN32
	if (!std::filesystem::exists(g_gamePath / "data.bcp"))
		if (const auto steam = FindSteamGameFolder(); !steam.empty()) {
			// the first run: use the Steam install (only read from, never written to)
			printf("Game folder found: %s\n", PathToUtf8(steam).c_str());
			g_gamePath = steam;
			g_settings["gamePath"] = PathToUtf8(steam);
			SaveSettings();
		}
#endif
	// the game's version when wkconfig.json doesn't say: 2 (Battles) when the folder holds its exe
	// or its WKB_Plus.bcp, else 0 (the original Warrior Kings)
	if (!g_settings.contains("gameVersion") && std::filesystem::exists(g_gamePath / "data.bcp")) {
		std::error_code ec;
		const bool battles = std::filesystem::exists(g_gamePath / "Warrior Kings - Battles.exe", ec)
			|| std::filesystem::exists(g_gamePath / "Warrior_Kings_Battles.exe", ec) || std::filesystem::exists(g_gamePath / "WKB_Plus.bcp", ec);
		g_settings["gameVersion"] = battles ? 2 : 0;
		printf("Game version: %s\n", battles ? "Battles (2)" : "Warrior Kings (0)");
		SaveSettings();
	}
	if (!std::filesystem::exists(g_gamePath / "data.bcp")) {
		std::string message = "Could not find the file \"data.bcp\".\n\nYou need to copy \"data.bcp\" from Warrior Kings (Battles) game to the following path:\n\n";
		message += PathToUtf8(std::filesystem::absolute(g_gamePath));
		message += "\n\nYou can also change the entire path in the configuration file \"wkconfig.json\".";
		printf("%s\n", message.c_str());
		Loc::InitForMessage();
		ShowErrorBox("wkbai", Tr("box.no-data", "Could not find the file \"data.bcp\".\n\nYou need to copy \"data.bcp\" from Warrior Kings (Battles) game to the following path:")
			+ "\n\n" + PathToUtf8(std::filesystem::absolute(g_gamePath)) + "\n\n"
			+ Tr("box.no-data-config", "You can also change the entire path in the configuration file \"wkconfig.json\"."));
		return -5;
	}

	try {
		// wkbai's map folders (MapFolder.h), headless: "--author <folder>" compiles one,
		// "--author import <level> [<folder>]" makes one from an original map
		if (argc >= 2 && std::string(argv[1]) == "--author") {
			std::vector<std::string> args(argv + 2, argv + argc);
			return MapFolder::RunCommandLine(args);
		}
		// campaigns as data (Campaign.h), headless: "--campaign convert [<id> [<file>]]" writes the
		// original's .cam (Kingmaker) as campaign.json, "--campaign check <id>", "--campaign list"
		if (argc >= 2 && std::string(argv[1]) == "--campaign") {
			std::vector<std::string> args(argv + 2, argv + argc);
			return Campaigns::RunCommandLine(args);
		}
		// missions as data (Mission.h): "--mission compile <mission.json> [<out.cpp>]" writes the
		// game set script it compiles to, "--mission check <mission.json>"
		if (argc >= 2 && std::string(argv[1]) == "--mission") {
			std::vector<std::string> args(argv + 2, argv + argc);
			return Missions::RunCommandLine(args);
		}
		if (g_settings.contains("exportGltf"))
			ExportGltfModels(g_settings.at("exportGltf"));
		else if (g_settings.contains("loadImagesTest")) {
			// test runs: "loadImagesTest": [paths] loads each picture and prints its size and the
			// mean colour, then quits (the 16-bit TGAs had ended the game)
			LoadBCP("data.bcp");
			for (const auto& path : g_settings.at("loadImagesTest")) {
				const Bitmap bm = Bitmap::loadBitmap(path.get<std::string>().c_str()).convertToR8G8B8A8();
				double sum[3] = {};
				for (size_t i = 0; i + 3 < bm.pixels.size(); i += 4)
					for (int c = 0; c < 3; c++)
						sum[c] += bm.pixels[i + c];
				const double n = std::max<double>(1, bm.pixels.size() / 4);
				printf("IMAGE %s: %ix%i, mean %.0f %.0f %.0f\n", path.get<std::string>().c_str(), bm.width, bm.height, sum[0] / n, sum[1] / n, sum[2] / n);
			}
		}
		else if (g_settings.contains("extractData")) {
			// "extractData": { "folder": "Warrior Kings Game Set", "to": "<directory>" } writes that
			// folder of the game's files (data.bcp, its archives and mods, as the game reads them)
			// to the directory, with its subfolders, then quits: to read the game set's scripts
			LoadBCP("data.bcp");
			const nlohmann::json& cfg = g_settings.at("extractData");
			const std::string folder = cfg.value("folder", std::string("Warrior Kings Game Set"));
			const std::filesystem::path to = PathFromUtf8(cfg.value("to", std::string("extracted")));
			int count = 0;
			auto extract = [&](const std::string& dir, auto& self) -> void {
				std::unique_ptr<std::vector<std::string>> files(ListFiles(dir.c_str()));
				for (const std::string& name : *files) {
					const std::string path = dir + "\\" + name;
					char* data = nullptr;
					int size = 0;
					LoadFile(path.c_str(), &data, &size);
					std::filesystem::path out = to;
					std::string rel = path;
					for (char& c : rel) if (c == '\\') c = '/';
					out /= PathFromUtf8(rel);
					std::filesystem::create_directories(out.parent_path());
					if (FILE* f = _wfopen(out.c_str(), L"wb")) {
						fwrite(data, 1, size, f);
						fclose(f);
						count++;
					}
					free(data);
				}
				std::unique_ptr<std::vector<std::string>> dirs(ListDirectories(dir.c_str()));
				for (const std::string& sub : *dirs)
					self(dir + "\\" + sub, self);
			};
			extract(folder, extract);
			printf("EXTRACTED %d files of %s to %s\n", count, folder.c_str(), PathToUtf8(to).c_str());
		}
		else if (g_settings.value<bool>("test", false))
			LaunchTest();
		else
			LaunchQSM();
	}
	catch (const std::exception& exc) {
		// Report instead of terminating silently
		ferr("Unhandled exception: %s", exc.what());
		if (g_settings.value<bool>("test", false))
			return 1;
	}

	return g_testExitCode;
}
