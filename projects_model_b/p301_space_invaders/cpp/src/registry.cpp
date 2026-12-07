#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::reset() {
    items.clear();
    next_id = 1;
}

void Registry::add(const Alien& alien) {
    items.push_back(alien);
    next_id = max(next_id, alien.aid + 1);
}

Alien* Registry::get(int aid) {
    for (Alien& alien : items) {
        if (alien.aid == aid) return &alien;
    }
    return nullptr;
}

const Alien* Registry::get(int aid) const {
    for (const Alien& alien : items) {
        if (alien.aid == aid) return &alien;
    }
    return nullptr;
}

vector<Alien> Registry::all_sorted() const {
    vector<Alien> rows = items;
    sort(rows.begin(), rows.end(), [](const Alien& left, const Alien& right) {
        return left.aid < right.aid;
    });
    return rows;
}

vector<Alien> Registry::alive_sorted() const {
    vector<Alien> rows = all_sorted();
    vector<Alien> alive;
    for (const Alien& alien : rows) {
        if (alien.alive) alive.push_back(alien);
    }
    return alive;
}

int Registry::count() const {
    return static_cast<int>(items.size());
}

int Registry::alive_count() const {
    int total = 0;
    for (const Alien& alien : items) {
        if (alien.alive) ++total;
    }
    return total;
}

int Registry::hp_total() const {
    int total = 0;
    for (const Alien& alien : items) total += alien.hp;
    return total;
}
