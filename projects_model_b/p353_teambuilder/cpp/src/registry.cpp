#include "common.hpp"

using namespace std;
using namespace engine;

Team* Registry::team(const string& id) {
    auto found = teams_.find(id);
    return found == teams_.end() ? nullptr : &found->second;
}

Athlete* Registry::athlete(const string& id) {
    auto found = athletes_.find(id);
    return found == athletes_.end() ? nullptr : &found->second;
}

void Registry::add_team(const Team& record) {
    teams_[record.id] = record;
}

void Registry::add_athlete(const Athlete& record) {
    athletes_[record.id] = record;
    teams_[record.team].roster.push_back(record.id);
}

vector<Athlete> Registry::roster(const Team& record) const {
    vector<Athlete> result;
    for (const string& player_id : record.roster) {
        auto found = athletes_.find(player_id);
        if (found != athletes_.end()) {
            result.push_back(found->second);
        }
    }
    return result;
}

vector<Team> Registry::all_teams() const {
    vector<Team> result;
    for (const auto& entry : teams_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Team& left, const Team& right) {
        return left.id < right.id;
    });
    return result;
}

vector<Athlete> Registry::all_athletes() const {
    vector<Athlete> result;
    for (const auto& entry : athletes_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Athlete& left, const Athlete& right) {
        return left.id < right.id;
    });
    return result;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.teams = teams_;
    state.athletes = athletes_;
    return state;
}

void Registry::restore(const Snapshot& state) {
    teams_ = state.teams;
    athletes_ = state.athletes;
}
