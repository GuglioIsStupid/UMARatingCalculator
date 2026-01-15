#include "skill_calc.hpp"

#include <cmath>

static const float kLowTable[] = {
    0.5f, 0.8f, 1.0f, 1.3f, 1.6f, 1.8f, 2.1f, 2.4f, 2.6f, 2.8f,
    2.9f, 3.0f, 3.1f, 3.3f, 3.4f, 3.5f, 3.9f, 4.1f, 4.2f, 4.3f,
    5.2f, 5.5f, 6.6f, 6.8f, 6.9f
};

static const float kHighTable[] = {
    7.888f, 8.0f, 8.1f, 8.3f, 8.4f, 8.5f, 8.6f, 8.8f, 8.9f, 9.0f,
    9.2f, 9.3f, 9.4f, 9.6f, 9.7f, 9.8f, 10.0f, 10.1f, 10.2f, 10.3f,
    10.5f, 10.6f, 10.7f, 10.9f, 11.0f, 11.1f, 11.3f, 11.4f, 11.5f, 11.7f,
    11.8f, 11.9f, 12.1f, 12.2f, 12.3f, 12.4f, 12.6f, 12.7f, 12.8f, 13.0f,
    13.1f, 13.2f, 13.4f, 13.5f, 13.6f, 13.8f, 13.9f, 14.0f, 14.1f, 14.3f,
    14.4f, 14.5f, 14.7f, 14.8f, 14.9f, 15.1f, 15.2f, 15.3f, 15.5f, 15.6f,
    15.7f, 15.9f, 16.0f, 16.1f, 16.2f, 16.4f, 16.5f, 16.6f, 16.8f, 16.9f,
    17.0f, 17.2f, 17.3f, 17.4f, 17.6f, 17.7f, 17.8f, 17.9f, 18.1f, 18.2f,
    18.3f
};

int StatToPoints(int stat) {
    if (stat <= 0)
        return 0;

    if (stat <= 1200) {
        int remaining = stat + 1;
        float total = 0.0f;

        for (float mul : kLowTable) {
            int chunk = std::min(50, remaining);
            total += chunk * mul;
            remaining -= chunk;
            if (remaining <= 0)
                break;
        }
        return (int)std::floor(total);
    }

    if (stat <= 1209) {
        return (int)std::ceil((stat - 1200) * kHighTable[0]) + 3841;
    }

    int remaining = stat - 1210 + 1;
    float total = 0.0f;

    for (size_t i = 1; i < std::size(kHighTable); ++i) {
        int chunk = std::min(10, remaining);
        total += std::ceil(chunk * kHighTable[i]);
        remaining -= chunk;
        if (remaining <= 0)
            break;
    }

    return (int)total + 3912;
}

int ComputeSkillPoints(const Skill& skill, int distanceApt, int styleApt) {
    float mul = (distanceApt + styleApt) * 0.01f;
    return (int)(skill.value3 * mul);
}

int ComputeUniqueSkillPoints(int level, int distanceApt, int styleApt) {
    return 170 * level;
}