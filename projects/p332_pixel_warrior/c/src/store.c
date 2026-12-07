#include "app.h"

static const char *TYPE_NAMES[3] = {"grunt", "brute", "elite"};
static const int TYPE_BOUNTY[3] = {10, 25, 40};
static const char *WEAPON_NAMES[3] = {"blade", "axe", "bow"};

void game_clear(Game *game) {
    game->started = false;
    game->wave = 0;
    game->max_waves = 0;
    game->hp = 0;
    game->max_hp = 0;
    game->atk = START_ATK;
    game->score = 0;
    game->coins = 0;
    game->enemy_count = 0;
    for (int i = 0; i < 3; ++i) {
        game->weapons[i] = 0;
    }
}

void game_init(Game *game, int max_waves_value, int hp_value) {
    game->started = true;
    game->wave = 1;
    game->max_waves = max_waves_value;
    game->hp = hp_value;
    game->max_hp = hp_value;
    game->atk = START_ATK;
    game->score = 0;
    game->coins = START_COINS;
    game->enemy_count = 0;
    for (int i = 0; i < 3; ++i) {
        game->weapons[i] = 0;
    }
}

const char *game_mode(const Game *game) {
    if (!game->started) {
        return "idle";
    }
    if (game->hp <= 0) {
        return "dead";
    }
    return "active";
}

bool is_known_type(const char *type) {
    for (int i = 0; i < 3; ++i) {
        if (strcmp(type, TYPE_NAMES[i]) == 0) {
            return true;
        }
    }
    return false;
}

int type_base(const char *type) {
    for (int i = 0; i < 3; ++i) {
        if (strcmp(type, TYPE_NAMES[i]) == 0) {
            return TYPE_BOUNTY[i];
        }
    }
    return 0;
}

int weapon_index(const char *name) {
    for (int i = 0; i < 3; ++i) {
        if (strcmp(name, WEAPON_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int find_index(const Game *game, const char *id) {
    for (int i = 0; i < game->enemy_count; ++i) {
        if (strcmp(game->enemies[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Enemy *find_enemy(Game *game, const char *id) {
    int index = find_index(game, id);
    if (index < 0) {
        return NULL;
    }
    return &game->enemies[index];
}

bool add_enemy(Game *game, const Enemy *enemy) {
    if (game->enemy_count >= MAX_ENEMIES) {
        return false;
    }
    game->enemies[game->enemy_count] = *enemy;
    game->enemy_count += 1;
    return true;
}

bool remove_enemy_at(Game *game, int index) {
    if (index < 0 || index >= game->enemy_count) {
        return false;
    }
    if (index < game->enemy_count - 1) {
        int moved = game->enemy_count - index - 1;
        memmove(&game->enemies[index], &game->enemies[index + 1],
                sizeof(Enemy) * (size_t)moved);
    }
    game->enemy_count -= 1;
    return true;
}

void capture_state(const Game *game, Snapshot *snap) {
    snap->wave = game->wave;
    snap->hp = game->hp;
    snap->atk = game->atk;
    snap->score = game->score;
    snap->coins = game->coins;
    snap->enemy_count = game->enemy_count;
    memcpy(snap->enemies, game->enemies, sizeof(Enemy) * (size_t)game->enemy_count);
    for (int i = 0; i < 3; ++i) {
        snap->weapons[i] = game->weapons[i];
    }
}

void restore_state(Game *game, const Snapshot *snap) {
    game->wave = snap->wave;
    game->hp = snap->hp;
    game->atk = snap->atk;
    game->score = snap->score;
    game->coins = snap->coins;
    game->enemy_count = snap->enemy_count;
    memcpy(game->enemies, snap->enemies, sizeof(Enemy) * (size_t)snap->enemy_count);
    for (int i = 0; i < 3; ++i) {
        game->weapons[i] = snap->weapons[i];
    }
}
