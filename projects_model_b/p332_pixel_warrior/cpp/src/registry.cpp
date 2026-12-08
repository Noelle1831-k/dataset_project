#include "common.hpp"

namespace engine {

using namespace std;

void Registry::reset(const vector<Enemy> &enemies) {
    store_.clear();
    for (size_t i = 0; i < enemies.size(); i += 1) {
        store_[enemies[i].id] = enemies[i];
    }
}

void Registry::load(const vector<Enemy> &enemies) {
    store_.clear();
    for (size_t i = 0; i < enemies.size(); i += 1) {
        store_[enemies[i].id] = enemies[i];
    }
}

Enemy *Registry::get(i64 eid) {
    map<i64, Enemy>::iterator it = store_.find(eid);
    if (it == store_.end()) {
        return nullptr;
    }
    return &it->second;
}

vector<Enemy *> Registry::all() {
    vector<Enemy *> result;
    for (map<i64, Enemy>::iterator it = store_.begin(); it != store_.end(); ++it) {
        result.push_back(&it->second);
    }
    return result;
}

vector<Enemy *> Registry::alive() {
    vector<Enemy *> result;
    for (map<i64, Enemy>::iterator it = store_.begin(); it != store_.end(); ++it) {
        if (it->second.alive) {
            result.push_back(&it->second);
        }
    }
    return result;
}

i64 Registry::alive_count() const {
    i64 count = 0;
    for (map<i64, Enemy>::const_iterator it = store_.begin(); it != store_.end(); ++it) {
        if (it->second.alive) {
            count += 1;
        }
    }
    return count;
}

i64 Registry::size() const {
    return static_cast<i64>(store_.size());
}

}  // namespace engine
