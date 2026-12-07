#include "app.hpp"

using namespace std;

Store::Store() {
    reset();
}

void Store::reset() {
    players.clear();
}

bool Store::has(int player_id) const {
    return players.find(player_id) != players.end();
}

void Store::add(int player_id, const string &name, long long goals,
                long long assists, long long saves) {
    Player player;
    player.id = player_id;
    player.name = name;
    player.goals = goals;
    player.assists = assists;
    player.saves = saves;
    players[player_id] = player;
}

void Store::update(int player_id, long long goals, long long assists, long long saves) {
    map<int, Player>::iterator found = players.find(player_id);
    if (found == players.end()) {
        return;
    }
    found->second.goals = goals;
    found->second.assists = assists;
    found->second.saves = saves;
}

void Store::remove(int player_id) {
    players.erase(player_id);
}

vector<Player> Store::all_players() const {
    vector<Player> roster;
    roster.reserve(players.size());
    for (map<int, Player>::const_iterator it = players.begin();
            it != players.end(); ++it) {
        roster.push_back(it->second);
    }
    return roster;
}

int Store::count() const {
    return static_cast<int>(players.size());
}

vector<Player> Store::snapshot() const {
    return all_players();
}

void Store::restore(const vector<Player> &snapshot) {
    players.clear();
    for (size_t index = 0; index < snapshot.size(); ++index) {
        players[snapshot[index].id] = snapshot[index];
    }
}
