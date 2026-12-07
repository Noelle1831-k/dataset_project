#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Mission &mission) {
    missions_[mission.mid] = mission;
}

Mission *Registry::find(const string &mid) {
    const auto found = missions_.find(mid);
    return found == missions_.end() ? nullptr : &found->second;
}

const Mission *Registry::find(const string &mid) const {
    const auto found = missions_.find(mid);
    return found == missions_.end() ? nullptr : &found->second;
}

vector<Mission> Registry::all() const {
    vector<Mission> rows;
    rows.reserve(missions_.size());
    for (const auto &entry : missions_) rows.push_back(entry.second);
    return rows;
}

size_t Registry::count() const {
    return missions_.size();
}

vector<Mission> Registry::snapshot() const {
    vector<Mission> rows;
    rows.reserve(missions_.size());
    for (const auto &entry : missions_) rows.push_back(entry.second.clone());
    return rows;
}

void Registry::restore(const vector<Mission> &rows) {
    missions_.clear();
    for (const Mission &mission : rows) missions_[mission.mid] = mission.clone();
}
