#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry() : hunters_(), monsters_(monsterCatalog()) {}

bool Registry::hasHunter(const string &id) const {
    return hunters_.find(id) != hunters_.end();
}

Hunter *Registry::findHunter(const string &id) {
    auto found = hunters_.find(id);
    return found == hunters_.end() ? nullptr : &found->second;
}

const Monster *Registry::findMonster(const string &id) const {
    for (const Monster &monster : monsters_) {
        if (monster.id == id) {
            return &monster;
        }
    }
    return nullptr;
}

void Registry::addHunter(const Hunter &hunter) {
    hunters_.emplace(hunter.id, hunter);
}

vector<Hunter *> Registry::allHunters() {
    vector<Hunter *> result;
    for (auto &entry : hunters_) {
        result.push_back(&entry.second);
    }
    return result;
}

vector<const Monster *> Registry::allMonsters() const {
    vector<const Monster *> result;
    for (const Monster &monster : monsters_) {
        result.push_back(&monster);
    }
    return result;
}

size_t Registry::hunterCount() const {
    return hunters_.size();
}

i64 Registry::totalScore() const {
    i64 total = 0;
    for (const auto &entry : hunters_) {
        total += entry.second.score;
    }
    return total;
}

i64 Registry::totalHunts() const {
    i64 total = 0;
    for (const auto &entry : hunters_) {
        total += entry.second.hunts;
    }
    return total;
}
