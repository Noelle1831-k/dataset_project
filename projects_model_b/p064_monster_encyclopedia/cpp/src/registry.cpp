#include "common.hpp"
using namespace std;
using namespace engine;

Monster *Registry::find(i64 id) {
    for (auto &monster : items) {
        if (monster.id == id) return &monster;
    }
    return nullptr;
}

bool Registry::add(const Monster &monster) {
    if (find(monster.id) != nullptr) return false;
    items.push_back(monster);
    return true;
}

vector<const Monster *> Registry::all() const {
    vector<const Monster *> rows;
    for (const auto &monster : items) rows.push_back(&monster);
    return rows;
}

i64 Registry::size() const { return static_cast<i64>(items.size()); }

i64 Registry::defeatedCount() const {
    i64 count = 0;
    for (const auto &monster : items) count += monster.defeated;
    return count;
}

vector<Monster> Registry::snapshot() const {
    vector<Monster> copy = items;
    sort(copy.begin(), copy.end(), [](const Monster &a, const Monster &b) {
        return a.id < b.id;
    });
    return copy;
}

void Registry::restore(const vector<Monster> &snapshot) {
    items = snapshot;
    earned = 0;
    for (const auto &monster : items) earned += monster.defeated ? monster.reward : 0;
}
