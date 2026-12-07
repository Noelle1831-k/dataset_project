#include "common.h"

void reg_reset(GameState *game, i64 maxhp, i64 focus) {
    memset(game->rooms, 0, sizeof(game->rooms));
    game->nrooms = 0;
    game->maxhp = maxhp;
    game->focus_cap = focus;
    game->hp = maxhp;
    game->focus = focus;
    game->score = 0;
    game->turns = 0;
    game->initialized = 1;
}

int reg_is_full(const GameState *game) {
    return game->nrooms >= MAX_ROOMS;
}

Room *reg_find(GameState *game, const char *rid) {
    if (rid == NULL) {
        return NULL;
    }
    for (int i = 0; i < game->nrooms; ++i) {
        if (strcmp(game->rooms[i].id, rid) == 0) {
            return &game->rooms[i];
        }
    }
    return NULL;
}

int reg_add(GameState *game, const Room *room) {
    if (game->nrooms >= MAX_ROOMS || reg_find(game, room->id) != NULL) {
        return 0;
    }
    game->rooms[game->nrooms] = *room;
    game->nrooms += 1;
    return 1;
}

void reg_counts(const GameState *game, i64 *solved, i64 *open_rooms, i64 *locked) {
    *solved = 0;
    *open_rooms = 0;
    *locked = 0;
    for (int i = 0; i < game->nrooms; ++i) {
        const int state = game->rooms[i].state;
        if (state == ROOM_SOLVED) {
            *solved += 1;
        } else if (state == ROOM_OPEN) {
            *open_rooms += 1;
        } else {
            *locked += 1;
        }
    }
}
