#pragma once
#include <vector>

struct SkillRow {
    int cat1 = -1;
    int cat2 = -1;
    int skill = -1;
};

void DrawSkillUI(std::vector<SkillRow>& rows, int distanceApt, int styleApt);
