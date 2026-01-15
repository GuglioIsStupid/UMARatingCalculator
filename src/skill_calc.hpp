#pragma once
#include "skills.hpp"

int ComputeSkillPoints(const Skill& skill, int distanceApt, int styleApt);
int ComputeUniqueSkillPoints(int level, int distanceApt, int styleApt);
int StatToPoints(int stat);
