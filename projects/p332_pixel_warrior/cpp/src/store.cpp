#include "app.hpp"

static const char *TYPE_NAMES[3] = {"grunt", "brute", "elite"};
static const long long TYPE_BOUNTY[3] = {10, 25, 40};
static const char *WEAPON_NAMES[3] = {"blade", "axe", "bow"};

bool isKnownType(const std::string &text) {
    for (int i = 0; i < 3; ++i) {
        if (text == TYPE_NAMES[i]) {
            return true;
        }
    }
    return false;
}

long long typeBase(const std::string &text) {
    for (int i = 0; i < 3; ++i) {
        if (text == TYPE_NAMES[i]) {
            return TYPE_BOUNTY[i];
        }
    }
    return 0;
}

int weaponIndex(const std::string &name) {
    for (int i = 0; i < 3; ++i) {
        if (name == WEAPON_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

Game makeGame() {
    Game game;
    game.started = false;
    game.wave = 0;
    game.maxWaves = 0;
    game.hp = 0;
    game.maxHp = 0;
    game.atk = START_ATK;
    game.score = 0;
    game.coins = 0;
    for (int i = 0; i < 3; ++i) {
        game.weapons[i] = 0;
    }
    return game;
}

void resetGame(Game &game, long long maxWaves, long long hp) {
    game.started = true;
    game.wave = 1;
    game.maxWaves = maxWaves;
    game.hp = hp;
    game.maxHp = hp;
    game.atk = START_ATK;
    game.score = 0;
    game.coins = START_COINS;
    game.enemies.clear();
    for (int i = 0; i < 3; ++i) {
        game.weapons[i] = 0;
    }
}

std::string modeOf(const Game &game) {
    if (!game.started) {
        return "idle";
    }
    if (game.hp <= 0) {
        return "dead";
    }
    return "active";
}

int findIndex(const Game &game, const std::string &eid) {
    for (size_t i = 0; i < game.enemies.size(); ++i) {
        if (game.enemies[i].eid == eid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Enemy *findEnemy(Game &game, const std::string &eid) {
    int index = findIndex(game, eid);
    if (index < 0) {
        return NULL;
    }
    return &game.enemies[static_cast<size_t>(index)];
}

bool addEnemy(Game &game, const Enemy &enemy) {
    if (static_cast<int>(game.enemies.size()) >= MAX_ENEMIES) {
        return false;
    }
    game.enemies.push_back(enemy);
    return true;
}

bool removeEnemyAt(Game &game, int index) {
    if (index < 0 || index >= static_cast<int>(game.enemies.size())) {
        return false;
    }
    game.enemies.erase(game.enemies.begin() + index);
    return true;
}

Snapshot capture(const Game &game) {
    Snapshot snap;
    snap.wave = game.wave;
    snap.hp = game.hp;
    snap.atk = game.atk;
    snap.score = game.score;
    snap.coins = game.coins;
    snap.enemies = game.enemies;
    for (int i = 0; i < 3; ++i) {
        snap.weapons[i] = game.weapons[i];
    }
    return snap;
}

void restoreGame(Game &game, const Snapshot &snap) {
    game.wave = snap.wave;
    game.hp = snap.hp;
    game.atk = snap.atk;
    game.score = snap.score;
    game.coins = snap.coins;
    game.enemies = snap.enemies;
    for (int i = 0; i < 3; ++i) {
        game.weapons[i] = snap.weapons[i];
    }
}
