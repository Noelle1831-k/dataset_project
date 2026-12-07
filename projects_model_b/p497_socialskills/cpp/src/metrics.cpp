#include "common.hpp"
using namespace std;
using namespace engine;

static i64 meanBp(const Member& member) {
    return scoreTotal(member) * 2500;
}

static i64 medianScore(const Member& member) {
    array<i64, 4> ordered = member.skills;
    sort(ordered.begin(), ordered.end());
    return (ordered[1] + ordered[2]) / 2;
}

static pair<string, string> extremes(const Member& member) {
    size_t strongest = 0;
    size_t weakest = 0;
    for (size_t index = 1; index < kSkills.size(); ++index) {
        if (member.skills[index] > member.skills[strongest]) strongest = index;
        if (member.skills[index] < member.skills[weakest]) weakest = index;
    }
    return {kSkills[strongest], kSkills[weakest]};
}

vector<string> engine::reportLines(const Member& member) {
    pair<string, string> picked = extremes(member);
    vector<string> lines{
        "REPORT id=" + member.id + " name=" + member.name + " track=" + member.track +
        " sessions=" + to_string(member.sessions) + " total=" + to_string(scoreTotal(member)) +
        " mean_bp=" + to_string(meanBp(member)) + " median=" + to_string(medianScore(member)) +
        " strongest=" + picked.first + " weakest=" + picked.second
    };
    for (size_t index = 0; index < kSkills.size(); ++index) {
        lines.push_back("SKILL name=" + kSkills[index] + " score=" + to_string(member.skills[index]) +
                        " goal=" + to_string(member.goals[index]) + " achieved=" +
                        (goalAchieved(member, static_cast<int>(index)) ? "1" : "0"));
    }
    return lines;
}
