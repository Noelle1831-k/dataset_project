#include "app.hpp"
#include <set>

ScoreParts evaluateParty(const std::vector<Character> &roster, const std::vector<int> &party) {
    ScoreParts result;
    result.total = 0;
    result.base = 0;
    result.pair = 0;
    result.bonus = 0;
    if (party.empty()) {
        return result;
    }
    std::vector<const Character *> chosen;
    for (std::size_t i = 0; i < party.size(); i += 1) {
        for (std::size_t j = 0; j < roster.size(); j += 1) {
            if (roster[j].id == party[i]) {
                chosen.push_back(&roster[j]);
                break;
            }
        }
    }
    std::set<std::string> classes;
    for (std::size_t i = 0; i < chosen.size(); i += 1) {
        result.base += chosen[i]->power;
        classes.insert(chosen[i]->cls);
    }
    std::size_t left = 0;
    while (left < chosen.size()) {
        std::size_t right = left + 1;
        while (right < chosen.size()) {
            int total = chosen[left]->synergy + chosen[right]->synergy;
            if (chosen[left]->cls == chosen[right]->cls) {
                result.pair += total / 4;
            } else {
                result.pair += total / 2;
            }
            right += 1;
        }
        left += 1;
    }
    result.bonus = static_cast<int>(classes.size()) * 25;
    if (classes.count("tank") > 0) {
        result.bonus += 100;
    }
    if (classes.count("healer") > 0) {
        result.bonus += 100;
    }
    if (classes.count("tank") > 0 && classes.count("healer") > 0) {
        result.bonus += 60;
    }
    result.total = result.base + result.pair + result.bonus;
    return result;
}

RosterStats rosterStats(const std::vector<Character> &roster) {
    RosterStats stats;
    stats.count = static_cast<int>(roster.size());
    stats.sum = 0;
    stats.mean = 0;
    stats.low = 0;
    stats.high = 0;
    stats.classes = 0;
    if (roster.empty()) {
        return stats;
    }
    stats.low = roster[0].power;
    stats.high = roster[0].power;
    std::set<std::string> classes;
    for (std::size_t i = 0; i < roster.size(); i += 1) {
        int power = roster[i].power;
        stats.sum += power;
        if (power < stats.low) {
            stats.low = power;
        }
        if (power > stats.high) {
            stats.high = power;
        }
        classes.insert(roster[i].cls);
    }
    stats.mean = stats.sum / stats.count;
    stats.classes = static_cast<int>(classes.size());
    return stats;
}
