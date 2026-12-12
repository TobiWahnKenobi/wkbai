// wkbai - the Microsoft C runtime's names the code uses, on Linux and macOS
//
// Included before every C++ file outside Windows (wkbai/CMakeLists.txt, -include): the same
// calls then build everywhere, each doing what it does on Windows. Nothing here may change what
// the simulation computes: these are files, strings and the environment, no maths.

#pragma once
#ifndef _WIN32

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <filesystem>
#include <string>
#include <strings.h>

// case-insensitive comparisons (ASCII letters, as the C locale's)
inline int _stricmp(const char* a, const char* b) { return strcasecmp(a, b); }
inline int _strnicmp(const char* a, const char* b, size_t n) { return strncasecmp(a, b, n); }

// _wfopen(path.c_str(), L"rb"): a std::filesystem::path's c_str() is UTF-8 char here, the mode
// still a wide literal
inline FILE* _wfopen(const char* path, const wchar_t* mode)
{
	char m[16] = {};
	for (size_t i = 0; i + 1 < sizeof(m) && mode[i]; i++)
		m[i] = (char)mode[i];
	return fopen(path, m);
}
// and _wfopen(path.wstring().c_str(), L"rb"): the wide name back to the path's own (UTF-8)
inline FILE* _wfopen(const wchar_t* path, const wchar_t* mode)
{
	return _wfopen(std::filesystem::path(path).c_str(), mode);
}
inline int _wfopen_s(FILE** f, const char* path, const wchar_t* mode)
{
	*f = _wfopen(path, mode);
	return *f ? 0 : errno;
}

// Microsoft's order of the arguments: (result, time)
inline int localtime_s(struct tm* result, const time_t* t) { return localtime_r(t, result) ? 0 : errno; }
inline int gmtime_s(struct tm* result, const time_t* t) { return gmtime_r(t, result) ? 0 : errno; }

inline int _putenv_s(const char* name, const char* value) { return setenv(name, value, 1); }

// the running program's full path (platform.cpp)
int _get_pgmptr(char** path);

#endif
