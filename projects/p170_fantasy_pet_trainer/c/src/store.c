#include "app.h"

void game_init(Game *game) {
    game->count = 0;
    game->history_count = 0;
    memset(game->pets, 0, sizeof(game->pets));
    memset(game->history, 0, sizeof(game->history));
}

Pet *game_find(Game *game, const char *pet_id) {
    for (int i = 0; i < game->count; i += 1) {
        if (strcmp(game->pets[i].pet_id, pet_id) == 0) {
            return &game->pets[i];
        }
    }
    return NULL;
}

bool game_has_room(const Game *game) {
    return game->count < MAX_PETS;
}

Pet *game_new(Game *game) {
    if (!game_has_room(game)) {
        return NULL;
    }
    Pet *pet = &game->pets[game->count];
    game->count += 1;
    memset(pet, 0, sizeof(Pet));
    return pet;
}

int game_collect(Game *game, Pet **items) {
    for (int i = 0; i < game->count; i += 1) {
        items[i] = &game->pets[i];
    }
    return game->count;
}

int game_capture(const Game *game, Snapshot *snapshot) {
    snapshot->count = game->count;
    for (int i = 0; i < game->count; i += 1) {
        snapshot->pets[i] = game->pets[i];
    }
    return snapshot->count;
}

void game_restore(Game *game, const Snapshot *snapshot) {
    game->count = snapshot->count;
    for (int i = 0; i < snapshot->count; i += 1) {
        game->pets[i] = snapshot->pets[i];
    }
}
