#pragma once
#include <vector>
#include <algorithm>
#include <cstring>
#include <cmath>
#include "skills.hpp"

inline const char* u8(const char* s) {
    return s;
}

inline std::vector<const char*> GetUniqueCat1() {
    std::vector<const char*> out;

    for (const auto& s : gSkills) {
        bool found = false;
        for (auto* v : out) {
            if (std::strcmp(u8(v), u8(s.cat1)) == 0) {
                found = true;
                break;
            }
        }
        if (!found)
            out.push_back(s.cat1);
    }
    return out;
}

inline std::vector<const char*> GetUniqueCat2(const char* cat1) {
    std::vector<const char*> out;

    for (const auto& s : gSkills) {
        if (std::strcmp(u8(s.cat1), u8(cat1)) != 0)
            continue;

        bool found = false;
        for (auto* v : out) {
            if (std::strcmp(u8(v), u8(s.cat2)) == 0) {
                found = true;
                break;
            }
        }
        if (!found)
            out.push_back(s.cat2);
    }
    return out;
}

inline int AptitudeMultiplier(const char* apt) {
    if (!apt) return 100;
    if (!std::strcmp(apt, "S") || !std::strcmp(apt, "A")) return 110;
    if (!std::strcmp(apt, "B") || !std::strcmp(apt, "C")) return 90;
    if (!std::strcmp(apt, "D") || !std::strcmp(apt, "E") || !std::strcmp(apt, "F")) return 80;
    if (!std::strcmp(apt, "G")) return 70;
    return 100;
}
