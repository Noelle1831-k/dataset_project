#include "app.h"

Snapshot make_snapshot(const Game *game) {
    Snapshot saved;
    saved.level = game->level;
    saved.row = game->row;
    saved.col = game->col;
    saved.ticks = game->ticks;
    saved.moves = game->moves;
    saved.completed = game->completed;
    saved.active = game->active;
    saved.run_count = game->run_count;
    return saved;
}

void restore_snapshot(Game *game, const Snapshot *saved) {
    game->level = saved->level;
    game->row = saved->row;
    game->col = saved->col;
    game->ticks = saved->ticks;
    game->moves = saved->moves;
    game->completed = saved->completed;
    game->active = saved->active;
    if (game->run_count > saved->run_count) {
        game->run_count = saved->run_count;
    }
}

void history_push(Game *game) {
    if (game->history_count >= HISTORY_CAPACITY) {
        memmove(&game->history[0], &game->history[1],
                sizeof(Snapshot) * (HISTORY_CAPACITY - 1));
        game->history_count = HISTORY_CAPACITY - 1;
    }
    game->history[game->history_count] = make_snapshot(game);
    game->history_count += 1;
}

int history_depth(const Game *game) {
    return game->history_count;
}

int history_undo(Game *game) {
    if (game->history_count <= 0) {
        return 0;
    }
    Snapshot saved = game->history[game->history_count - 1];
    game->history_count -= 1;
    restore_snapshot(game, &saved);
    return 1;
}

void history_clear(Game *game) {
    if (game->history_count == 0) {
        return;
    }
    game->history_count = 0;
}
