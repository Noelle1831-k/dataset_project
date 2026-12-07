#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::clear() {
    players_.clear();
}

void Registry::add(const Player &player) {
    players_[player.id] = player;
}

Player *Registry::get(const string &id) {
    auto found = players_.find(id);
    return found == players_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &id) {
    return players_.erase(id) > 0;
}

void Registry::replace(const vector<Player> &players) {
    players_.clear();
    for (const Player &player : players) players_[player.id] = player;
}

const map<string, Player> &Registry::all() const {
    return players_;
}

map<string, Player> &Registry::items() {
    return players_;
}

vector<Player> Registry::snapshotPlayers() const {
    vector<Player> rows;
    rows.reserve(players_.size());
    for (const auto &entry : players_) rows.push_back(entry.second);
    return rows;
}

vector<const Player *> Registry::pointers() const {
    vector<const Player *> rows;
    rows.reserve(players_.size());
    for (const auto &entry : players_) rows.push_back(&entry.second);
    return rows;
}

size_t Registry::count() const {
    return players_.size();
}

size_t Registry::aliveCount() const {
    size_t total = 0;
    for (const auto &entry : players_) {
        if (playerAlive(entry.second)) ++total;
    }
    return total;
}

size_t Registry::deadCount() const {
    size_t total = 0;
    for (const auto &entry : players_) {
        if (!playerAlive(entry.second)) ++total;
    }
    return total;
}

i64 Registry::totalKills() const {
    i64 total = 0;
    for (const auto &entry : players_) total += entry.second.kills;
    return total;
}
