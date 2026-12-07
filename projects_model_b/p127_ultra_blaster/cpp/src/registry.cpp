#include "common.hpp"

using namespace std;

namespace engine {

void Registry::reset() {
    items_.clear();
}

bool Registry::add(const Enemy &enemy) {
    if (items_.count(enemy.id) != 0) {
        return false;
    }
    items_[enemy.id] = enemy;
    return true;
}

Enemy *Registry::get(const string &id) {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string &id) const {
    return items_.count(id) != 0;
}

vector<Enemy> Registry::ordered() const {
    vector<Enemy> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

i64 Registry::size() const {
    return static_cast<i64>(items_.size());
}

i64 Registry::aliveCount() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        if (entry.second.hull > 0) {
            total += 1;
        }
    }
    return total;
}

i64 Registry::destroyedCount() const {
    return size() - aliveCount();
}

vector<Enemy> Registry::snapshot() const {
    return cloneEnemies(ordered());
}

void Registry::restore(const vector<Enemy> &enemies) {
    reset();
    for (const Enemy &enemy : enemies) {
        items_[enemy.id] = enemy;
    }
}

}  // namespace engine
