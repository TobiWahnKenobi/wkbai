// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include <cstdio>
#include <charconv>
#include <chrono>
#include <thread>
#include <utility>

#ifndef _WIN32 // temp
void _sleep(int duration) {std::this_thread::sleep_for(std::chrono::milliseconds(duration));}
void Sleep(int duration) {_sleep(duration);}
void gets_s(char* destination, size_t len) {fgets(destination, len, stdin);}
void __debugbreak() {}
char* itoa(int num, char* buffer, int base) {*std::to_chars(buffer, buffer+33, num, base).ptr = 0; return buffer;}
#endif

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <string>
#include "platform.h"
#include "util/ScriptProfile.h"

HiddenChild PopenHidden(const char* exePath)
{
	HiddenChild child;
	SECURITY_ATTRIBUTES sa{ sizeof(sa), nullptr, TRUE };
	HANDLE readEnd = nullptr, writeEnd = nullptr;
	if (!CreatePipe(&readEnd, &writeEnd, &sa, 0))
		return child;
	SetHandleInformation(readEnd, HANDLE_FLAG_INHERIT, 0); // only the child's end is inherited
	HANDLE nul = CreateFileA("NUL", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);
	STARTUPINFOA si{};
	si.cb = sizeof(si);
	si.dwFlags = STARTF_USESTDHANDLES;
	si.hStdInput = nul;
	si.hStdOutput = writeEnd;
	si.hStdError = nul;
	PROCESS_INFORMATION pi{};
	std::string commandLine = std::string("\"") + exePath + "\"";
	// the environment (WKB_TEST and the like, set with _putenv_s) inherited
	const BOOL started = CreateProcessA(exePath, commandLine.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
	CloseHandle(writeEnd); // else the read never ends
	if (nul != INVALID_HANDLE_VALUE)
		CloseHandle(nul);
	if (!started) {
		CloseHandle(readEnd);
		return child;
	}
	CloseHandle(pi.hThread);
	child.out = _fdopen(_open_osfhandle((intptr_t)readEnd, _O_RDONLY | _O_TEXT), "r");
	child.process = pi.hProcess;
	return child;
}

int PcloseHidden(HiddenChild& child)
{
	if (child.out)
		fclose(child.out); // closes the pipe's handle too
	DWORD code = (DWORD)-1;
	if (child.process) {
		WaitForSingleObject((HANDLE)child.process, INFINITE);
		GetExitCodeProcess((HANDLE)child.process, &code);
		CloseHandle((HANDLE)child.process);
	}
	child = {};
	return (int)code;
}
#endif

#ifdef _WIN32
unsigned long ProcessId() { return GetCurrentProcessId(); }
bool RenameReplacing(const std::filesystem::path& from, const std::filesystem::path& to)
{
	return MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
}
// (MOVEFILE_WRITE_THROUGH: the rename itself on the disk before it returns)
static bool RenameToDisk(const std::filesystem::path& from, const std::filesystem::path& to)
{
	return MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}
static bool WriteToDisk(const std::filesystem::path& path, const void* data, size_t size)
{
	HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (h == INVALID_HANDLE_VALUE)
		return false;
	bool ok = true;
	const char* p = (const char*)data;
	size_t left = size;
	while (ok && left > 0) {
		const DWORD chunk = left > (1u << 30) ? (DWORD)(1u << 30) : (DWORD)left;
		DWORD written = 0;
		ok = WriteFile(h, p, chunk, &written, nullptr) && written == chunk;
		p += chunk;
		left -= chunk;
	}
	ok = ok && FlushFileBuffers(h);
	return CloseHandle(h) && ok;
}
static void SyncFolderOf(const std::filesystem::path&) {} // (RenameToDisk's MOVEFILE_WRITE_THROUGH)
#else
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <cstdint>
#include <string>
#include "platform.h"
#include "util/ScriptProfile.h"
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
unsigned long ProcessId() { return (unsigned long)getpid(); }

HiddenChild PopenHidden(const char* exePath)
{
	HiddenChild c;
	int fds[2];
	if (pipe(fds) != 0)
		return c;
	const pid_t pid = fork();
	if (pid < 0) {
		close(fds[0]);
		close(fds[1]);
		return c;
	}
	if (pid == 0) {
		const int null = open("/dev/null", O_RDWR);
		dup2(null, 0);
		dup2(fds[1], 1);
		dup2(null, 2);
		close(fds[0]);
		close(fds[1]);
		execl(exePath, exePath, (char*)nullptr);
		_exit(127);
	}
	close(fds[1]);
	c.out = fdopen(fds[0], "r");
	c.process = (void*)(intptr_t)pid;
	return c;
}

int PcloseHidden(HiddenChild& child)
{
	if (child.out)
		fclose(child.out);
	child.out = nullptr;
	if (!child.process)
		return -1;
	int status = 0;
	const pid_t pid = (pid_t)(intptr_t)child.process;
	child.process = nullptr;
	if (waitpid(pid, &status, 0) != pid)
		return -1;
	return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

int _get_pgmptr(char** path)
{
	static std::string exe;
	if (exe.empty()) {
#ifdef __APPLE__
		uint32_t size = 0;
		_NSGetExecutablePath(nullptr, &size);
		std::string p(size, '\0');
		if (_NSGetExecutablePath(p.data(), &size) == 0) {
			char real[4096];
			exe = realpath(p.c_str(), real) ? real : p.c_str();
		}
#else
		char buf[4096];
		const ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
		if (n > 0)
			exe.assign(buf, (size_t)n);
#endif
	}
	*path = exe.data();
	return exe.empty() ? EINVAL : 0;
}
bool RenameReplacing(const std::filesystem::path& from, const std::filesystem::path& to)
{
	std::error_code ec; // (rename(2) replaces it at once)
	std::filesystem::rename(from, to, ec);
	return !ec;
}
#include <cerrno>
static bool WriteToDisk(const std::filesystem::path& path, const void* data, size_t size)
{
	const int fd = open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
	if (fd < 0)
		return false;
	bool ok = true;
	const char* p = (const char*)data;
	size_t left = size;
	while (ok && left > 0) {
		const ssize_t n = write(fd, p, left);
		if (n < 0 && errno == EINTR)
			continue;
		ok = n > 0;
		if (ok) {
			p += n;
			left -= (size_t)n;
		}
	}
#ifdef __APPLE__
	// (macOS's fsync leaves it in the drive's cache: F_FULLFSYNC empties that too)
	ok = ok && (fcntl(fd, F_FULLFSYNC) == 0 || fsync(fd) == 0);
#else
	ok = ok && fsync(fd) == 0;
#endif
	return close(fd) == 0 && ok;
}
static bool RenameToDisk(const std::filesystem::path& from, const std::filesystem::path& to) { return RenameReplacing(from, to); }
// the folder's entry of the renamed file on the disk too
static void SyncFolderOf(const std::filesystem::path& path)
{
	std::filesystem::path folder = path.parent_path();
	if (folder.empty())
		folder = ".";
	const int fd = open(folder.c_str(), O_RDONLY | O_CLOEXEC);
	if (fd >= 0) {
		fsync(fd);
		close(fd);
	}
}
#endif

#include <atomic>
bool WriteFileWhole(const std::filesystem::path& path, const void* data, size_t size)
{
	static std::atomic<unsigned> counter{ 0 };
	char suffix[64];
	snprintf(suffix, sizeof(suffix), ".%lu.%u.tmp", ProcessId(), counter++);
	std::filesystem::path tmp = path;
	tmp += suffix;
	std::error_code ec;
	if (!WriteToDisk(tmp, data, size)) {
		std::filesystem::remove(tmp, ec);
		return false;
	}
	if (RenameToDisk(tmp, path)) {
		SyncFolderOf(path);
		return true;
	}
	// (the place not to be replaced, e.g. a file another program holds open: written there)
	std::filesystem::remove(tmp, ec);
	return WriteToDisk(path, data, size);
}

int RemoveStaleTemporaries(const std::filesystem::path& folder)
{
	// <anything>.<digits>.<digits>.tmp (wide characters on Windows)
	const auto ours = [](const std::filesystem::path::string_type& name) {
		if (name.size() < 9 || name[name.size() - 4] != '.' || name[name.size() - 3] != 't' || name[name.size() - 2] != 'm'
			|| name[name.size() - 1] != 'p')
			return false;
		size_t end = name.size() - 4;
		for (int part = 0; part < 2; part++) {
			size_t start = end;
			while (start > 0 && name[start - 1] >= '0' && name[start - 1] <= '9')
				start--;
			if (start == end || start == 0 || name[start - 1] != '.')
				return false;
			end = start - 1;
		}
		return end > 0;
	};
	int removed = 0;
	std::error_code ec;
	const auto now = std::filesystem::file_time_type::clock::now();
	for (std::filesystem::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
		std::error_code fec;
		if (!it->is_regular_file(fec) || !ours(it->path().filename().native()))
			continue;
		const auto when = it->last_write_time(fec);
		if (fec || now - when < std::chrono::minutes(1))
			continue;
		if (std::filesystem::remove(it->path(), fec))
			removed++;
	}
	return removed;
}

#ifdef _WIN32
unsigned long long ThreadCycles()
{
	ULONG64 c = 0;
	QueryThreadCycleTime(GetCurrentThread(), &c);
	return c;
}
#else
#include <ctime>
unsigned long long ThreadCycles()
{
	timespec t{};
	clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
	return (unsigned long long)t.tv_sec * 1000000000ull + t.tv_nsec;
}
#endif

// A sampling profiler for the tests (Windows): a thread that stops the given one about 1000 times
// a second and notes the functions on its stack (by the PDB). SamplerStop: the top functions by
// samples with them on the stack (inclusive) and on top (exclusive).
#ifdef _WIN32
#include <dbghelp.h>
#include <atomic>
#include <map>
#include <vector>
#include <algorithm>
#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "winmm.lib")
extern "C" __declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int);
extern "C" __declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int);
namespace {
	std::atomic<bool> g_samplerRun{ false };
	// (a sampler still running at exit stops: a joinable std::thread destroyed would terminate)
	struct SamplerThread {
		std::thread t;
		~SamplerThread() { g_samplerRun = false; if (t.joinable()) t.join(); }
		SamplerThread& operator=(std::thread&& o) { t = std::move(o); return *this; }
		void join() { t.join(); }
	} g_samplerThread;
	std::vector<SamplerSample> g_samples;
	DWORD g_samplerThreadId = 0;
	// the samples' frames (by the unwind tables; 128 deep: a script's tree nests deep)
	constexpr int SAMPLER_FRAMES = 128;
	std::atomic<unsigned> g_samplerTag{ 0 };
}
void SamplerTag(unsigned tag) { g_samplerTag = tag; }
ScriptMarks g_scriptMarks;
bool g_scriptMarksOn = false;
bool ScriptMarksThisThread() { return GetCurrentThreadId() == g_samplerThreadId; }
const std::vector<SamplerSample>& SamplerSamples() { return g_samples; }
void SamplerStart(bool scripts)
{
	if (g_samplerRun) return;
	HANDLE target = nullptr;
	DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &target, THREAD_ALL_ACCESS, FALSE, 0);
	g_samples.clear();
	g_samplerThreadId = GetCurrentThreadId();
	g_scriptMarks.depth = 0;
	g_scriptMarksOn = scripts;
	g_samplerRun = true;
	timeBeginPeriod(1);
	g_samplerThread = std::thread([target, scripts]() {
		HANDLE process = GetCurrentProcess();
		extern std::atomic<const char*> g_simPhase;
		while (g_samplerRun) {
			Sleep(1);
			if (SuspendThread(target) == (DWORD)-1) continue;
			CONTEXT c{};
			c.ContextFlags = CONTEXT_FULL;
			// (nothing allocated while it is stopped: it may hold the heap's lock)
			DWORD64 frames[SAMPLER_FRAMES];
			ScriptMarks::Entry marks[ScriptMarks::MAX];
			int n = 0, m = 0;
			const char* phase = nullptr;
			const unsigned tag = g_samplerTag.load(std::memory_order_relaxed);
			if (GetThreadContext(target, &c)) {
				for (; n < SAMPLER_FRAMES && c.Rip; n++) {
					frames[n] = c.Rip;
					DWORD64 base = 0;
					PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(c.Rip, &base, nullptr);
					if (!f) { c.Rip = *(DWORD64*)c.Rsp; c.Rsp += 8; continue; }
					void* handler = nullptr; DWORD64 frame = 0;
					RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, c.Rip, f, &c, &handler, &frame, nullptr);
				}
				if (scripts) {
					phase = g_simPhase.load(std::memory_order_relaxed);
					m = std::min(g_scriptMarks.depth, ScriptMarks::MAX);
					for (int i = 0; i < m; i++) marks[i] = g_scriptMarks.e[i];
				}
			}
			ResumeThread(target);
			if (n) {
				SamplerSample s;
				s.frames.assign(frames, frames + n);
				s.phase = phase;
				s.tag = tag;
				s.marks.resize(m);
				for (int i = 0; i < m; i++) s.marks[i] = { marks[i].p, marks[i].kind };
				g_samples.push_back(std::move(s));
			}
		}
		CloseHandle(target);
		(void)process;
	});
}
// stops the sampling thread (once)
void SamplerHalt()
{
	if (!g_samplerRun) return;
	g_samplerRun = false;
	g_samplerThread.join();
	g_scriptMarksOn = false;
	timeEndPeriod(1);
}
std::string SamplerStop(int top)
{
	if (!g_samplerRun && g_samples.empty()) return {};
	SamplerHalt();
	HANDLE process = GetCurrentProcess();
	SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
	SymInitialize(process, nullptr, TRUE);
	std::map<DWORD64, std::string> names;
	auto nameOf = [&](DWORD64 a) -> const std::string& {
		auto it = names.find(a);
		if (it != names.end()) return it->second;
		char buf[sizeof(SYMBOL_INFO) + 512] = {};
		SYMBOL_INFO* sym = (SYMBOL_INFO*)buf;
		sym->SizeOfStruct = sizeof(SYMBOL_INFO);
		sym->MaxNameLen = 511;
		DWORD64 disp = 0;
		std::string n = SymFromAddr(process, a, &disp, sym) ? std::string(sym->Name) : "?";
		return names[a] = n;
	};
	std::map<std::string, int> incl, excl;
	for (const auto& sample : g_samples) {
		const auto& st = sample.frames;
		std::vector<const std::string*> seen;
		for (size_t i = 0; i < st.size(); i++) {
			const std::string& n = nameOf(st[i]);
			if (i == 0) excl[n]++;
			if (std::find(seen.begin(), seen.end(), &n) == seen.end()) { seen.push_back(&n); incl[n]++; }
		}
	}
	SymCleanup(process);
	auto list = [&](std::map<std::string, int>& m, const char* title) {
		std::vector<std::pair<int, std::string>> v;
		for (auto& [n, c] : m) v.emplace_back(c, n);
		std::sort(v.rbegin(), v.rend());
		std::string s = std::string(title) + ":\n";
		char buf[600];
		for (int i = 0; i < top && i < (int)v.size(); i++) {
			snprintf(buf, sizeof(buf), "  %5.1f%%  %s\n", 100.0 * v[i].first / std::max<size_t>(1, g_samples.size()), v[i].second.c_str());
			s += buf;
		}
		return s;
	};
	char head[100];
	snprintf(head, sizeof(head), "%zu samples\n", g_samples.size());
	return head + list(incl, "on the stack") + list(excl, "on top");
}
std::string SamplerSummary(unsigned tag, int top)
{
	if (g_samplerRun)
		return {};
	HANDLE process = GetCurrentProcess();
	static bool symbols = false;
	if (!symbols) {
		SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
		SymInitialize(process, nullptr, TRUE);
		symbols = true;
	}
	static std::map<DWORD64, std::string> names;
	auto nameOf = [&](DWORD64 a) -> const std::string& {
		auto it = names.find(a);
		if (it != names.end()) return it->second;
		char buf[sizeof(SYMBOL_INFO) + 512] = {};
		SYMBOL_INFO* sym = (SYMBOL_INFO*)buf;
		sym->SizeOfStruct = sizeof(SYMBOL_INFO);
		sym->MaxNameLen = 511;
		DWORD64 disp = 0;
		std::string n = SymFromAddr(process, a, &disp, sym) ? std::string(sym->Name) : "?";
		return names[a] = n;
	};
	std::map<std::string, int> incl, excl, phases;
	int count = 0;
	for (const auto& sample : g_samples) {
		if (sample.tag != tag)
			continue;
		count++;
		phases[sample.phase ? sample.phase : "?"]++;
		std::vector<const std::string*> seen;
		for (size_t i = 0; i < sample.frames.size(); i++) {
			const std::string& n = nameOf(sample.frames[i]);
			if (i == 0) excl[n]++;
			if (std::find(seen.begin(), seen.end(), &n) == seen.end()) { seen.push_back(&n); incl[n]++; }
		}
	}
	auto list = [&](std::map<std::string, int>& m, const char* title, int most) {
		std::vector<std::pair<int, std::string>> v;
		for (auto& [n, c] : m) v.emplace_back(c, n);
		std::sort(v.rbegin(), v.rend());
		std::string s = std::string(title) + ":";
		char buf[600];
		for (int i = 0; i < most && i < (int)v.size(); i++) {
			snprintf(buf, sizeof(buf), " %.0f%% %s;", 100.0 * v[i].first / std::max(1, count), v[i].second.c_str());
			s += buf;
		}
		return s;
	};
	return std::to_string(count) + " samples; " + list(phases, "phases", 6) + " " + list(incl, "on the stack", top) + " " + list(excl, "on top", 8);
}
#else
ScriptMarks g_scriptMarks;
bool g_scriptMarksOn = false;
bool ScriptMarksThisThread() { return false; }
namespace { std::vector<SamplerSample> g_samples; }
const std::vector<SamplerSample>& SamplerSamples() { return g_samples; }
void SamplerStart(bool) {}
void SamplerHalt() {}
std::string SamplerStop(int) { return {}; }
void SamplerTag(unsigned) {}
std::string SamplerSummary(unsigned, int) { return {}; }
#endif

// debugging: the functions on the stack, by the debugger's symbols (RelWithDebInfo's PDB): "f < g < ..."
#ifdef _WIN32
#include <dbghelp.h>
#pragma comment(lib, "dbghelp.lib")
std::string DebugCallers(int skip, int count)
{
	static bool symbols = false;
	HANDLE process = GetCurrentProcess();
	if (!symbols) {
		SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
		SymInitialize(process, nullptr, TRUE);
		symbols = true;
	}
	void* frames[32];
	const USHORT n = CaptureStackBackTrace((DWORD)skip, (DWORD)(count < 32 ? count : 32), frames, nullptr);
	alignas(SYMBOL_INFO) char buffer[sizeof(SYMBOL_INFO) + 256];
	SYMBOL_INFO* sym = (SYMBOL_INFO*)buffer;
	std::string chain;
	for (USHORT f = 0; f < n; f++) {
		memset(buffer, 0, sizeof(buffer));
		sym->SizeOfStruct = sizeof(SYMBOL_INFO);
		sym->MaxNameLen = 255;
		DWORD64 off = 0;
		chain += SymFromAddr(process, (DWORD64)frames[f], &off, sym) ? std::string(sym->Name) : std::string("?");
		if (f + 1 < n)
			chain += " < ";
	}
	return chain;
}
#else
std::string DebugCallers(int, int) { return std::string(); }
#endif

#ifdef _WIN32
#include <psapi.h>
unsigned long long ProcessMemoryBytes()
{
	// (through kernel32's K32 name: no psapi.lib to link)
	using Fn = BOOL(WINAPI*)(HANDLE, PPROCESS_MEMORY_COUNTERS, DWORD);
	static const Fn get = (Fn)(void*)GetProcAddress(GetModuleHandleA("kernel32.dll"), "K32GetProcessMemoryInfo");
	PROCESS_MEMORY_COUNTERS_EX pmc = {};
	if (!get || !get(GetCurrentProcess(), (PPROCESS_MEMORY_COUNTERS)&pmc, sizeof(pmc)))
		return 0;
	return pmc.PrivateUsage;
}
#elif defined(__APPLE__)
#include <mach/mach.h>
unsigned long long ProcessMemoryBytes()
{
	task_vm_info_data_t info = {};
	mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
	if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&info, &count) != KERN_SUCCESS)
		return 0;
	return info.phys_footprint;
}
#else
unsigned long long ProcessMemoryBytes()
{
	unsigned long long pages = 0, resident = 0;
	if (FILE* f = fopen("/proc/self/statm", "r")) {
		if (fscanf(f, "%llu %llu", &pages, &resident) != 2)
			resident = 0;
		fclose(f);
	}
	return resident * (unsigned long long)sysconf(_SC_PAGESIZE);
}
#endif
