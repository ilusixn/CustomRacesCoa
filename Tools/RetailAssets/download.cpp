#include "Engine/Source/Retail/Appearance.h"
#include "Engine/Source/Retail/CascSource.h"
#include "Engine/Source/Retail/RetailModel.h"
#include <algorithm>
#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

namespace app = Retail::Db2::appearance;
namespace {
#ifdef _WIN32
struct WorkerLock {
    HANDLE handle = nullptr;
    bool owned = false;
    WorkerLock(const char* source, const char* config) {
        uint64_t hash = 14695981039346656037ull;
        auto identity = std::string(source) + ":" + std::filesystem::weakly_canonical(config).string();
        for (unsigned char c : identity) {
            if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
            hash ^= c; hash *= 1099511628211ull;
        }
        handle = CreateMutexA(nullptr, FALSE, ("Local\\WowCdnWorker-" + std::to_string(hash)).c_str());
        if (!handle) throw std::runtime_error("Cannot create CDN worker lock");
        const auto status = WaitForSingleObject(handle, 0);
        if (status == WAIT_FAILED) { CloseHandle(handle); handle = nullptr; throw std::runtime_error("Cannot lock CDN worker"); }
        owned = status == WAIT_OBJECT_0 || status == WAIT_ABANDONED;
    }
    ~WorkerLock() { if (owned) ReleaseMutex(handle); if (handle) CloseHandle(handle); }
};
#endif
uint32_t Id(const char* text) {
    uint32_t value = 0;
    auto parsed = std::from_chars(text, text + std::strlen(text), value);
    if (!value || parsed.ec != std::errc() || *parsed.ptr) throw std::runtime_error("Invalid race ID");
    return value;
}
std::string Extension(const std::string& name) {
    const auto dot = name.find_last_of('.');
    return dot == std::string::npos ? std::string() : name.substr(dot);
}
bool WantedAnimation(const std::string& dependency) {
    const auto dash = dependency.find_last_of('-');
    if (dash == std::string::npos || dash < 4) return false;
    const unsigned id = static_cast<unsigned>(std::atoi(dependency.c_str() + dash - 4));
    const unsigned variation = static_cast<unsigned>(std::atoi(dependency.c_str() + dash + 1));
    return variation == 0 && (id <= 50 || id == 91 || (id >= 157 && id <= 160));
}
void ScanNames(const std::vector<uint8_t>& bytes, const std::function<void(const std::string&)>& add) {
    if (bytes.empty()) return;
    const std::string text(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    for (size_t at = 0; (at = text.find("retail", at)) != std::string::npos;) {
        size_t p = at + 6;
        if (p >= text.size() || (text[p] != '\\' && text[p] != '/')) { at += 6; continue; }
        size_t end = ++p;
        while (end < text.size() && text[end] != '\0' && text[end] != '"' && text[end] != '\r' && text[end] != '\n') ++end;
        std::string name = text.substr(at, end - at);
        std::replace(name.begin(), name.end(), '\\', '/');
        const std::string ext = Extension(name);
        if (ext == ".m2" || ext == ".wmo" || ext == ".blp" || ext == ".anim") add(name);
        at = end;
    }
}
}
int main(int argc, char** argv) {
    if (argc < 4 || (std::string(argv[1]) != "retail" && std::string(argv[1]) != "forever")) {
        std::fprintf(stderr, "Usage: CdnAssetDownload <retail|forever> <config.ini> <source-race-ID> [source-race-ID ...]\n"
                             "       CdnAssetDownload <retail|forever> <config.ini> --list <RetailPrefetch.txt>\n");
        return 2;
    }
    try {
#ifdef _WIN32
        WorkerLock worker(argv[1], argv[2]);
        if (!worker.owned) { std::printf("%s: downloader already running for this config.\n", argv[1]); return 0; }
#endif
        const bool forever = std::string(argv[1]) == "forever";
        Retail::SourceScope scope(forever ? Retail::SourceKind::Forever : Retail::SourceKind::Retail);
        _putenv_s(forever ? "WOW_FOREVER_CONFIG" : "WOW_RETAIL_CONFIG", argv[2]);
        // Each invocation owns one source and process. No Retail worker settings are modified.
        auto& source = Retail::Source();
        if (!app::Status().loaded) throw std::runtime_error(app::Status().error);
        if (argc >= 5 && std::string(argv[3]) == "--list") {
            std::ifstream list(argv[4]);
            if (!list) throw std::runtime_error("Cannot read the prefetch list");
            std::deque<std::string> names;
            std::set<std::string> queued;
            auto add = [&](const std::string& raw) {
                std::string name = raw;
                std::replace(name.begin(), name.end(), '\\', '/');
                if (name.size() > 7 && name.compare(0, 7, "retail/") == 0 && queued.insert(name).second)
                    names.push_back(name);
            };
            for (std::string line; std::getline(list, line);) {
                while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
                if (!line.empty() && line[0] != '#') add(line);
            }
            unsigned done = 0, failed = 0;
            while (!names.empty()) {
                const std::string name = names.front();
                names.pop_front();
                std::vector<uint8_t> bytes;
                std::string error;
                if (!source.Read(name.c_str(), bytes, error)) {
                    ++failed;
                    std::fprintf(stderr, "%s: %s\n", name.c_str(), error.c_str());
                    continue;
                }
                ++done;
                const std::string ext = Extension(name);
                if (ext == ".m2" || ext == ".wmo") {
                    for (const auto& dependency : source.Dependencies(name.c_str())) {
                        const std::string depExt = Extension(dependency);
                        if (depExt == ".blp" || depExt == ".m2" || depExt == ".wmo"
                            || (depExt == ".anim" && WantedAnimation(dependency)))
                            add(dependency);
                    }
                    ScanNames(bytes, add);
                    if (ext == ".m2") source.ReleaseModel(name.c_str());
                }
                if (!(done % 25) || names.empty()) {
                    const auto stats = source.Stats();
                    std::printf("%s list: %u files ready, %zu pending; %llu reused, %llu acquired, %u failed\n", argv[1],
                        done, names.size(), static_cast<unsigned long long>(stats.reused),
                        static_cast<unsigned long long>(stats.acquired), failed);
                    std::fflush(stdout);
                }
            }
            std::printf("%s list: %s; %u files ready, %u failed.\n", argv[1], failed ? "incomplete" : "complete", done, failed);
            return failed ? 1 : 0;
        }
        std::deque<std::pair<uint32_t, std::string>> queue;
        std::set<std::pair<uint32_t, std::string>> queued;
        auto add = [&](uint32_t id, const char* type) {
            if (id && queued.emplace(id, type).second) queue.emplace_back(id, type);
        };
        for (int i = 3; i < argc; ++i) for (uint32_t sex = 0; sex < 2; ++sex) for (uint32_t form = 0; form <= app::FormDreadnaught; ++form) {
            app::CharacterAssets roots;
            std::string error;
            if (!app::CollectCharacterAssets(Id(argv[i]), sex, roots, error, form)) {
                if (form) continue; // not every race has a model for every form
                throw std::runtime_error(error);
            }
            for (auto id : roots.models) add(id, ".m2");
            for (auto id : roots.textures) add(id, ".blp");
            for (auto id : roots.skeletons) add(id, ".skel");
        }
        unsigned done = 0, failed = 0;
        while (!queue.empty()) {
            const auto asset = queue.front(); queue.pop_front();
            const std::string path = Retail::FileName(asset.first, asset.second.c_str());
            std::vector<uint8_t> bytes;
            std::string error;
            if (!source.Inspect(path.c_str(), bytes, error)) {
                ++failed;
                std::fprintf(stderr, "%s: %s\n", path.c_str(), error.c_str());
                continue; // Other completed files remain durable; restart retries only misses.
            }
            if (asset.second == ".m2") {
                Retail::ModelFiles graph;
                if (!Retail::InspectModel(bytes, graph, error)) {
                    ++failed;
                    std::fprintf(stderr, "%s: cannot inspect dependencies: %s\n", path.c_str(), error.c_str());
                    continue;
                }
                add(graph.skeleton, ".skel");
                for (auto id : graph.skins) add(id, ".skin");
                for (auto id : graph.textures) add(id, ".blp");
                for (const auto& animation : graph.animations) add(animation.fileId, ".anim");
            } else if (asset.second == ".skel") {
                // SKPD parent and AFID dependencies. Use bounded chunk reads, never client conversion.
                auto word = [&](size_t at) { uint32_t value; std::memcpy(&value, bytes.data() + at, 4); return value; };
                for (size_t p = 0; p < bytes.size();) {
                    if (bytes.size() - p < 8 || word(p + 4) > bytes.size() - p - 8) { ++failed; break; }
                    const uint32_t tag = word(p), size = word(p + 4); p += 8;
                    if (tag == 0x44504b53 && size >= 12) add(word(p + 8), ".skel"); // SKPD
                    if (tag == 0x44494641) { // AFID (u16 animation, u16 variation, u32 FDID)
                        if (size % 8) { ++failed; break; }
                        for (size_t row = p; row < p + size; row += 8) add(word(row + 4), ".anim");
                    }
                    p += size;
                }
            }
            ++done;
            if (!(done % 25) || queue.empty()) {
                const auto stats = source.Stats();
                std::printf("%s: %u files ready, %zu pending; %llu reused, %llu acquired, %u failed\n", argv[1], done, queue.size(),
                    static_cast<unsigned long long>(stats.reused), static_cast<unsigned long long>(stats.acquired), failed);
                std::fflush(stdout);
            }
        }
        const auto stats = source.Stats();
        std::printf("%s: %s; %u files ready; %llu reused, %llu acquired, %u failed.\n", argv[1], failed ? "incomplete" : "complete", done,
            static_cast<unsigned long long>(stats.reused), static_cast<unsigned long long>(stats.acquired), failed);
        return failed ? 1 : 0;
    } catch (const std::exception& error) { std::fprintf(stderr, "%s\n", error.what()); return 1; }
}
