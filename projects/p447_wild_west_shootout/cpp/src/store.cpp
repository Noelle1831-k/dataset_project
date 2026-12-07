#include "app.hpp"

using namespace std;

Fighter::Fighter() : id(0), role(""), hp(0), ammo(0), power(0), score(0) {
}

Fighter::Fighter(int ident, const string &roleName, int hitPoints, int rounds, int strength)
    : id(ident), role(roleName), hp(hitPoints), ammo(rounds), power(strength), score(0) {
}

Game::Game() {
    reset(0, "");
}

void Game::reset(int cap, const string &gameMode) {
    active = cap > 0;
    capacity = cap;
    mode = gameMode;
    fighters.clear();
    shots = 0;
    hits = 0;
    misses = 0;
    kills = 0;
    civilianHits = 0;
}

Fighter *Game::find(int ident) {
    for (size_t index = 0; index < fighters.size(); index += 1) {
        if (fighters[index].id == ident) {
            return &fighters[index];
        }
    }
    return NULL;
}

bool Game::insert(const Fighter &fighter) {
    if (!active || static_cast<int>(fighters.size()) >= capacity) {
        return false;
    }
    fighters.push_back(fighter);
    return true;
}

bool Game::remove(int ident) {
    for (size_t index = 0; index < fighters.size(); index += 1) {
        if (fighters[index].id == ident) {
            fighters.erase(fighters.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

int Game::count() const {
    return static_cast<int>(fighters.size());
}

int Game::roleCount(const string &roleName) const {
    int total = 0;
    for (size_t index = 0; index < fighters.size(); index += 1) {
        if (fighters[index].role == roleName) {
            total += 1;
        }
    }
    return total;
}
