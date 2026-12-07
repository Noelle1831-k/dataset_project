#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Racer &racer) {
    entities_[racer.id] = racer;
    ++registration_sequence_;
}

Racer *Registry::get(const string &id) {
    auto found = entities_.find(id);
    return found == entities_.end() ? nullptr : &found->second;
}

const Racer *Registry::get(const string &id) const {
    auto found = entities_.find(id);
    return found == entities_.end() ? nullptr : &found->second;
}

size_t Registry::count() const {
    return entities_.size();
}

vector<const Racer *> Registry::sorted_all() const {
    vector<const Racer *> result;
    result.reserve(entities_.size());
    for (const auto &entry : entities_) {
        result.push_back(&entry.second);
    }
    return result;
}

Registry Registry::snapshot() const {
    return *this;
}

void Registry::restore(const Registry &snapshot) {
    *this = snapshot;
}

map<string, i64> Registry::status_counts() const {
    map<string, i64> totals;
    for (const auto &entry : entities_) {
        totals[entry.second.status] += 1;
    }
    return totals;
}
