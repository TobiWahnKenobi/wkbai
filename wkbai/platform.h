// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once
#include <cstddef>

#ifndef _WIN32
void _sleep(int duration);
void Sleep(int duration);
void gets_s(char* destination, size_t len);
template<size_t N> void gets_s(char (&array)[N]) { gets_s(array, N); }
void __debugbreak();
char* itoa(int num, char* buffer, int base);
#endif

#include <cstdio>
// A program started with no console window: its standard output read from `out`, its input and
// errors NUL (/dev/null elsewhere). (_popen runs cmd.exe, which a windowed program opens a console
// window for, one each time: test 97 flashed 108 of them on the screen.) PcloseHidden waits for
// it: its exit code, -1 if it never started.
struct HiddenChild { std::FILE* out = nullptr; void* process = nullptr; };
HiddenChild PopenHidden(const char* exePath);
int PcloseHidden(HiddenChild& child);

// this process's id (a temporary file's name)
unsigned long ProcessId();
// renames `from` over `to`, replacing it at once (a reader sees the old file or the new one):
// false if it could not
#include <filesystem>
bool RenameReplacing(const std::filesystem::path& from, const std::filesystem::path& to);
// writes `size` bytes to `path` whole or not at all: beside it first (<path>.<pid>.<n>.tmp), on the
// disk itself (not only in the system's cache: a power cut after this keeps it), then put in its
// place. A file held open elsewhere (no rename over it) is written in place instead. False if the
// data could not be written; the file there before is then unchanged.
bool WriteFileWhole(const std::filesystem::path& path, const void* data, size_t size);
// the leftovers of WriteFileWhole in `folder` (<name>.<pid>.<n>.tmp) of a program that stopped half
// way, older than a minute (another program's write in progress stays): how many were removed
int RemoveStaleTemporaries(const std::filesystem::path& folder);

// the calling thread's own CPU cycles (Windows; nanoseconds of its CPU time elsewhere): a cost
// measured without the time other programs take the core away
unsigned long long ThreadCycles();

// a sampling profiler of the calling thread (Windows; nothing elsewhere), for the tests: the top
// functions by samples, inclusive and exclusive
#include <string>
#include <vector>
// scripts: also the sim phase (g_simPhase) and the script marks (util/ScriptProfile.h) per sample
void SamplerStart(bool scripts = false);
std::string SamplerStop(int top);
void SamplerHalt(); // stops the sampler; the samples stay until the next start
struct SamplerSample {
	std::vector<unsigned long long> frames; // return addresses, innermost first
	const char* phase = nullptr;
	struct Mark { const void* p; int kind; };
	std::vector<Mark> marks; // outermost first
	unsigned tag = 0; // SamplerTag's value when it was taken
};
const std::vector<SamplerSample>& SamplerSamples();
// a number the next samples carry (the long-game profile: its step), and after SamplerHalt the
// samples with one tag summed up: their phases and their top functions (Windows; "" elsewhere)
void SamplerTag(unsigned tag);
std::string SamplerSummary(unsigned tag, int top);

// the process's own memory now, in bytes (Windows: its private bytes; Linux: its resident set;
// macOS: its physical footprint); 0 where it can't be read. For the long-game profile.
unsigned long long ProcessMemoryBytes();
