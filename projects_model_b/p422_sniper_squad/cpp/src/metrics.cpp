#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::meanValue(const vector<int> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (int value : values) total += value;
    return total / static_cast<i64>(values.size());
}

int engine::percentile(const vector<int> &values, int numerator, int denominator) {
    if (values.empty()) return 0;
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = ((ordered.size() - 1) * static_cast<size_t>(numerator)) /
                   static_cast<size_t>(denominator);
    return ordered[index];
}

int engine::medianValue(const vector<int> &values) {
    if (values.empty()) return 0;
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

string engine::summaryLine(const Registry &registry) {
    vector<Sniper> snipers = registry.sniperList();
    vector<int> skills;
    int elite = 0;
    for (const Sniper &sniper : snipers) {
        skills.push_back(sniper.skill);
        if (sniper.skill >= 80) ++elite;
    }
    auto counts = registry.tally();
    size_t attempts = counts.first + counts.second;
    size_t success = attempts > 0 ? (counts.first * 100) / attempts : 0;
    return "REPORT budget=" + to_string(registry.budget) +
           " snipers=" + to_string(snipers.size()) +
           " missions=" + to_string(registry.missions.size()) +
           " cleared=" + to_string(counts.first) +
           " failed=" + to_string(counts.second) +
           " mean_skill=" + to_string(meanValue(skills)) +
           " median_skill=" + to_string(medianValue(skills)) +
           " p90_skill=" + to_string(percentile(skills, 9, 10)) +
           " elite=" + to_string(elite) +
           " success_pct=" + to_string(success);
}

string engine::renderSniper(const Sniper &sniper) {
    return "SNIPER id=" + sniper.id + " skill=" + to_string(sniper.skill) +
           " stealth=" + to_string(sniper.stealth) + " weapon=" + sniper.weapon +
           " status=" + sniperStatusText(sniper.status) +
           " cleared=" + to_string(sniper.cleared);
}

string engine::renderMission(const Mission &mission) {
    string paired = mission.paired ? mission.sniper : "-";
    return "MISSION id=" + mission.id + " threat=" + to_string(mission.threat) +
           " difficulty=" + to_string(mission.difficulty) +
           " reward=" + to_string(mission.reward) +
           " status=" + missionStatusText(mission.status) +
           " sniper=" + paired;
}
