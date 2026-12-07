#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

bool Registry::containsId(i64 id) const {
    return players.count(id) != 0;
}

bool Registry::containsName(const string& name) const {
    return names.count(name) != 0;
}

Status Registry::lookup(i64 id, Player*& result) {
    auto found = players.find(id);
    if (found == players.end()) {
        result = nullptr;
        return Status::NotFound;
    }
    result = &found->second;
    return Status::Ok;
}

void Registry::add(const Player& player) {
    players[player.id] = player;
    names[player.name] = player.id;
}

int Registry::count() const {
    return static_cast<int>(players.size());
}

vector<Player*> Registry::allPlayers() {
    vector<Player*> rows;
    rows.reserve(players.size());
    for (auto& entry : players) {
        rows.push_back(&entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Player* left, const Player* right) {
        return left->id < right->id;
    });
    return rows;
}

vector<Player> Registry::snapshot() const {
    vector<Player> roster;
    roster.reserve(players.size());
    for (const auto& entry : players) {
        roster.push_back(entry.second);
    }
    sort(roster.begin(), roster.end(), [](const Player& left, const Player& right) {
        return left.id < right.id;
    });
    return roster;
}

void Registry::restore(const vector<Player>& roster) {
    players.clear();
    names.clear();
    for (const Player& player : roster) {
        add(player);
    }
}
