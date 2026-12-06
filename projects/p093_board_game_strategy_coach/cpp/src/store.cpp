#include "app.hpp"

using namespace std;

Player::Player() : pid(), coins(10), wood(2), stone(2), vp(0) {
}

Game::Game() {
    reset();
}

void Game::reset() {
    ready = false;
    players.clear();
    history.clear();
    moves = 0;
    undos = 0;
    sets = 0;
    for (int index = 0; index < 4; index += 1) {
        action_counts[index] = 0;
    }
}

void Game::begin(int count) {
    reset();
    for (int number = 1; number <= count; number += 1) {
        Player player;
        player.pid = "P" + to_string(number);
        players.push_back(player);
    }
    ready = true;
}

Player *Game::find(const string &pid) {
    for (size_t index = 0; index < players.size(); index += 1) {
        if (players[index].pid == pid) {
            return &players[index];
        }
    }
    return NULL;
}

void Game::record(const UndoEntry &entry) {
    history.push_back(entry);
    while (history.size() > 400) {
        history.erase(history.begin());
    }
}

size_t Game::player_count() const {
    return players.size();
}

int score_of(const Player &player) {
    return player.vp * 100 + player.coins * 2 + player.wood * 5 + player.stone * 6;
}

bool is_field(const string &name) {
    if (name == "coins") {
        return true;
    }
    if (name == "wood") {
        return true;
    }
    if (name == "stone") {
        return true;
    }
    return name == "vp";
}

bool player_field(const Player &player, const string &field, int &out) {
    if (field == "coins") {
        out = player.coins;
        return true;
    }
    if (field == "wood") {
        out = player.wood;
        return true;
    }
    if (field == "stone") {
        out = player.stone;
        return true;
    }
    if (field == "vp") {
        out = player.vp;
        return true;
    }
    if (field == "score") {
        out = score_of(player);
        return true;
    }
    return false;
}

const char *action_name(int index) {
    static const char *NAMES[4] = {"BUILD", "TRADE", "RECRUIT", "EXPAND"};
    if (index < 0 || index > 3) {
        return "";
    }
    return NAMES[index];
}

bool is_action(const string &name) {
    return action_index(name) >= 0;
}

int action_index(const string &name) {
    if (name == "BUILD") {
        return 0;
    }
    if (name == "TRADE") {
        return 1;
    }
    if (name == "RECRUIT") {
        return 2;
    }
    if (name == "EXPAND") {
        return 3;
    }
    return -1;
}
