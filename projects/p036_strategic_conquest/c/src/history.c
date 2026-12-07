#include "app.h"

void history_clear(Game *game) {
    game->history_count = 0;
}

void history_push(Game *game) {
    if (game->history_count >= HISTORY_CAPACITY) {
        memmove(&game->history[0], &game->history[1],
                (size_t)(HISTORY_CAPACITY - 1) * sizeof(Snapshot));
        game->history_count = HISTORY_CAPACITY - 1;
    }
    Snapshot *snap = &game->history[game->history_count];
    snap->count = game->count;
    snap->empire_count = game->empire_count;
    snap->tick = game->tick;
    for (int i = 0; i < game->count; ++i) {
        snap->troops[i] = game->territories[i].troops;
        snap->owners[i] = game->territories[i].owner;
    }
    for (int i = 0; i < game->empire_count; ++i) {
        snap->gold[i] = game->empires[i].gold;
    }
    game->history_count += 1;
}

static void restore(Game *game, const Snapshot *snap) {
    if (game->count != snap->count) {
        game_reset(game, snap->count);
    }
    game->tick = snap->tick;
    for (int i = 0; i < snap->count; ++i) {
        game->territories[i].troops = snap->troops[i];
        game->territories[i].owner = snap->owners[i];
    }
    while (game->empire_count > snap->empire_count) {
        game->empire_count -= 1;
        game->empires[game->empire_count].name[0] = '\0';
        game->empires[game->empire_count].gold = 0;
    }
    for (int i = 0; i < game->empire_count; ++i) {
        game->empires[i].gold = snap->gold[i];
    }
    game->ready = true;
}

bool history_undo(Game *game, int steps) {
    if (game->history_count < steps) {
        return false;
    }
    for (int i = 0; i < steps; ++i) {
        Snapshot snap = game->history[game->history_count - 1];
        game->history_count -= 1;
        restore(game, &snap);
    }
    return true;
}
