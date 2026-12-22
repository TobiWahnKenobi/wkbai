// wkbai - the host's map for a multiplayer game's guests (NetMaps.h)

#include "NetMaps.h"
#include "platform.h"
#include "MapFolder.h"
#include "network.h"
#include "file.h"
#include "util/StriCompare.h"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <mutex>

namespace fs = std::filesystem;

namespace NetMaps {
namespace {
	// what a package holds: map.json and the cache the game loads (MapFolder.h); the first two and
	// the level are needed
	const char* const FILES[] = { "map.json", "build/map.bcm", "build/level.txt", "build/map.wkbmap", "build/map.water" };
	const size_t NEEDED = 3;

	bool ReadAll(const fs::path& p, std::string& out)
	{
		std::ifstream f(p, std::ios::binary);
		if (!f)
			return false;
		out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
		return true;
	}
	bool WriteAll(const fs::path& p, const std::string& data)
	{
		std::error_code ec;
		fs::create_directories(p.parent_path(), ec);
		std::ofstream f(p, std::ios::binary);
		f.write(data.data(), (std::streamsize)data.size());
		f.close(); // (the last of it leaves the buffer here: a full disk shows)
		return (bool)f;
	}
	uint64_t Fnv(uint64_t h, const void* data, size_t n)
	{
		for (size_t i = 0; i < n; i++) { h ^= ((const uint8_t*)data)[i]; h *= 1099511628211ull; }
		return h;
	}
	std::string Name(const std::string& gamePath)
	{
		std::string p = gamePath;
		while (!p.empty() && (p.back() == '\\' || p.back() == '/'))
			p.pop_back();
		const size_t slash = p.find_last_of("\\/");
		return slash == std::string::npos ? p : p.substr(slash + 1);
	}
	// a folder name from the host: no path, nothing Windows refuses (FileNameOk)
	bool SafeName(const std::string& n)
	{
		return n.size() < 200 && n.find("..") == std::string::npos && FileNameOk(n);
	}
	fs::path Root() { return g_userPath / "netmaps"; }

	void PutU16(std::string& s, uint16_t v) { s.append((const char*)&v, 2); }
	void PutU64(std::string& s, uint64_t v) { s.append((const char*)&v, 8); }
	void PutZ(std::string& s, const std::string& v) { s += v; s.push_back('\0'); }
	struct Reader {
		const std::string& s;
		size_t at = 0;
		bool bad = false;
		std::string z()
		{
			const size_t end = s.find('\0', at);
			if (end == std::string::npos) { bad = true; return {}; }
			std::string v = s.substr(at, end - at);
			at = end + 1;
			return v;
		}
		template<class T> T num()
		{
			T v{};
			if (at + sizeof(T) > s.size()) { bad = true; return v; }
			memcpy(&v, s.data() + at, sizeof(T));
			at += sizeof(T);
			return v;
		}
	};

	// LocalHash's: a folder's files' sizes and times, and their hash
	std::mutex g_hashMutex;
	std::map<std::string, std::pair<std::string, std::string>> g_hashes;
	// the copies in use (Use), by game path
	std::mutex g_useMutex;
	std::map<std::string, std::string> g_used;
}

uint64_t Package::bytes() const
{
	uint64_t n = 0;
	for (const File& f : files)
		n += f.data.size();
	return n;
}

std::string MapFolderOf(const std::string& level)
{
	if (level.empty())
		return {};
	if (MapFolder::IsMapPath(level))
		return "Maps\\" + Name(level);
	// a save game: its MAP line
	if (level.size() > 4 && StrCICompare(std::string_view(level).substr(level.size() - 4), ".sav") == 0) {
		std::string path = level;
		if (path.find_first_of("\\/") == std::string::npos)
			path = "Save_Games\\" + path;
		if (!FileExists(path.c_str()))
			return {};
		char* text = nullptr;
		int size = 0;
		LoadFile(path.c_str(), &text, &size);
		const std::string_view all(text ? text : "", text ? size : 0);
		std::string map;
		if (const size_t m = all.find("MAP \""); m != std::string_view::npos)
			if (const size_t end = all.find('"', m + 5); end != std::string_view::npos)
				map = std::string(all.substr(m + 5, end - m - 5));
		free(text);
		if (MapFolder::IsMapPath(map))
			return "Maps\\" + Name(map);
	}
	return {};
}

std::string HashOf(const std::vector<File>& files)
{
	std::vector<const File*> sorted;
	for (const File& f : files)
		sorted.push_back(&f);
	std::sort(sorted.begin(), sorted.end(), [](const File* a, const File* b) { return a->name < b->name; });
	uint64_t h = 1469598103934665603ull;
	for (const File* f : sorted) {
		h = Fnv(h, f->name.data(), f->name.size() + 1);
		const uint64_t n = f->data.size();
		h = Fnv(h, &n, sizeof(n));
		h = Fnv(h, f->data.data(), f->data.size());
	}
	char buf[24];
	snprintf(buf, sizeof(buf), "%016llx", (unsigned long long)h);
	return buf;
}

bool Read(const std::string& gamePath, Package& out)
{
	const fs::path folder = MapFolder::Resolve(gamePath);
	if (folder.empty() || !MapFolder::IsFresh(folder))
		return false;
	out = Package();
	out.gamePath = "Maps\\" + Name(gamePath);
	out.title = PathToUtf8(folder.filename().stem());
	for (size_t i = 0; i < std::size(FILES); i++) {
		File f;
		f.name = FILES[i];
		if (!ReadAll(folder / PathFromUtf8(f.name), f.data)) {
			if (i < NEEDED)
				return false;
			continue;
		}
		out.files.push_back(std::move(f));
	}
	out.hash = HashOf(out.files);
	return out.bytes() <= MAX_BYTES;
}

std::string LocalHash(const std::string& gamePath)
{
	const fs::path folder = MapFolder::Resolve(gamePath);
	if (folder.empty() || !MapFolder::IsFresh(folder))
		return {};
	// (the files' sizes and times: read and hashed again only when they changed)
	std::string stamp = PathToUtf8(folder);
	std::error_code ec;
	for (const char* name : FILES) {
		const fs::path p = folder / PathFromUtf8(name);
		const auto size = fs::file_size(p, ec);
		const auto time = fs::last_write_time(p, ec).time_since_epoch().count();
		stamp += "|" + std::to_string(ec ? 0 : size) + ":" + std::to_string(ec ? 0 : (long long)time); // (libc++: a 128-bit count)
		ec.clear();
	}
	{
		std::lock_guard<std::mutex> lock(g_hashMutex);
		if (auto it = g_hashes.find(gamePath); it != g_hashes.end() && it->second.first == stamp)
			return it->second.second;
	}
	Package p;
	const std::string hash = Read(gamePath, p) ? p.hash : std::string();
	std::lock_guard<std::mutex> lock(g_hashMutex);
	g_hashes[gamePath] = { stamp, hash };
	return hash;
}

fs::path Cached(const std::string& hash)
{
	if (hash.size() != 16 || hash.find_first_not_of("0123456789abcdef") != std::string::npos)
		return {};
	std::error_code ec;
	for (const auto& entry : fs::directory_iterator(Root() / hash, ec)) {
		if (!entry.is_directory(ec) || !MapFolder::IsMapPath(PathToUtf8(entry.path().filename())))
			continue;
		std::string stored;
		if (ReadAll(entry.path() / "build" / "received.hash", stored) && stored.substr(0, 16) == hash)
			return entry.path();
	}
	return {};
}

bool Have(const std::string& gamePath, const std::string& hash)
{
	if (hash.empty())
		return true;
	return LocalHash(gamePath) == hash || !Cached(hash).empty();
}

bool Use(const std::string& gamePath, const std::string& hash)
{
	MapFolder::SetStandIn(gamePath, {});
	{
		std::lock_guard<std::mutex> lock(g_useMutex);
		g_used.erase(gamePath);
	}
	if (hash.empty() || LocalHash(gamePath) == hash)
		return true;
	const fs::path copy = Cached(hash);
	if (copy.empty())
		return false;
	MapFolder::SetStandIn(gamePath, copy);
	std::lock_guard<std::mutex> lock(g_useMutex);
	g_used[gamePath] = hash;
	printf("Map: the host's copy of %s for this game (%s)\n", gamePath.c_str(), PathToUtf8(copy).c_str());
	return true;
}

void StopUsing()
{
	MapFolder::ClearStandIns();
	std::lock_guard<std::mutex> lock(g_useMutex);
	g_used.clear();
}

std::string UsedHash(const std::string& gamePath)
{
	std::lock_guard<std::mutex> lock(g_useMutex);
	auto it = g_used.find(gamePath);
	return it == g_used.end() ? std::string() : it->second;
}

bool WriteInUse(const fs::path& recording)
{
	std::string text;
	{
		std::lock_guard<std::mutex> lock(g_useMutex);
		for (const auto& [gamePath, hash] : g_used)
			text += hash + " " + gamePath + "\n";
	}
	return text.empty() || WriteFileWhole(recording / "netmaps.txt", text.data(), text.size());
}

void UseRecorded(const fs::path& recording)
{
	std::string text;
	if (!ReadAll(recording / "netmaps.txt", text))
		return;
	size_t at = 0;
	while (at < text.size()) {
		size_t end = text.find('\n', at);
		if (end == std::string::npos)
			end = text.size();
		const std::string line = text.substr(at, end - at);
		at = end + 1;
		const size_t space = line.find(' ');
		if (space == std::string::npos)
			continue;
		const std::string hash = line.substr(0, space), gamePath = line.substr(space + 1);
		if (!Use(gamePath, hash))
			printf("REPLAY: the host's map %s (%s) the recording played on isn't here any more; this computer's own instead\n", gamePath.c_str(), hash.c_str());
	}
}

bool AllowedName(const std::string& name)
{
	return std::any_of(std::begin(FILES), std::end(FILES), [&](const char* f) { return name == f; });
}

fs::path Store(const Package& package, std::string& error)
{
	const std::string name = Name(package.gamePath);
	if (!MapFolder::IsMapPath(name) || !SafeName(name)) {
		error = "the host's map has a name that can't be a folder here";
		return {};
	}
	if (HashOf(package.files) != package.hash) {
		error = "the map that came isn't the one the host offered (its files differ)";
		return {};
	}
	size_t needed = 0;
	for (const File& f : package.files) {
		if (!AllowedName(f.name)) {
			error = "the host's map has a file a map doesn't (" + f.name + ")";
			return {};
		}
		for (size_t i = 0; i < NEEDED; i++)
			needed += f.name == FILES[i];
	}
	if (needed < NEEDED) {
		error = "the host's map lacks its compiled files";
		return {};
	}
	std::error_code ec;
	const fs::path dir = Root() / package.hash;
	const fs::path part = Root() / (package.hash + ".part");
	fs::remove_all(part, ec);
	const fs::path folder = part / PathFromUtf8(name);
	for (const File& f : package.files)
		if (!WriteAll(folder / PathFromUtf8(f.name), f.data)) {
			error = "can't write " + PathToUtf8(folder / PathFromUtf8(f.name));
			fs::remove_all(part, ec);
			return {};
		}
	if (!WriteAll(folder / "build" / "received.hash", package.hash + "\n")) {
		error = "can't write to " + PathToUtf8(folder);
		fs::remove_all(part, ec);
		return {};
	}
	fs::remove_all(dir, ec);
	fs::rename(part, dir, ec);
	if (ec) {
		error = "can't move the map into " + PathToUtf8(dir) + ": " + ec.message();
		fs::remove_all(part, ec);
		return {};
	}
	// the cache keeps the last 16 maps received
	std::vector<std::pair<fs::file_time_type, fs::path>> kept;
	for (const auto& entry : fs::directory_iterator(Root(), ec))
		if (entry.is_directory(ec) && entry.path() != dir)
			kept.emplace_back(fs::last_write_time(entry.path(), ec), entry.path());
	std::sort(kept.begin(), kept.end());
	for (size_t i = 0; i + 15 < kept.size(); i++)
		fs::remove_all(kept[i].second, ec);
	printf("Map: the host's %s received (%llu kB, %s) into %s\n", package.title.c_str(), (unsigned long long)(package.bytes() / 1024), package.hash.c_str(), PathToUtf8(dir).c_str());
	return dir / PathFromUtf8(name);
}

std::string OfferPacket(const std::string& gamePath, const std::string& title, const std::string& hash, uint64_t bytes)
{
	std::string s(1, (char)NETCLIMSG_MAP_OFFER);
	PutZ(s, gamePath);
	PutZ(s, title);
	PutZ(s, hash);
	PutU64(s, bytes);
	return s;
}

std::string StatePacket(uint8_t state, const std::string& hash)
{
	std::string s(1, (char)NETSRVMSG_MAP_STATE);
	s.push_back((char)state);
	PutZ(s, hash);
	return s;
}

bool Sender::done() const
{
	return !package || file >= package->files.size();
}

uint64_t Sender::pump(NetLink* link, uint64_t budget)
{
	uint64_t sent = 0;
	while (!done() && sent < budget) {
		const File& f = package->files[file];
		const uint64_t n = std::min<uint64_t>(PART, f.data.size() - offset);
		std::string s(1, (char)NETCLIMSG_MAP_FILE);
		PutZ(s, package->hash);
		PutU16(s, (uint16_t)file);
		PutU16(s, (uint16_t)package->files.size());
		PutZ(s, f.name);
		PutU64(s, f.data.size());
		PutU64(s, offset);
		s.append(f.data, (size_t)offset, (size_t)n);
		link->send(NetPacket(std::move(s)));
		sent += n + 64;
		offset += n;
		if (offset >= f.data.size()) {
			file++;
			offset = 0;
		}
	}
	return sent;
}

void Receiver::begin(const std::string& gamePath_, const std::string& title_, const std::string& hash_, uint64_t bytes)
{
	*this = Receiver();
	gamePath = gamePath_;
	title = title_;
	hash = hash_;
	expected = bytes;
}

bool Receiver::add(const std::string& body)
{
	Reader r{ body };
	const std::string h = r.z();
	if (r.bad || h != hash || hash.empty() || complete || !error.empty())
		return false;
	const uint16_t index = r.num<uint16_t>(), count = r.num<uint16_t>();
	const std::string name = r.z();
	const uint64_t size = r.num<uint64_t>(), offset = r.num<uint64_t>();
	if (r.bad || count == 0 || count > MAX_FILES || index >= count || (fileCount && count != fileCount) || !AllowedName(name)
		|| size > MAX_BYTES || received + (body.size() - r.at) > MAX_BYTES) {
		error = "the host sent a map this computer can't take";
		return true;
	}
	fileCount = count;
	File& f = files[index];
	if (f.name.empty()) {
		f.name = name;
		fileSizes[index] = size;
	}
	const size_t n = body.size() - r.at;
	if (f.name != name || fileSizes[index] != size || offset != f.data.size() || offset + n > size) {
		error = "the host's map came in parts that don't fit";
		return true;
	}
	f.data.append(body, r.at, n);
	received += n;
	if (files.size() == fileCount)
		complete = std::all_of(files.begin(), files.end(), [this](const auto& kv) { return kv.second.data.size() == fileSizes[kv.first]; });
	return true;
}

Package Receiver::take()
{
	Package p;
	p.gamePath = gamePath;
	p.title = title;
	p.hash = hash;
	for (auto& [i, f] : files)
		p.files.push_back(std::move(f));
	files.clear();
	return p;
}
}
