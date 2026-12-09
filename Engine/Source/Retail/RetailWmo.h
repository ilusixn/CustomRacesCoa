#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Retail {

// Retail (Legion and later) WMOs rewritten in memory into the 3.3.5 layout (MapObjRead.cpp); FileDataIDs become
// retail\<id>.blp / .m2 names. Port of Esteria's wowdecomp RetailWmo, see docs/2026-12-09-retail-wmo.md.

bool IsWmoGroup(const std::vector<uint8_t>& bytes);

// groups receives one FileDataID per MOHD group from GFID (base level of detail), 0 when absent.
bool PrepareWmoRoot(const std::vector<uint8_t>& in, std::vector<uint8_t>& out,
    std::vector<uint32_t>& groups, std::string& error);

bool PrepareWmoGroup(const std::vector<uint8_t>& in, std::vector<uint8_t>& out, std::string& error);

}
