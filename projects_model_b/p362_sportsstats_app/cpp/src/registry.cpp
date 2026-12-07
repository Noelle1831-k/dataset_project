#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &id) const {
    return players.count(id) != 0;
}

Player *Registry::find(const string &id) {
    auto entry = players.find(id);
    return entry == players.end() ? nullptr : &entry->second;
}

const Player *Registry::find(const string &id) const {
    auto entry = players.find(id);
    return entry == players.end() ? nullptr : &entry->second;
}

void Registry::add(const Player &player) {
    players[player.player_id] = player;
}

bool Registry::erase(const string &id) {
    return players.erase(id) != 0;
}

size_t Registry::count() const {
    return players.size();
}

vector<const Player *> Registry::list() const {
    vector<const Player *> result;
    for (const auto &entry : players) {
        result.push_back(&entry.second);
    }
    return result;
}

map<string, Player> Registry::snapshot() const {
    return players;
}

void Registry::restore(const map<string, Player> &state) {
    players = state;
}
