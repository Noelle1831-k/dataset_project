#include "app.hpp"

using namespace std;

void stateReset(State &state, long long budget, long long cap) {
    state.initialized = true;
    state.budget = budget;
    state.cap = cap;
    state.players.clear();
    state.history.clear();
}

Player *findPlayer(State &state, const string &pid) {
    for (size_t index = 0; index < state.players.size(); index += 1) {
        if (state.players[index].id == pid) {
            return &state.players[index];
        }
    }
    return nullptr;
}

int findPlayerIndex(State &state, const string &pid) {
    for (size_t index = 0; index < state.players.size(); index += 1) {
        if (state.players[index].id == pid) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool addPlayer(State &state, const Player &player) {
    if (static_cast<int>(state.players.size()) >= MAX_POOL) {
        return false;
    }
    state.players.push_back(player);
    return true;
}

bool removeAt(State &state, int index) {
    if (index < 0 || index >= static_cast<int>(state.players.size())) {
        return false;
    }
    state.players.erase(state.players.begin() + index);
    return true;
}

int rosterCount(const State &state) {
    int count = 0;
    for (const Player &player : state.players) {
        if (player.signedFlag) {
            count += 1;
        }
    }
    return count;
}

Player clonePlayer(const Player &player) {
    Player clone = player;
    return clone;
}

vector<Player> unsignedPlayers(const State &state) {
    vector<Player> result;
    for (const Player &player : state.players) {
        if (!player.signedFlag) {
            result.push_back(player);
        }
    }
    return result;
}

vector<Player> signedPlayers(const State &state) {
    vector<Player> result;
    for (const Player &player : state.players) {
        if (player.signedFlag) {
            result.push_back(player);
        }
    }
    return result;
}

map<string, long long> roleTotals(const State &state) {
    map<string, long long> totals;
    for (const Player &player : unsignedPlayers(state)) {
        long long value = player.skill * 3 + player.potential * 2 - player.cost;
        totals[player.role] += value;
    }
    return totals;
}
