// Entity containers, rifle table and state initialization.

#include "app.hpp"

const int RIFLE_COUNT = 4;
const Rifle RIFLES[] = {
    {"M40", 72, 38, 700},
    {"AWM", 88, 62, 1300},
    {"SR25", 61, 29, 550},
    {"TAC50", 80, 75, 1600},
};

int rifleIndex(const std::string &name) {
    for (int i = 0; i < RIFLE_COUNT; i += 1) {
        if (RIFLES[i].name == name) {
            return i;
        }
    }
    return -1;
}

Target *findTarget(Game &game, int id) {
    for (std::size_t i = 0; i < game.targets.size(); i += 1) {
        if (game.targets[i].id == id) {
            return &game.targets[i];
        }
    }
    return nullptr;
}

void addTarget(Game &game, const Target &target) {
    game.targets.push_back(target);
}

bool removeTarget(Game &game, int id) {
    for (std::size_t i = 0; i < game.targets.size(); i += 1) {
        if (game.targets[i].id == id) {
            game.targets.erase(game.targets.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

int aliveCount(const Game &game) {
    int count = 0;
    for (std::size_t i = 0; i < game.targets.size(); i += 1) {
        if (game.targets[i].hp > 0) {
            count += 1;
        }
    }
    return count;
}

int killedCount(const Game &game) {
    return static_cast<int>(game.targets.size()) - aliveCount(game);
}

bool isFull(const Game &game) {
    return static_cast<int>(game.targets.size()) >= game.capacity;
}
