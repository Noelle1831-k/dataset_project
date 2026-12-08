#include "common.hpp"

using namespace std;
using namespace engine;

Status Registry::add(const Team &team) {
    if (teams_.find(team.team) != teams_.end()) {
        return Status::Domain;
    }
    if (teams_.size() >= MAX_TEAMS) {
        return Status::Limit;
    }
    teams_.emplace(team.team, team);
    return Status::Ok;
}

Team *Registry::get(const string &team_id) {
    const auto found = teams_.find(team_id);
    if (found == teams_.end()) {
        return nullptr;
    }
    return &found->second;
}

const Team *Registry::get(const string &team_id) const {
    const auto found = teams_.find(team_id);
    if (found == teams_.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::contains(const string &team_id) const {
    return teams_.find(team_id) != teams_.end();
}

vector<const Team *> Registry::all_teams() const {
    vector<const Team *> rows;
    rows.reserve(teams_.size());
    for (const auto &entry : teams_) {
        rows.push_back(&entry.second);
    }
    return rows;
}

size_t Registry::count() const {
    return teams_.size();
}

i64 Registry::updates_total() const {
    i64 total = 0;
    for (const auto &entry : teams_) {
        total += entry.second.updates;
    }
    return total;
}

bool Registry::restore(const Snapshot &snapshot) {
    Team *team = get(snapshot.team);
    if (team == nullptr) {
        return false;
    }
    team->score = snapshot.score;
    team->ticks = snapshot.ticks;
    team->updates = snapshot.updates;
    return true;
}
