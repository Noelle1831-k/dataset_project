#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Skill &record) {
    items_[record.sid] = record;
}

Skill *Registry::find(const string &sid) {
    auto it = items_.find(sid);
    return it == items_.end() ? nullptr : &it->second;
}

const Skill *Registry::find(const string &sid) const {
    auto it = items_.find(sid);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::remove(const string &sid) {
    return items_.erase(sid) > 0;
}

vector<Skill> Registry::all() const {
    vector<Skill> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) rows.push_back(entry.second);
    return rows;
}

size_t Registry::count() const {
    return items_.size();
}

State Registry::snapshot() const {
    State copied;
    for (const auto &entry : items_) copied[entry.first] = entry.second;
    return copied;
}

void Registry::restore(const State &state) {
    items_ = state;
}
