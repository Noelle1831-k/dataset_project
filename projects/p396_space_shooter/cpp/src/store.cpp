#include "app.hpp"

using namespace std;

Game make_game() {
    Game game;
    game.initialized = false;
    game.level = 0;
    game.hp = 0;
    game.max_hp = 0;
    game.weapon = 0;
    game.shield = 0;
    game.engine = 0;
    game.credits = 0;
    game.kills = 0;
    game.shots = 0;
    return game;
}

int base_hp(int kind, int level) {
    if (kind == 0) {
        return 10 + level * 2;
    }
    if (kind == 1) {
        return 30 + level * 3;
    }
    return 200 + level * 20;
}

int base_bounty(int kind, int level) {
    if (kind == 0) {
        return 5 + level;
    }
    if (kind == 1) {
        return 12 + level * 2;
    }
    return 80 + level * 5;
}

int setup_level(Game &game, int level) {
    game.initialized = true;
    game.level = level;
    game.max_hp = 100 + 50 * level;
    game.hp = game.max_hp;
    game.weapon = 1;
    game.shield = 0;
    game.engine = 1;
    game.credits = 100 + 25 * level;
    game.kills = 0;
    game.shots = 0;
    game.enemies.clear();
    int count = 4 + level / 3;
    if (count > 10) {
        count = 10;
    }
    for (int i = 0; i < count; i += 1) {
        int kind = 0;
        if (level >= 3 && i == 0) {
            kind = 2;
        } else if (i % 3 == 1) {
            kind = 1;
        }
        Enemy enemy;
        enemy.id = "E" + to_string(i + 1);
        enemy.kind = kind;
        enemy.x = (level * 7 + i * 13) % 41 - 20;
        enemy.y = (level * 5 + i * 11) % 31 - 15;
        enemy.hp = base_hp(kind, level);
        enemy.bounty = base_bounty(kind, level);
        enemy.alive = true;
        game.enemies.push_back(enemy);
    }
    return count;
}

Enemy *find_enemy(Game &game, const string &eid) {
    for (size_t i = 0; i < game.enemies.size(); i += 1) {
        if (game.enemies[i].id == eid) {
            return &game.enemies[i];
        }
    }
    return NULL;
}

vector<Enemy *> alive_enemies(Game &game) {
    vector<Enemy *> result;
    for (size_t i = 0; i < game.enemies.size(); i += 1) {
        if (game.enemies[i].alive) {
            result.push_back(&game.enemies[i]);
        }
    }
    return result;
}

int alive_count(const Game &game) {
    int total = 0;
    for (size_t i = 0; i < game.enemies.size(); i += 1) {
        if (game.enemies[i].alive) {
            total += 1;
        }
    }
    return total;
}

int threat(const Enemy &enemy) {
    return enemy.hp * 10 + enemy.bounty * 5 + KIND_WEIGHT[enemy.kind];
}

void take_snapshot(const Game &game, Game &out) {
    out = game;
}

void load_snapshot(Game &game, const Game &snap) {
    game = snap;
}
