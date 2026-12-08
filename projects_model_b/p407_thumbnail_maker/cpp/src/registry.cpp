#include "common.hpp"

using namespace std;
using namespace engine;

int Registry::count() const {
    return static_cast<int>(items_.size());
}

int Registry::ready_count() const {
    int total = 0;
    for (const auto &entry : items_) {
        if (entry.second.state == "READY") {
            total += 1;
        }
    }
    return total;
}

Entity *Registry::find(const string &ident) {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

const Entity *Registry::find(const string &ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::has(const string &ident) const {
    return items_.find(ident) != items_.end();
}

bool Registry::add(const Entity &entity) {
    if (items_.find(entity.ident) != items_.end()
        || static_cast<int>(items_.size()) >= MAX_ENTITIES) {
        return false;
    }
    items_.emplace(entity.ident, entity);
    return true;
}

bool Registry::remove(const string &ident) {
    return items_.erase(ident) > 0;
}

vector<Entity> Registry::ordered() const {
    vector<string> keys;
    keys.reserve(items_.size());
    for (const auto &entry : items_) {
        keys.push_back(entry.first);
    }
    sort(keys.begin(), keys.end());
    vector<Entity> result;
    for (const string &key : keys) {
        result.push_back(items_.at(key));
    }
    return result;
}

vector<Entity> Registry::snapshot() const {
    return ordered();
}

void Registry::restore(const vector<Entity> &snapshot) {
    items_.clear();
    for (const Entity &entity : snapshot) {
        items_.emplace(entity.ident, entity);
    }
}
