#include "common.hpp"

namespace engine {

using namespace std;

bool Registry::add(const Player &player) {
    return players.emplace(player.name, player).second;
}

Player *Registry::find(const string &name) {
    const auto item = players.find(name);
    return item == players.end() ? nullptr : &item->second;
}

const Player *Registry::find(const string &name) const {
    const auto item = players.find(name);
    return item == players.end() ? nullptr : &item->second;
}

bool Registry::remove(const string &name) {
    return players.erase(name) > 0;
}

size_t Registry::count() const {
    return players.size();
}

vector<Player> Registry::all() const {
    vector<Player> result;
    result.reserve(players.size());
    for (const auto &entry : players) {
        result.push_back(entry.second);
    }
    return result;
}

unordered_map<string, Player> Registry::copyState() const {
    return players;
}

void Registry::restore(const unordered_map<string, Player> &snapshot) {
    players = snapshot;
}

} // namespace engine
