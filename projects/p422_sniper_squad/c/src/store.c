/* Entity containers, rifle table, output buffers and state initialization. */

#include "app.h"

const int RIFLE_COUNT = 4;
const Rifle RIFLES[4] = {
    {"M40", 72, 38, 700},
    {"AWM", 88, 62, 1300},
    {"SR25", 61, 29, 550},
    {"TAC50", 80, 75, 1600},
};

void game_init(Game *game) {
    memset(game, 0, sizeof(Game));
    game->ready = false;
    game->capacity = 0;
    game->base_xp = 0;
    game->shots = 0;
    game->hits = 0;
    game->score = 0;
    game->target_count = 0;
    game->hist_count = 0;
}

void lines_init(Lines *lines) {
    lines->count = 0;
}

void lines_add(Lines *lines, const char *fmt, ...) {
    if (lines->count >= MAX_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(lines->items[lines->count], MAX_LINE_LEN, fmt, args);
    va_end(args);
    lines->count += 1;
}

void lines_err(Lines *lines, const char *code) {
    lines_add(lines, "ERR %s", code);
}

int rifle_index(const char *name) {
    int i = 0;
    while (i < RIFLE_COUNT) {
        if (strcmp(RIFLES[i].name, name) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Target *find_target(Game *game, int id) {
    int i = 0;
    while (i < game->target_count) {
        if (game->targets[i].id == id) {
            return &game->targets[i];
        }
        i += 1;
    }
    return NULL;
}

bool add_target(Game *game, const Target *target) {
    if (game->target_count >= MAX_TARGET_STORE) {
        return false;
    }
    game->targets[game->target_count] = *target;
    game->target_count += 1;
    return true;
}

bool remove_target(Game *game, int id) {
    int i = 0;
    while (i < game->target_count) {
        if (game->targets[i].id == id) {
            int j = i;
            while (j + 1 < game->target_count) {
                game->targets[j] = game->targets[j + 1];
                j += 1;
            }
            game->target_count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

int alive_count(const Game *game) {
    int count = 0;
    int i = 0;
    while (i < game->target_count) {
        if (game->targets[i].hp > 0) {
            count += 1;
        }
        i += 1;
    }
    return count;
}

int killed_count(const Game *game) {
    return game->target_count - alive_count(game);
}

bool is_full(const Game *game) {
    return game->target_count >= game->capacity;
}
