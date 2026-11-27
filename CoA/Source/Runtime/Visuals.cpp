#include "CoA/Source/Runtime/Visuals.h"
#include "CoA/Source/Runtime/Log.h"
#include "CoA/Source/Runtime/Lumenveil.h"
#include "CoA/Source/Runtime/LuxVelum.h"
#include "Engine/Source/ConsoleBase/ConsoleVar.h"
#include <windows.h>
#include <shellapi.h>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <string>

namespace {
    // Lumenveil is the standard; 0 and 2 stay available through Visuals.txt or -visuals.
    constexpr unsigned kDefault = CoA::Visuals::Lumenveil;

    std::wstring ExeDir() {
        wchar_t path[MAX_PATH];
        DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
        std::wstring dir(path, n);
        size_t slash = dir.find_last_of(L"\\/");
        return slash == std::wstring::npos ? std::wstring(L".") : dir.substr(0, slash);
    }

    // LuxVelum's fogdata.bin is format version 4; Lumenveil's engine reads version 3 and says "invalid" otherwise.
    // Keep LuxVelum's file aside so the chosen mod finds (or does not find) its own data.
    bool LuxFogData(const std::wstring& path) {
        FILE* file = nullptr;

        if (_wfopen_s(&file, path.c_str(), L"rb") || !file) {
            return false;
        }

        char head[8] = {};
        size_t read = fread(head, 1, sizeof(head), file);
        fclose(file);
        unsigned version = 0;

        if (read == sizeof(head)) {
            memcpy(&version, head + 4, sizeof(version));
        }

        return memcmp(head, "VFD1", 4) == 0 && version == 4;
    }

    // Lumenveil's engine reads fogdata.bin format version 3, LuxVelum's is version 4: keep LuxVelum's file aside so
    // the chosen mod finds its own data (or none, and Lumenveil derives its layers).
    void SwapFogData(unsigned choice) {
        const std::wstring dir = ExeDir();
        const std::wstring active = dir + L"\\fogdata.bin";
        const std::wstring kept = dir + L"\\fogdata.luxvelum.bin";

        if (choice == CoA::Visuals::LuxVelum) {
            if (!LuxFogData(active) && LuxFogData(kept) && !CopyFileW(kept.c_str(), active.c_str(), FALSE)) {
                CoA::Log::Printf("Visuals: LuxVelum's fogdata.bin could not be put back");
            }

            return;
        }

        if (LuxFogData(active) && MoveFileExW(active.c_str(), kept.c_str(), MOVEFILE_REPLACE_EXISTING)) {
            CoA::Log::Printf("Visuals: LuxVelum's fogdata.bin kept as fogdata.luxvelum.bin");
        }
    }

    // Lumenveil64.dll and LuxVelum64.dll read their own ini once, when they load; neither host checks it. The chosen
    // pack's switch must therefore be in the file before Load(). WritePrivateProfileStringW edits just that line and
    // leaves the file's comments and encoding alone.
    void SetIniEnable(const wchar_t* file, const wchar_t* section, bool enable) {
        const std::wstring path = ExeDir() + L"\\" + file;
        WritePrivateProfileStringW(section, L"Enable", enable ? L"1" : L"0", path.c_str());
    }

    void PrepareIniSwitches(unsigned choice) {
        if (choice == CoA::Visuals::Lumenveil) {
            SetIniEnable(L"CoAVolFog.ini", L"CoAVolFog", true);
            SetIniEnable(L"LuxVelum.ini", L"LuxVelum", false);
        } else if (choice == CoA::Visuals::LuxVelum) {
            SetIniEnable(L"CoAVolFog.ini", L"CoAVolFog", false);
            SetIniEnable(L"LuxVelum.ini", L"LuxVelum", true);
        }
    }

    // WaystoneHD's "Azeroth Remastered (pack settings)" button resets these masters to their code default 0 and saves
    // that to Config.wtf. Lumenveil's own look has all eight on. The cvars exist in Azeroth Remastered (its Lumen
    // layer) and are absent in the D3D9 packs, so this only acts where it is meaningful.
    void RestoreLumenveilMasters() {
        static const char* const masters[] = {
            "hdLvFog", "hdLvLamps", "hdLvHalos", "hdLvSpells",
            "hdLvShafts", "hdLvMemory", "hdLvTerrain", "hdLvLantern",
        };

        for (const char* name : masters) {
            CVar* var = CVar::LookupRegistered(name);

            if (var && var->m_intValue == 0) {
                var->Set(1, true, false, false, true);
                CoA::Log::Printf("Visuals: Lumenveil restored %s=1", name);
            }
        }
    }

    bool Parse(unsigned& out, const wchar_t* text) {
        if (!text || !*text) {
            return false;
        }

        wchar_t* end = nullptr;
        unsigned long value = wcstoul(text, &end, 10);

        if (!end || *end || value > CoA::Visuals::AzerothRemastered) {
            return false;
        }

        out = static_cast<unsigned>(value);
        return true;
    }

    // -visuals <n>, -visuals=<n>, or the old -noluxvelum (stock).
    bool FromCommandLine(unsigned& out) {
        int argc = 0;
        LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);

        if (!argv) {
            return false;
        }

        bool found = false;

        for (int i = 1; i < argc && !found; ++i) {
            const wchar_t* arg = argv[i];

            if (*arg != L'-' && *arg != L'/') {
                continue;
            }

            ++arg;

            if (*arg == L'-') {
                ++arg;
            }

            if (_wcsicmp(arg, L"noluxvelum") == 0) {
                out = CoA::Visuals::Stock;
                found = true;
                continue;
            }

            if (_wcsnicmp(arg, L"visuals", 7) != 0) {
                continue;
            }

            if (arg[7] == L'=') {
                found = Parse(out, arg + 8);
            } else if (!arg[7] && i + 1 < argc) {
                found = Parse(out, argv[i + 1]);
            }
        }

        LocalFree(argv);
        return found;
    }

    bool FromFile(unsigned& out) {
        const std::wstring path = ExeDir() + L"\\Visuals.txt";
        FILE* file = nullptr;

        if (_wfopen_s(&file, path.c_str(), L"rb") || !file) {
            return false;
        }

        char text[512] = {};
        size_t read = fread(text, 1, sizeof(text) - 1, file);
        fclose(file);

        if (!read) {
            return false;
        }

        wchar_t wide[512] = {};
        int length = MultiByteToWideChar(CP_ACP, 0, text, static_cast<int>(read), wide, 511);

        if (length <= 0) {
            return false;
        }

        wide[length] = 0;
        const std::wstring content(wide);
        size_t start = 0;

        while (start <= content.size()) {
            size_t end = content.find(L'\n', start);
            std::wstring line = content.substr(start, end == std::wstring::npos ? std::wstring::npos : end - start);
            const size_t first = line.find_first_not_of(L" \t\r");

            if (first != std::wstring::npos && line[first] != L';' && line[first] != L'#') {
                std::wstring value = line.substr(first);
                const size_t last = value.find_last_not_of(L" \t\r");

                if (last != std::wstring::npos) {
                    value.erase(last + 1);
                    return Parse(out, value.c_str());
                }
            }

            if (end == std::wstring::npos) {
                break;
            }

            start = end + 1;
        }

        return false;
    }
}

unsigned CoA::Visuals::Pending() {
    unsigned choice = 0;

    if (FromCommandLine(choice) || FromFile(choice)) {
        return choice;
    }

    return kDefault;
}

unsigned CoA::Visuals::Current() {
    // HD passes ask every frame: parse once.
    static const unsigned s_started = Pending();
    return s_started;
}

bool CoA::Visuals::Set(unsigned choice) {
    if (choice > AzerothRemastered) {
        return false;
    }

    const std::wstring path = ExeDir() + L"\\Visuals.txt";
    FILE* file = nullptr;

    if (_wfopen_s(&file, path.c_str(), L"wb") || !file) {
        return false;
    }

    fprintf(file, "%u\n", choice);
    fclose(file);

    // Choosing Lumenveil in the options while Azeroth Remastered is running: its Lumen layer cvars exist there, so
    // put Lumenveil's own values back now and save them for the next start.
    if (choice == Lumenveil) {
        RestoreLumenveilMasters();
    }

    return true;
}

void CoA::Visuals::ApplyPackDefaults() {
    if (Current() != Lumenveil) {
        return;
    }

    // A start that was already on Lumenveil (no dropdown change) still repairs values another pack's add-on saved.
    RestoreLumenveilMasters();
}

void CoA::Visuals::Start() {
    unsigned const choice = Current();
    SwapFogData(choice);
    PrepareIniSwitches(choice);

    switch (choice) {
        case Lumenveil:
            CoA::Lumenveil::Load();
            return;
        case LuxVelum:
            CoA::LuxVelum::Load();
            return;
        case AzerothRemastered:
            CoA::Log::Printf("Visuals: Azeroth Remastered (Vulkan)");
            return;
        default:
            CoA::Log::Printf("Visuals: stock (graphics mods off)");
            return;
    }
}



