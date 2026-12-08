#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::replace(vector<Enemy> next) {
    enemies = std::move(next);
    positions.clear();
    for (size_t index = 0; index < enemies.size(); ++index) positions[enemies[index].eid] = index;
}

Enemy *Registry::get(i64 eid) {
    auto found = positions.find(eid);
    if (found == positions.end()) return nullptr;
    return &enemies[found->second];
}

vector<Enemy *> Registry::alive() {
    vector<Enemy *> rows;
    for (Enemy &enemy : enemies) {
        if (enemy.status == "alive") rows.push_back(&enemy);
    }
    return rows;
}

vector<Enemy *> Registry::dead() {
    vector<Enemy *> rows;
    for (Enemy &enemy : enemies) {
        if (enemy.status == "dead") rows.push_back(&enemy);
    }
    return rows;
}

size_t Registry::count() const { return enemies.size(); }

size_t Registry::countStatus(const string &status) const {
    size_t total = 0;
    for (const Enemy &enemy : enemies) {
        if (enemy.status == status) ++total;
    }
    return total;
}

i64 Registry::hpTotal() const {
    i64 total = 0;
    for (const Enemy &enemy : enemies) total += enemy.hp;
    return total;
}
