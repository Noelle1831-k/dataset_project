#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::clear() {
    players_.clear();
}

const Player *Registry::find(const string &ident) const {
    auto found = players_.find(ident);
    return found == players_.end() ? nullptr : &found->second;
}

bool Registry::add(const Player &player) {
    if (players_.find(player.ident) != players_.end()) return false;
    if (static_cast<int>(players_.size()) >= CAPACITY) return false;
    players_[player.ident] = player;
    return true;
}

void Registry::put(const Player &player) {
    players_[player.ident] = player;
}

bool Registry::remove(const string &ident) {
    return players_.erase(ident) > 0;
}

vector<Player> Registry::values() const {
    vector<Player> result;
    for (const auto &pair : players_) result.push_back(pair.second);
    return result;
}

i64 Registry::total_resources() const {
    i64 total = 0;
    for (const auto &pair : players_) total += pair.second.res;
    return total;
}

int Registry::count() const {
    return static_cast<int>(players_.size());
}
