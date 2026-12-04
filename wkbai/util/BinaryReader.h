// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#pragma once

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <tuple>
#include "vecmat.h"

struct BinaryReader
{
	// A reader made from a std::string (a network packet) stops at its end: a read past it gives 0
	// (a string what is left) and sets `over`, never the memory after the packet; a guest's short or
	// changed packet read the host's memory. One made from a pointer (a file in memory) has no end.
	const char *pnt;
	const char *end = nullptr;
	bool over = false;
	inline bool has(size_t n) {
		if (!end || (size_t)(end - pnt) >= n) return true;
		over = true; pnt = end; return false;
	}
	template<typename T> inline T readRaw() { T a{}; if (has(sizeof(T))) { memcpy(&a, pnt, sizeof(T)); pnt += sizeof(T); } return a; }
	inline uint8_t readUint8() { return readRaw<uint8_t>(); }
	inline uint16_t readUint16() { return readRaw<uint16_t>(); }
	inline uint32_t readUint32() { return readRaw<uint32_t>(); }
	inline float readFloat() { return readRaw<float>(); }
	inline std::string readString(int numChars) {
		size_t n = numChars > 0 ? (size_t)numChars : 0;
		if (end && n > (size_t)(end - pnt)) { over = true; n = end - pnt; }
		std::string s(pnt, n);
		pnt += n;
		return s;
	}
	inline std::string readStringZ() {
		if (end) {
			const char* z = (const char*)memchr(pnt, 0, end - pnt);
			const size_t len = (z ? z : end) - pnt;
			std::string s(pnt, len);
			pnt += len + (z ? 1 : 0);
			if (!z) over = true;
			return s;
		}
		size_t len = strlen(pnt);
		std::string s(pnt, len);
		pnt += len + 1;
		return s;
	}
	inline Vector3 readVector3() {
		float a[3] = { 0, 0, 0 };
		if (has(12)) { memcpy(a, pnt, 12); pnt += 12; }
		return Vector3(a[0], a[1], a[2]);
	}
	inline void seek(int offset) {
		if (end && offset > 0 && (size_t)offset > (size_t)(end - pnt)) { over = true; pnt = end; return; }
		pnt += offset;
	}
	BinaryReader(void* ptr) : pnt((const char*)ptr) {}
	BinaryReader(const char* ptr) : pnt(ptr) {}
	explicit BinaryReader(const std::string& data) : pnt(data.data()), end(data.data() + data.size()) {}
	BinaryReader(const std::string& data, size_t from) : pnt(data.data() + std::min(from, data.size())), end(data.data() + data.size()) {}

	inline void readTo(uint8_t& val) { val = readUint8(); }
	inline void readTo(uint16_t& val) { val = readUint16(); }
	inline void readTo(uint32_t& val) { val = readUint32(); }
	inline void readTo(int32_t& val) { val = (int32_t)readUint32(); }
	inline void readTo(float& val) { val = readFloat(); }
	inline void readTo(std::string& val) { val = readStringZ(); }
	inline void readTo(Vector3& val) { val = readVector3(); }
	template<typename T, typename ... Args> void readTo(T& val, Args& ... rest) { readTo(val); readTo(rest...); }
	template<typename T, typename ... Args> std::tuple<T, Args...> readValues() {
		std::tuple<T, Args...> readTuple;
		std::apply([this](auto& ... elem) { (readTo(elem), ...); }, readTuple);
		return readTuple;
	}
};
