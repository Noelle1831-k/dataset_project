#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr size_t CAPACITY = 128;
}

bool Registry::contains(const string &id) const {
    return items_.count(id) != 0;
}

const Celestial &Registry::get(const string &id) const {
    const auto found = items_.find(id);
    if (found == items_.end()) reject(Status::NotFound);
    return found->second;
}

void Registry::add(const Celestial &object) {
    if (items_.count(object.id) != 0) reject(Status::Exists);
    if (items_.size() >= CAPACITY) reject(Status::Capacity);
    items_[object.id] = object;
}

void Registry::replace(const Celestial &object) {
    if (items_.count(object.id) == 0) reject(Status::NotFound);
    items_[object.id] = object;
}

void Registry::remove(const string &id) {
    get(id);
    items_.erase(id);
}

vector<const Celestial *> Registry::ordered() const {
    vector<const Celestial *> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) result.push_back(&entry.second);
    sort(result.begin(), result.end(), [](const Celestial *left, const Celestial *right) {
        return left->id < right->id;
    });
    return result;
}

unordered_map<string, Celestial> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const unordered_map<string, Celestial> &state) {
    items_ = state;
}

size_t Registry::count() const {
    return items_.size();
}

map<string, i64> Registry::kindCounts() const {
    map<string, i64> totals = {{"STAR", 0}, {"PLANET", 0}, {"GALAXY", 0}, {"NEBULA", 0}};
    for (const auto &entry : items_) totals[entry.second.kind] += 1;
    return totals;
}
