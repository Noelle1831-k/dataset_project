#include "app.h"

void game_default(Game *game) {
    game->initialized = false;
    game->base = 100;
    game->energy = 0;
    game->ammo = 0;
    game->capacity = 0;
    game->active = 0;
    game->kills = 0;
    game->breaches = 0;
    game->score = 0;
    game->over = false;
}

void game_reset(Game *game, int energy, int ammo, int capacity) {
    game_default(game);
    game->initialized = true;
    game->energy = energy;
    game->ammo = ammo;
    game->capacity = capacity;
}

int game_find_index(const Game *game, const char *ident) {
    int index = 0;
    while (index < game->active) {
        if (strcmp(game->aliens[index].ident, ident) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool game_add(Game *game, const Alien *alien) {
    if (game->active >= MAX_ALIENS) {
        return false;
    }
    game->aliens[game->active] = *alien;
    game->active += 1;
    return true;
}

bool game_remove(Game *game, const char *ident) {
    int index = game_find_index(game, ident);
    if (index < 0) {
        return false;
    }
    int cursor = index;
    while (cursor + 1 < game->active) {
        game->aliens[cursor] = game->aliens[cursor + 1];
        cursor += 1;
    }
    game->active -= 1;
    return true;
}

int active_count(const Game *game) {
    return game->active;
}

int lane_count(const Game *game, int lane, const Alien **out) {
    int count = 0;
    int index = 0;
    while (index < game->active) {
        if (game->aliens[index].lane == lane) {
            out[count] = &game->aliens[index];
            count += 1;
        }
        index += 1;
    }
    return count;
}
