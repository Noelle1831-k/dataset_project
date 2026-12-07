#include "app.hpp"

void newState(TeamState& state, int budget, int rosterLimit) {
    state.budget = budget;
    state.rosterLimit = rosterLimit;
    state.tick = 0;
    state.points = 0;
    state.wins = 0;
    state.draws = 0;
    state.losses = 0;
    state.matches = 0;
    state.players.clear();
    state.undoStack.clear();
}

Player* findPlayer(TeamState& state, const std::string& pid) {
    for (std::size_t i = 0; i < state.players.size(); i += 1) {
        if (state.players[i].id == pid) {
            return &state.players[i];
        }
    }
    return nullptr;
}

const Player* findPlayer(const TeamState& state, const std::string& pid) {
    for (std::size_t i = 0; i < state.players.size(); i += 1) {
        if (state.players[i].id == pid) {
            return &state.players[i];
        }
    }
    return nullptr;
}

Player makePlayer(const std::string& pid, const std::string& role, int skill, int salary) {
    Player player;
    player.id = pid;
    player.role = role;
    player.skill = skill;
    player.fatigue = 0;
    player.salary = salary;
    return player;
}

int roleWeight(const std::string& role) {
    if (role == "gk") {
        return 1;
    }
    if (role == "def") {
        return 2;
    }
    if (role == "mid") {
        return 3;
    }
    if (role == "fwd") {
        return 4;
    }
    return 1;
}

int playerPower(const Player& player) {
    int fresh = 100 - player.fatigue;
    return (player.skill * roleWeight(player.role) * fresh) / 100;
}

int teamPower(const TeamState& state) {
    int total = 0;
    for (std::size_t i = 0; i < state.players.size(); i += 1) {
        total += playerPower(state.players[i]);
    }
    return total;
}

int roleCount(const TeamState& state, const std::string& role) {
    int count = 0;
    for (std::size_t i = 0; i < state.players.size(); i += 1) {
        if (state.players[i].role == role) {
            count += 1;
        }
    }
    return count;
}

Snapshot cloneState(const TeamState& state) {
    Snapshot snap;
    snap.budget = state.budget;
    snap.rosterLimit = state.rosterLimit;
    snap.tick = state.tick;
    snap.points = state.points;
    snap.wins = state.wins;
    snap.draws = state.draws;
    snap.losses = state.losses;
    snap.matches = state.matches;
    snap.players = state.players;
    return snap;
}
