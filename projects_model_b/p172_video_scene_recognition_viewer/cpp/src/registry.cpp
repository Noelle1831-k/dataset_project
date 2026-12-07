#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Scene &scene) {
    auto result = items_.insert(make_pair(scene.ident, scene));
    return result.second;
}

bool Registry::replace(const Scene &scene) {
    auto found = items_.find(scene.ident);
    if (found == items_.end()) {
        return false;
    }
    found->second = scene;
    return true;
}

bool Registry::remove(const string &ident) {
    return items_.erase(ident) > 0;
}

const Scene *Registry::get(const string &ident) const {
    auto found = items_.find(ident);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

size_t Registry::count() const {
    return items_.size();
}

i64 Registry::total_duration() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.duration();
    }
    return total;
}

vector<Scene> Registry::list_all() const {
    vector<Scene> result;
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

RegistryState Registry::snapshot() const {
    RegistryState state;
    for (const auto &entry : items_) {
        state[entry.first] = dom_scene_record(entry.second);
    }
    return state;
}

void Registry::restore(const RegistryState &state) {
    items_.clear();
    for (const auto &entry : state) {
        items_[entry.first] = dom_scene_from_record(entry.first, entry.second);
    }
}
