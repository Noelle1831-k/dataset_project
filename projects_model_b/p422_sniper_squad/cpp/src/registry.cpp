#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset(i64 openingBudget) {
    initialized = true;
    budget = openingBudget;
    snipers.clear();
    missions.clear();
}

void Registry::addSniper(const Sniper &sniper) {
    snipers[sniper.id] = sniper;
}

void Registry::addMission(const Mission &mission) {
    missions[mission.id] = mission;
}

const Sniper *Registry::findSniper(const string &id) const {
    auto found = snipers.find(id);
    return found == snipers.end() ? nullptr : &found->second;
}

Sniper *Registry::findSniper(const string &id) {
    auto found = snipers.find(id);
    return found == snipers.end() ? nullptr : &found->second;
}

const Mission *Registry::findMission(const string &id) const {
    auto found = missions.find(id);
    return found == missions.end() ? nullptr : &found->second;
}

Mission *Registry::findMission(const string &id) {
    auto found = missions.find(id);
    return found == missions.end() ? nullptr : &found->second;
}

vector<Sniper> Registry::sniperList() const {
    vector<Sniper> result;
    result.reserve(snipers.size());
    for (const auto &entry : snipers) result.push_back(entry.second);
    return result;
}

vector<Mission> Registry::missionList() const {
    vector<Mission> result;
    result.reserve(missions.size());
    for (const auto &entry : missions) result.push_back(entry.second);
    return result;
}

pair<size_t, size_t> Registry::tally() const {
    size_t cleared = 0;
    size_t failed = 0;
    for (const auto &entry : missions) {
        if (entry.second.status == MissionStatus::Cleared) ++cleared;
        if (entry.second.status == MissionStatus::Failed) ++failed;
    }
    return {cleared, failed};
}
