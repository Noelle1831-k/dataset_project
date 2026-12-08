#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Hero &hero) {
    if (heroes_.count(hero.id) != 0) {
        return false;
    }
    heroes_[hero.id] = hero;
    registrations_ += 1;
    return true;
}

bool Registry::find(const string &id, Hero &out) const {
    auto slot = heroes_.find(id);
    if (slot == heroes_.end()) {
        return false;
    }
    out = slot->second;
    return true;
}

void Registry::replace(const Hero &hero) {
    heroes_[hero.id] = hero;
}

size_t Registry::count() const {
    return heroes_.size();
}

vector<Hero> Registry::ordered() const {
    vector<string> keys;
    keys.reserve(heroes_.size());
    for (const auto &entry : heroes_) {
        keys.push_back(entry.first);
    }
    sort(keys.begin(), keys.end());
    vector<Hero> result;
    result.reserve(keys.size());
    for (const string &key : keys) {
        result.push_back(heroes_.at(key));
    }
    return result;
}

void Registry::note_action() {
    actions_ += 1;
}

void Registry::note_rollback() {
    rollbacks_ += 1;
}
