#include "common.hpp"
using namespace std;
using namespace engine;

Registry::Registry(size_t capacity) : capacity_(capacity) {}

bool Registry::add(const Planet &planet) {
    if (planets_.count(planet.pid) > 0 || planets_.size() >= capacity_) return false;
    planets_[planet.pid] = planet;
    return true;
}

bool Registry::remove(const string &pid) {
    return planets_.erase(pid) > 0;
}

Planet *Registry::find(const string &pid) {
    auto it = planets_.find(pid);
    return it == planets_.end() ? nullptr : &it->second;
}

const Planet *Registry::find(const string &pid) const {
    auto it = planets_.find(pid);
    return it == planets_.end() ? nullptr : &it->second;
}

size_t Registry::count() const {
    return planets_.size();
}

map<string, Planet> Registry::snapshot() const {
    return planets_;
}

void Registry::restore(const map<string, Planet> &snapshot) {
    planets_ = snapshot;
}

vector<const Planet *> Registry::sorted_planets() const {
    vector<const Planet *> rows;
    for (const auto &entry : planets_) rows.push_back(&entry.second);
    return rows;
}

map<string, int> Registry::status_counts() const {
    map<string, int> totals{{"THRIVING", 0}, {"STABLE", 0},
                            {"FRAGILE", 0}, {"HAZARD", 0}};
    for (const auto &entry : planets_) totals[dom::status_of(entry.second)] += 1;
    return totals;
}
