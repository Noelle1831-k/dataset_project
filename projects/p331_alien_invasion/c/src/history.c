#include "app.h"

void stack_init(UndoStack *stack) {
    stack->count = 0;
}

void stack_clear(UndoStack *stack) {
    stack->count = 0;
}

void stack_capture(const Game *game, Snapshot *snapshot) {
    snapshot->base = game->base;
    snapshot->energy = game->energy;
    snapshot->ammo = game->ammo;
    snapshot->capacity = game->capacity;
    snapshot->active = game->active;
    snapshot->kills = game->kills;
    snapshot->breaches = game->breaches;
    snapshot->score = game->score;
    snapshot->over = game->over;
    int index = 0;
    while (index < game->active) {
        snapshot->aliens[index] = game->aliens[index];
        index += 1;
    }
}

void stack_push(UndoStack *stack, const Snapshot *snapshot) {
    if (stack->count >= MAX_SNAPSHOTS) {
        int index = 0;
        while (index + 1 < stack->count) {
            stack->items[index] = stack->items[index + 1];
            index += 1;
        }
        stack->count -= 1;
    }
    stack->items[stack->count] = *snapshot;
    stack->count += 1;
}

bool stack_undo(UndoStack *stack, Game *game) {
    if (stack->count <= 0) {
        return false;
    }
    stack->count -= 1;
    Snapshot snapshot = stack->items[stack->count];
    game->base = snapshot.base;
    game->energy = snapshot.energy;
    game->ammo = snapshot.ammo;
    game->capacity = snapshot.capacity;
    game->active = snapshot.active;
    game->kills = snapshot.kills;
    game->breaches = snapshot.breaches;
    game->score = snapshot.score;
    game->over = snapshot.over;
    int index = 0;
    while (index < snapshot.active) {
        game->aliens[index] = snapshot.aliens[index];
        index += 1;
    }
    return true;
}

int stack_depth(const UndoStack *stack) {
    return stack->count;
}

bool undo_cmd(UndoStack *stack, Game *game, char *out, size_t out_size) {
    if (!stack_undo(stack, game)) {
        snprintf(out, out_size, "ERR HIST");
        return false;
    }
    snprintf(out, out_size, "OK UNDO depth=%d", stack_depth(stack));
    return true;
}
