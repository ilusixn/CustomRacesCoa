// Not in the 3.3.5a binary (CoA). /retailPrefetch reads RetailPrefetch.txt (one retail\<id>.m2/.wmo/.blp per line)
// through the Retail source so the models, their skins, animations and textures, and every WMO group are decoded into
// Data\Retail\Cache once, in a background thread. The game starts it automatically on the first run after the list
// changes; Data\Retail\RetailPrefetch.done remembers the list hash. Progress: Logs\RetailPrefetch.log.
#if defined(WOWDECOMP_RETAIL_ASSETS)
#include "Engine/Source/ConsoleBase/ConsoleCommand.h"
#include "Engine/Source/ConsoleBase/IConsole.h"
#include "Engine/Source/Retail/CascSource.h"
#include "Engine/Source/BlizzardCore/Source/System/Log/Log.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <set>
#include <string>
#include <thread>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

namespace {
constexpr char ListFile[] = "RetailPrefetch.txt";
constexpr char DoneFile[] = "Data/Retail/RetailPrefetch.done";
constexpr char LogFile[] = "Logs/RetailPrefetch.log";

// The launcher does not always start the exe with the game folder as the working directory.
std::string GameFile(const char* name) {
#ifdef _WIN32
    char exe[MAX_PATH];
    const DWORD length = GetModuleFileNameA(nullptr, exe, sizeof(exe));
    if (length && length < sizeof(exe))
        return (std::filesystem::path(exe).parent_path() / name).string();
#endif
    return name;
}

bool WantedAnimation(const std::string& dependency) {
    const auto dash = dependency.find_last_of('-');
    if (dash == std::string::npos || dash < 4) return false;
    const unsigned id = static_cast<unsigned>(std::atoi(dependency.c_str() + dash - 4));
    const unsigned variation = static_cast<unsigned>(std::atoi(dependency.c_str() + dash + 1));
    return variation == 0 && (id <= 50 || id == 91 || (id >= 157 && id <= 160));
}

std::string Extension(const std::string& name) {
    const auto dot = name.find_last_of('.');
    return dot == std::string::npos ? std::string() : name.substr(dot);
}

// Names inside a prepared model/WMO are "retail\<id>.m2/.wmo/.blp" (or with a slash). Pick them up from the bytes
// too: a model's textures and a WMO's doodads are not all in CascSource's dependency table.
void ScanNames(const std::vector<uint8_t>& bytes, const std::function<void(const std::string&)>& add) {
    if (bytes.empty()) return;
    const std::string text(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    for (size_t at = 0; (at = text.find("retail", at)) != std::string::npos;)
    {
        size_t p = at + 6;
        if (p >= text.size() || (text[p] != '\\' && text[p] != '/')) { at += 6; continue; }
        size_t end = ++p;
        while (end < text.size() && text[end] != '\0' && text[end] != '"' && text[end] != '\r' && text[end] != '\n')
            ++end;
        std::string name = text.substr(at, end - at);
        std::replace(name.begin(), name.end(), '\\', '/');
        const std::string ext = Extension(name);
        if (ext == ".m2" || ext == ".wmo" || ext == ".blp" || ext == ".anim")
            add(name);
        at = end;
    }
}

uint64_t ListHash(std::ifstream& list) {
    uint64_t hash = 14695981039346656037ull;
    for (std::string line; std::getline(list, line);) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        for (unsigned char c : line) { hash ^= c; hash *= 1099511628211ull; }
        hash ^= '\n'; hash *= 1099511628211ull;
    }
    return hash;
}

bool ReadList(std::vector<std::string>& names, uint64_t& hash) {
    std::ifstream list(GameFile(ListFile));
    if (!list) return false;
    hash = ListHash(list);
    list.clear();
    list.seekg(0);
    for (std::string line; std::getline(list, line);) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (!line.empty() && line[0] != '#') names.push_back(line);
    }
    return !names.empty();
}

bool Wanted() {
    std::vector<std::string> names;
    uint64_t hash = 0;
    if (!ReadList(names, hash)) return false;
    std::ifstream done(GameFile(DoneFile));
    std::string line;
    if (!std::getline(done, line)) return true;
    if (line != "hash=" + std::to_string(hash)) return true;
    // A run with misses retries after six hours; a clean run waits for a new list.
    std::string failed;
    if (!std::getline(done, failed)) return true;
    if (failed == "failed=0") return false;
    std::error_code ec;
    const auto when = std::filesystem::last_write_time(GameFile(DoneFile), ec);
    return ec || std::filesystem::file_time_type::clock::now() - when >= std::chrono::hours(6);
}

void Run() {
    std::vector<std::string> names;
    uint64_t hash = 0;
    if (!ReadList(names, hash)) return;
    Blizzard::Log::Printf(1, GameFile(LogFile).c_str(), "start: %zu entries\n", names.size());
    const auto start = std::chrono::steady_clock::now();
    std::deque<std::string> queue;
    std::set<std::string> queued;
    auto add = [&](const std::string& raw) {
        std::string name = raw;
        std::replace(name.begin(), name.end(), '\\', '/');
        if (name.size() > 7 && name.compare(0, 7, "retail/") == 0 && queued.insert(name).second)
            queue.push_back(name);
    };
    for (const auto& name : names) add(name);
    size_t failed = 0, files = 0;
    while (!queue.empty()) {
        const std::string name = queue.front();
        queue.pop_front();
        auto& source = Retail::SourceForPath(name.c_str());
        std::vector<uint8_t> bytes;
        std::string error;
        const auto before = source.Stats().acquired;
        if (!source.Read(name.c_str(), bytes, error)) {
            ++failed;
            Blizzard::Log::Printf(1, GameFile(LogFile).c_str(), "%s: %s\n", name.c_str(), error.c_str());
            continue;
        }
        ++files;
        const std::string ext = Extension(name);
        if (ext == ".m2" || ext == ".wmo") {
            for (const auto& dependency : source.Dependencies(name.c_str())) {
                const std::string depExt = Extension(dependency);
                // Read(.m2) already fetched the skeleton and every skin; only models, textures and the listed
                // animations are left to queue (a synthetic .skin name only resolves while the model is open).
                if (depExt == ".blp" || depExt == ".m2" || depExt == ".wmo"
                    || (depExt == ".anim" && WantedAnimation(dependency)))
                    add(dependency);
            }
            ScanNames(bytes, add);
            if (ext == ".m2")
                source.ReleaseModel(name.c_str());
        }
        // Leave the CDN and the source lock to the renderer between downloads.
        if (source.Stats().acquired != before)
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (files % 25 == 0) {
            const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
            Blizzard::Log::Printf(1, GameFile(LogFile).c_str(), "%zu files, %zu failed, %zu pending, %.0f s\n",
                files, failed, queue.size(), elapsed);
        }
    }
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(GameFile(DoneFile)).parent_path(), ec);
    if (FILE* marker = std::fopen(GameFile(DoneFile).c_str(), "w")) {
        std::fprintf(marker, "hash=%llu\nfailed=%zu\n", static_cast<unsigned long long>(hash), failed);
        std::fclose(marker);
    }
    Blizzard::Log::Printf(1, GameFile(LogFile).c_str(), "done: %zu files, %zu failed\n", files, failed);
}

bool Start() {
    static std::atomic<bool> running{false};
    if (running.exchange(true)) return false;
    std::thread([] { Run(); running = false; }).detach();
    return true;
}

int32_t PrefetchCommand(const char*, const char*) {
    if (!Start()) {
        ConsoleWrite("retailPrefetch is already running (Logs/RetailPrefetch.log)", ERROR_COLOR);
        return 1;
    }
    ConsoleWrite("retailPrefetch started in the background: progress in Logs/RetailPrefetch.log", DEFAULT_COLOR);
    return 1;
}
}

void RetailPrefetchRegister() {
    static bool registered = false;
    if (registered) return;
    registered = true;
    ConsoleCommandRegister("retailPrefetch", PrefetchCommand, CATEGORY_GAME,
        "Downloads and caches every retail model listed in RetailPrefetch.txt (progress in Logs/RetailPrefetch.log)");
    // Automatic first run: the list exists and this exact list has not been finished yet.
    if (Wanted())
        Start();
}
#else
void RetailPrefetchRegister() {}
#endif
