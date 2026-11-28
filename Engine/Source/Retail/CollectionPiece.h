#pragma once

#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>

// A retail collection piece made for a foot or leg (by the words in its file name): the only kind reseated on a foot,
// knee or hip bone. "legionraid" is a set name, not a leg.
inline bool IsLegCollectionPiece(const char* file) {
    std::string name = file ? file : "";
    name = name.substr(name.find_last_of("\\/") + 1);
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return c == '.' ? '_' : char(std::tolower(c)); });
    std::istringstream words(name);
    for (std::string word; std::getline(words, word, '_');) {
        if (word.rfind("legion", 0) == 0 || word.rfind("legend", 0) == 0) {
            continue;
        }
        for (const char* part : {"leg", "feet", "foot", "boot", "knee"}) {
            if (word.find(part) != std::string::npos) {
                return true;
            }
        }
    }
    return false;
}
