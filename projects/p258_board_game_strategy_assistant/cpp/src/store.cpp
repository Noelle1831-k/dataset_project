#include "app.hpp"

#include <algorithm>

namespace store {

namespace {
const int SCORE_TABLE[BOARD_SIZE] = {
    6, -2, 3, 0, 8, -4, 5, 1, -6, 7, 2, -1,
    9, -3, 4, 6, -5, 10, 0, 3, -7, 5, 2, 8,
};
const int ENERGY_TABLE[BOARD_SIZE] = {
    2, 4, -1, 0, -4, 3, -2, 1, 5, -3, 2, -1,
    -5, 2, 0, -2, 4, -4, 1, -1, 6, -2, 2, -5,
};
}  // namespace

int boardScore(int index) {
    return SCORE_TABLE[index];
}

int boardEnergy(int index) {
    return ENERGY_TABLE[index];
}

}  // namespace store

Player::Player() {
    pid = 0;
    pos = 0;
    energy = 20;
    score = 0;
    laps = 0;
    moves = 0;
}

Player Player::clone() const {
    Player copy;
    copy.pid = pid;
    copy.pos = pos;
    copy.energy = energy;
    copy.score = score;
    copy.laps = laps;
    copy.moves = moves;
    return copy;
}

GameState::GameState() {
    initialized = false;
    target = 0;
}

void GameState::reset(int player_count, int new_target) {
    initialized = true;
    target = new_target;
    players.clear();
    for (int pid = 1; pid <= player_count; pid += 1) {
        Player player;
        player.pid = pid;
        players.push_back(player);
    }
}

Player *GameState::find(int pid) {
    for (Player &player : players) {
        if (player.pid == pid) {
            return &player;
        }
    }
    return nullptr;
}

const Player *GameState::find(int pid) const {
    for (const Player &player : players) {
        if (player.pid == pid) {
            return &player;
        }
    }
    return nullptr;
}

void GameState::remove(int pid) {
    auto match = [pid](const Player &player) {
        return player.pid == pid;
    };
    players.erase(std::remove_if(players.begin(), players.end(), match),
                  players.end());
}

int GameState::count() const {
    return static_cast<int>(players.size());
}

std::vector<Player> GameState::playerList() const {
    return players;
}
