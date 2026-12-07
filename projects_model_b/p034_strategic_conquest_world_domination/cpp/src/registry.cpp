#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Territory& territory) {
    byId_[territory.tid] = territory;
}

Territory* Registry::get(const string& tid) {
    auto found = byId_.find(tid);
    return found == byId_.end() ? nullptr : &found->second;
}

const Territory* Registry::get(const string& tid) const {
    auto found = byId_.find(tid);
    return found == byId_.end() ? nullptr : &found->second;
}

vector<string> Registry::ids() const {
    vector<string> list;
    for (const pair<const string, Territory>& entry : byId_) {
        list.push_back(entry.first);
    }
    return list;
}

vector<Territory> Registry::all() const {
    vector<Territory> list;
    for (const pair<const string, Territory>& entry : byId_) {
        list.push_back(entry.second);
    }
    return list;
}

vector<Territory> Registry::owned() const {
    vector<Territory> list;
    for (const Territory& territory : all()) {
        if (territory.owner == "PLAYER") list.push_back(territory);
    }
    return list;
}

i64 Registry::ownedCount() const {
    return static_cast<i64>(owned().size());
}

i64 Registry::totalTroops() const {
    i64 total = 0;
    for (const Territory& territory : owned()) total += territory.troops;
    return total;
}

i64 Registry::income() const {
    i64 total = 0;
    for (const Territory& territory : owned()) total += territory.resource * 2;
    return total;
}

size_t Registry::count() const {
    return byId_.size();
}
