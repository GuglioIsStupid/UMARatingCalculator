#include "skill_ui.hpp"
#include "skill_calc.hpp"
#include "skill_helpers.hpp"

#include <imgui.h>
#include <vector>
#include <string>
#include <unordered_map>
#include <utility>
#include <climits>

#include "skills.hpp"

static std::vector<const char*> gCat1;
static std::unordered_map<int, std::vector<const char*>> gCat2;
static std::unordered_map<int, std::vector<int>> gSkillsByCat;
static int gUniqueLevel = 1;
static bool gBuilt = false;

struct GradeEntry {
    int min;
    int max;
    const char* grade;
    const char* color;
};

static const GradeEntry gGrades[] = {
    {0, 300, "G", "#676567"},
    {300, 600, "G+", "#676567"},
    {600, 900, "F", "#ada4ed"},
    {900, 1300, "F+", "#ada4ed"},
    {1300, 1800, "E", "#e18dfb"},
    {1800, 2300, "E+", "#e18dfb"},
    {2300, 2900, "D", "#6bc3ff"},
    {2900, 3500, "D+", "#6bc3ff"},
    {3500, 4900, "C", "#84db6b"},
    {4900, 6500, "C+", "#84db6b"},
    {6500, 8200, "B", "#f086a9"},
    {8200, 10000, "B+", "#f086a9"},
    {10000,12100, "A", "#ffa35f"},
    {12100, 14500, "A+", "#ffa35f"},
    {14500, 15900, "S", "#eccf6c"},
    {15900, 17500, "S+", "#eccf6c"},
    {17500, 19200, "SS", "#eccf6c"},
    {19200, 19600, "SS+", "#eccf6c"},
    {19600, 20000, "UG", "#eccf6c"},
    {20000, 20400, "UG1", "#eccf6c"},
    {20400, 20800, "UG2", "#eccf6c"},
    {20800, 21200, "UG3", "#eccf6c"},
    {21200, 21600, "UG4", "#eccf6c"},
    {21600, 22100, "UG5", "#eccf6c"},
    {22100, 22500, "UG6", "#eccf6c"},
    {22500, 23000, "UG7", "#eccf6c"},
    {23000, 23400, "UG8", "#eccf6c"},
    {23400, 23900, "UG9", "#eccf6c"},
    {23900, 24300, "UF", "#eccf6c"},
    {24300, 24800, "UF1", "#eccf6c"},
    {24800, 25300, "UF2", "#eccf6c"},
    {25300, 25800, "UF3", "#eccf6c"},
    {25800, 26300, "UF4", "#eccf6c"},
    {26300, 26800, "UF5", "#eccf6c"},
    {26800, 27300, "UF6", "#eccf6c"},
    {27300, 27800, "UF7", "#eccf6c"},
    {27800, 28300, "UF8", "#eccf6c"},
    {28300, 28800, "UF9", "#eccf6c"},
    {28800, 29400, "UE", "#eccf6c"},
    {29400, 29900, "UE1", "#eccf6c"},
    {29900, 30400, "UE2", "#eccf6c"},
    {30400, 31000, "UE3", "#eccf6c"},
    {31000, 31500, "UE4", "#eccf6c"},
    {31500, 32100, "UE5", "#eccf6c"},
    {32100, 32700, "UE6", "#eccf6c"},
    {32700, 33200, "UE7", "#eccf6c"},
    {33200, 33800, "UE8", "#eccf6c"},
    {33800, INT_MAX, "UE9", "#eccf6c"}
};

static std::pair<const char*, const char*> GetGrade(int t) {
    for (auto& e : gGrades) {
        if (t >= e.min && t < e.max)
            return {e.grade, e.color};
    }
    return {"", ""};
}

static void BuildTables() {
    if (gBuilt) return;

    std::unordered_map<std::string, int> cat1Index;
    std::unordered_map<std::string, int> cat2Index;

    for (int i = 0; i < (int)gSkills.size(); ++i) {
        const Skill& s = gSkills[i];

        int c1;
        auto it1 = cat1Index.find(s.cat1);
        if (it1 == cat1Index.end()) {
            c1 = (int)gCat1.size();
            cat1Index[s.cat1] = c1;
            gCat1.push_back(s.cat1);
        } else {
            c1 = it1->second;
        }

        std::string key = std::string(s.cat1) + "|" + std::string(s.cat2);

        int c2;
        auto it2 = cat2Index.find(key);
        if (it2 == cat2Index.end()) {
            c2 = (int)gCat2[c1].size();
            cat2Index[key] = c2;
            gCat2[c1].push_back(s.cat2);
        } else {
            c2 = it2->second;
        }

        gSkillsByCat[(c1 << 16) | c2].push_back(i);
    }

    gBuilt = true;
}

static void DrawCat1(SkillRow& r) {
    BuildTables();
    ImGui::Combo("##cat1", &r.cat1, gCat1.data(), (int)gCat1.size());
}

static void DrawCat2(SkillRow& r) {
    BuildTables();
    auto& list = gCat2[r.cat1];
    ImGui::Combo("##cat2", &r.cat2, list.data(), (int)list.size());
}

static void DrawSkill(SkillRow& r) {
    BuildTables();
    int key = (r.cat1 << 16) | r.cat2;
    auto& list = gSkillsByCat[key];

    const char* preview =
        (r.skill >= 0) ? gSkills[r.skill].sklName : "Select";

    if (ImGui::BeginCombo("##skill", preview)) {
        for (int idx : list) {
            bool selected = (r.skill == idx);
            if (ImGui::Selectable(gSkills[idx].sklName, selected))
                r.skill = idx;
        }
        ImGui::EndCombo();
    }
}

static int DrawUniqueSkillUI(int distanceApt, int styleApt) {
    ImGui::Separator();
    ImGui::Text("Unique Skill");

    ImGui::PushItemWidth(120);
    ImGui::SliderInt("Level##unique", &gUniqueLevel, 1, 6);
    ImGui::PopItemWidth();

    int pts = ComputeUniqueSkillPoints(gUniqueLevel, distanceApt, styleApt);

    ImGui::SameLine();
    ImGui::Text("Cost: %d", pts);

    return pts;
}

void DrawSkillUI(std::vector<SkillRow>& rows, int distanceApt, int styleApt) {
    static int speed = 600;
    static int stamina = 600;
    static int power = 600;
    static int guts = 600;
    static int wit = 600;

    ImGui::Separator();
    ImGui::Text("Stats");

    int speedPts = StatToPoints(speed);
    int staminaPts = StatToPoints(stamina);
    int powerPts = StatToPoints(power);
    int gutsPts = StatToPoints(guts);
    int witPts = StatToPoints(wit);

    ImGui::PushItemWidth(300);

    std::string speedLabel = "Speed (" + std::to_string(speedPts) + " pts)##speed";
    ImGui::SliderInt(speedLabel.c_str(), &speed, 0, 2000);

    std::string staminaLabel = "Stamina (" + std::to_string(staminaPts) + " pts)##stamina";
    ImGui::SliderInt(staminaLabel.c_str(), &stamina, 0, 2000);

    std::string powerLabel = "Power (" + std::to_string(powerPts) + " pts)##power";
    ImGui::SliderInt(powerLabel.c_str(), &power, 0, 2000);

    std::string gutsLabel = "Guts (" + std::to_string(gutsPts) + " pts)##guts";
    ImGui::SliderInt(gutsLabel.c_str(), &guts, 0, 2000);

    std::string witLabel = "Wit (" + std::to_string(witPts) + " pts)##wit";
    ImGui::SliderInt(witLabel.c_str(), &wit, 0, 2000);

    ImGui::PopItemWidth();

    int statPts = speedPts + staminaPts + powerPts + gutsPts + witPts;

    ImGui::Text("Stat Points: %d", statPts);

    int total = 0;

    if (ImGui::BeginTable("skills", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Category");
        ImGui::TableSetupColumn("Sub");
        ImGui::TableSetupColumn("Skill");
        ImGui::TableSetupColumn("Pts", ImGuiTableColumnFlags_WidthFixed, 60.0f);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 28.0f);
        ImGui::TableHeadersRow();

        for (int i = 0; i < (int)rows.size(); ++i) {
            auto& r = rows[i];
            ImGui::PushID(i);
            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
            DrawCat1(r);

            ImGui::TableSetColumnIndex(1);
            if (r.cat1 >= 0)
                DrawCat2(r);

            ImGui::TableSetColumnIndex(2);
            if (r.cat2 >= 0)
                DrawSkill(r);

            ImGui::TableSetColumnIndex(3);
            if (r.skill >= 0) {
                int pts = ComputeSkillPoints(gSkills[r.skill], distanceApt, styleApt);
                total += pts;
                ImGui::Text("%d", pts);
            }

            ImGui::TableSetColumnIndex(4);
            if (ImGui::SmallButton("-")) {
                rows.erase(rows.begin() + i);
                ImGui::PopID();
                break;
            }

            ImGui::PopID();
        }

        ImGui::EndTable();
    }

    if (ImGui::Button("+ Add Skill"))
        rows.emplace_back();

    ImGui::Text("Normal Skills Total: %d", total);

    int uniquePts = DrawUniqueSkillUI(distanceApt, styleApt);

    ImGui::Separator();
    ImGui::Text("Total Skill Points: %d", total + uniquePts);

    ImGui::Separator();
    int overallTotal = total + uniquePts + statPts;
    ImGui::Text("Overall Total Points: %d", overallTotal);
    auto [grade, color] = GetGrade(overallTotal);
    const char* hex = color;
    unsigned int c = 0;
    sscanf(hex + 1, "%06x", &c);

    float r = ((c >> 16) & 0xFF) / 255.0f;
    float g = ((c >> 8) & 0xFF) / 255.0f;
    float b = (c & 0xFF) / 255.0f;

    ImGui::TextColored(ImVec4(r, g, b, 1.0f), "Rating Grade: %s", grade);
}
