// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef WOW_SOURCE_WORLDCLIENT_HD_HDSHADERSWAP_H
#define WOW_SOURCE_WORLDCLIENT_HD_HDSHADERSWAP_H

#include <cstddef>
#include <cstdint>

class CGxShader;

// Not in the original binary: the snow cover's own shader code (HdSurfaceCover.cpp), over Mado's HdGxShader.h.
namespace HD {

// The device draws this code; otherwise it is written once to Vulkan\hd-blobs\<name>.bin for the translator.
bool ShaderUsable(const uint8_t* code, size_t size, const char* name);

// New code for this shader; the device makes its object again from it at the next bind.
void ShaderSetCode(CGxShader* shader, const uint8_t* code, uint32_t size);

}  // namespace HD

#endif
