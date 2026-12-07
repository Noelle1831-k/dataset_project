#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry(map<string, Player> &store) : store_(&store) {}

bool Registry::add(const Player &player) {
    if (store_->find(player.id) != store_->end()) {
        return false;
    }
    store_->emplace(player.id, player);
    return true;
}

Player *Registry::get(const string &id) {
    auto found = store_->find(id);
    return found == store_->end() ? nullptr : &found->second;
}

const Player *Registry::find(const string &id) const {
    auto found = store_->find(id);
    return found == store_->end() ? nullptr : &found->second;
}

bool Registry::has(const string &id) const {
    return store_->find(id) != store_->end();
}

vector<Player> Registry::all() const {
    vector<Player> roster;
    for (const auto &entry : *store_) {
        roster.push_back(entry.second);
    }
    return roster;
}

size_t Registry::size() const {
    return store_->size();
}

i64 Registry::total_wage() const {
    i64 total = 0;
    for (const auto &entry : *store_) {
        total += entry.second.wage;
    }
    return total;
}

void Registry::clear() {
    store_->clear();
}
