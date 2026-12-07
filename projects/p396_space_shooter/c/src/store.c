#include "app.h"

const int KIND_WEIGHT[3] = {0, 20, 100};
const char *const KIND_NAMES[3] = {"DRONE", "TURRET", "BOSS"};

void game_init_empty(Game *game) {
    memset(game, 0, sizeof(Game));
    game->initialized = false;
    game->enemy_count = 0;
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

int setup_level(Game *game, int level) {
    game->initialized = true;
    game->level = level;
    game->max_hp = 100 + 50 * level;
    game->hp = game->max_hp;
    game->weapon = 1;
    game->shield = 0;
    game->engine = 1;
    game->credits = 100 + 25 * level;
    game->kills = 0;
    game->shots = 0;
    game->enemy_count = 0;
    int count = 4 + level / 3;
    if (count > 10) {
        count = 10;
    }
    int i = 0;
    while (i < count) {
        int kind = 0;
        if (level >= 3 && i == 0) {
            kind = 2;
        } else if (i % 3 == 1) {
            kind = 1;
        }
        Enemy *enemy = &game->enemies[game->enemy_count];
        snprintf(enemy->id, sizeof(enemy->id), "E%d", i + 1);
        enemy->kind = kind;
        enemy->x = (level * 7 + i * 13) % 41 - 20;
        enemy->y = (level * 5 + i * 11) % 31 - 15;
        enemy->hp = base_hp(kind, level);
        enemy->bounty = base_bounty(kind, level);
        enemy->alive = true;
        game->enemy_count += 1;
        i += 1;
    }
    return count;
}

Enemy *find_enemy(Game *game, const char *eid) {
    int i = 0;
    while (i < game->enemy_count) {
        if (strcmp(game->enemies[i].id, eid) == 0) {
            return &game->enemies[i];
        }
        i += 1;
    }
    return NULL;
}

int alive_count(const Game *game) {
    int total = 0;
    int i = 0;
    while (i < game->enemy_count) {
        if (game->enemies[i].alive) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int threat(const Enemy *enemy) {
    return enemy->hp * 10 + enemy->bounty * 5 + KIND_WEIGHT[enemy->kind];
}

void take_snapshot(const Game *game, Game *out) {
    *out = *game;
}

void load_snapshot(Game *game, const Game *snap) {
    *game = *snap;
}
