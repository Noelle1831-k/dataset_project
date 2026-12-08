#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Squad &squad) {
    if (squads_.find(squad.id) != squads_.end()) return false;
    squads_[squad.id] = squad;
    return true;
}

void Registry::clear() {
    squads_.clear();
}

Squad *Registry::get(const string &id) {
    auto found = squads_.find(id);
    if (found == squads_.end()) return nullptr;
    return &found->second;
}

size_t Registry::total() const {
    return squads_.size();
}

vector<Squad> Registry::all() const {
    vector<Squad> rows;
    for (const auto &entry : squads_) rows.push_back(entry.second);
    return rows;
}

vector<Squad> Registry::inSector(i64 sector) const {
    vector<Squad> rows;
    for (const auto &entry : squads_) {
        if (entry.second.sector == sector) rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Squad &left, const Squad &right) {
        return left.id < right.id;
    });
    return rows;
}

i64 Registry::sectorCount() const {
    set<i64> sectors;
    for (const auto &entry : squads_) sectors.insert(entry.second.sector);
    return static_cast<i64>(sectors.size());
}

map<string, Squad> Registry::snapshot() const {
    return squads_;
}

void Registry::restore(const map<string, Squad> &raw) {
    squads_ = raw;
}
