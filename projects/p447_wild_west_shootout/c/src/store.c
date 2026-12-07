#include "app.h"

void game_init(Game *game, int capacity, const char *mode) {
    int index = 0;
    game->active = capacity > 0;
    game->capacity = capacity;
    strcpy(game->mode, mode);
    game->count = 0;
    game->shots = 0;
    game->hits = 0;
    game->misses = 0;
    game->kills = 0;
    game->civilian_hits = 0;
    for (index = 0; index < MAX_FIGHTERS; index += 1) {
        game->fighters[index].id = 0;
        game->fighters[index].role[0] = '\0';
        game->fighters[index].hp = 0;
        game->fighters[index].ammo = 0;
        game->fighters[index].power = 0;
        game->fighters[index].score = 0;
    }
}

Fighter *game_find(Game *game, int ident) {
    int index = 0;
    for (index = 0; index < game->count; index += 1) {
        if (game->fighters[index].id == ident) {
            return &game->fighters[index];
        }
    }
    return NULL;
}

int game_insert(Game *game, int ident, const char *role, int hp, int ammo, int power) {
    Fighter *fighter = NULL;
    if (!game->active || game->count >= game->capacity) {
        return 0;
    }
    fighter = &game->fighters[game->count];
    fighter->id = ident;
    strcpy(fighter->role, role);
    fighter->hp = hp;
    fighter->ammo = ammo;
    fighter->power = power;
    fighter->score = 0;
    game->count += 1;
    return 1;
}

int game_remove(Game *game, int ident) {
    int index = 0;
    int shift = 0;
    for (index = 0; index < game->count; index += 1) {
        if (game->fighters[index].id == ident) {
            for (shift = index; shift < game->count - 1; shift += 1) {
                game->fighters[shift] = game->fighters[shift + 1];
            }
            game->count -= 1;
            return 1;
        }
    }
    return 0;
}

int game_count(const Game *game) {
    return game->count;
}

int game_role_count(const Game *game, const char *role) {
    int index = 0;
    int total = 0;
    for (index = 0; index < game->count; index += 1) {
        if (strcmp(game->fighters[index].role, role) == 0) {
            total += 1;
        }
    }
    return total;
}
