// SPDX-License-Identifier: GPL-3.0-or-later
#include "WoW/Source/WorldClient/HD/HdShaderSwap.h"

#include <windows.h>
#include <unknwn.h>

#include <cstdio>
#include <cstring>
#include <set>
#include <string>

#include "Engine/Source/Gx/CGxDevice/CGxShader.h"
#include "WoW/Source/WorldClient/HD/HdGxShader.h"

namespace {
    std::set<std::string> s_pending;  // names already written this run
}

bool HD::ShaderUsable(const uint8_t* code, size_t size, const char* name) {
    if (!code || !size) return false;
    if (HD::ShaderKnown(code, size)) return true;
    if (!name || !s_pending.insert(name).second) return false;
    CreateDirectoryA("Vulkan", nullptr);
    CreateDirectoryA("Vulkan\\hd-blobs", nullptr);
    char path[MAX_PATH];
    std::snprintf(path, sizeof path, "Vulkan\\hd-blobs\\%s.bin", name);
    if (FILE* file = std::fopen(path, "wb")) {
        std::fwrite(code, 1, size, file);
        std::fclose(file);
    }
    return false;
}

void HD::ShaderSetCode(CGxShader* shader, const uint8_t* code, uint32_t size) {
    // Vulkan: the translator's record, owned by the device. D3D9: our own object, made once, never bound yet.
    if (shader->m_apiSpecific && !HD::ShaderObjectOwnedByDevice()) static_cast<IUnknown*>(shader->m_apiSpecific)->Release();
    shader->m_apiSpecific = nullptr;
    shader->m_loaded = 0;
    shader->m_valid = 0;
    shader->m_code.SetCount(size);
    std::memcpy(shader->m_code.m_data, code, size);
}
