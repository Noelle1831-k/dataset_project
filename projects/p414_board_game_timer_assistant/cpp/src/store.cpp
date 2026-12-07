#include "app.hpp"

GameState::GameState() {
    initialized = false;
    count = 0;
    base_ms = 0;
    inc_ms = 0;
    alert_ms = 0;
    active = 0;
    paused = false;
    alerts = 0;
}

void GameState::reset(int player_count, long long base, long long increment, long long alert) {
    initialized = true;
    count = player_count;
    base_ms = base;
    inc_ms = increment;
    alert_ms = alert;
    active = 0;
    paused = false;
    alerts = 0;
    players.clear();
    for (int index = 0; index < count; index += 1) {
        Player player;
        player.name = "Player" + std::to_string(index + 1);
        player.remaining = base_ms;
        player.used = 0;
        player.turns = 0;
        players.push_back(player);
    }
}

Player &GameState::active_player() {
    return players[active];
}

const Player &GameState::active_player() const {
    return players[active];
}

Snapshot GameState::snapshot() const {
    Snapshot data;
    data.initialized = initialized;
    data.count = count;
    data.base_ms = base_ms;
    data.inc_ms = inc_ms;
    data.alert_ms = alert_ms;
    data.active = active;
    data.paused = paused;
    data.alerts = alerts;
    for (size_t index = 0; index < players.size(); index += 1) {
        PlayerSnapshot row;
        row.name = players[index].name;
        row.remaining = players[index].remaining;
        row.used = players[index].used;
        row.turns = players[index].turns;
        data.players.push_back(row);
    }
    return data;
}

void GameState::restore(const Snapshot &data) {
    initialized = data.initialized;
    count = data.count;
    base_ms = data.base_ms;
    inc_ms = data.inc_ms;
    alert_ms = data.alert_ms;
    active = data.active;
    paused = data.paused;
    alerts = data.alerts;
    players.clear();
    for (size_t index = 0; index < data.players.size(); index += 1) {
        Player player;
        player.name = data.players[index].name;
        player.remaining = data.players[index].remaining;
        player.used = data.players[index].used;
        player.turns = data.players[index].turns;
        players.push_back(player);
    }
}
