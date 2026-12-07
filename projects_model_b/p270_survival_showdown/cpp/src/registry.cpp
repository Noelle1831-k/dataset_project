#include "common.hpp"

using namespace std;

namespace engine {

void Registry::clear() {
    items.clear();
    order.clear();
    active = 0;
}

string Registry::add(const Enemy &enemy) {
    if (static_cast<int>(items.size()) >= ENEMY_CAP) {
        return "CAP";
    }
    if (items.count(enemy.ident) > 0) {
        return "DUP_ID";
    }
    items[enemy.ident] = enemy;
    order.push_back(enemy.ident);
    if (enemy.active) {
        ++active;
    }
    return "";
}

Enemy *Registry::get(const string &ident) {
    auto found = items.find(ident);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

const Enemy *Registry::get(const string &ident) const {
    auto found = items.find(ident);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

vector<Enemy> Registry::all() const {
    vector<Enemy> result;
    result.reserve(order.size());
    for (const string &ident : order) {
        result.push_back(items.at(ident));
    }
    return result;
}

vector<Enemy> Registry::snapshot() const {
    return all();
}

void Registry::restore(const vector<Enemy> &enemies) {
    clear();
    for (const Enemy &enemy : enemies) {
        items[enemy.ident] = enemy;
        order.push_back(enemy.ident);
        if (enemy.active) {
            ++active;
        }
    }
}

int Registry::active_count() const {
    return active;
}

int Registry::total() const {
    return static_cast<int>(items.size());
}

int Registry::down_count() const {
    return static_cast<int>(items.size()) - active;
}

}  // namespace engine
