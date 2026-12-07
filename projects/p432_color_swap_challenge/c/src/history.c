#include "app.h"

void push_snapshot(Game *game, const Snapshot *snap) {
    if (game->history_count >= MAX_HISTORY) {
        memmove(&game->history[0], &game->history[1],
                sizeof(Snapshot) * (MAX_HISTORY - 1));
        game->history_count = MAX_HISTORY - 1;
    }
    game->history[game->history_count] = *snap;
    game->history_count += 1;
}

void record_snapshot(Game *game) {
    Snapshot snap = snapshot_game(game);
    push_snapshot(game, &snap);
}

int history_depth(const Game *game) {
    return game->history_count;
}

bool has_undo(const Game *game) {
    return game->active && game->history_count > 0;
}

const char *undo_game(Game *game) {
    if (!game->active) {
        return "NOT_INITIALIZED";
    }
    if (game->history_count == 0) {
        return "NO_UNDO";
    }
    game->history_count -= 1;
    Snapshot snap = game->history[game->history_count];
    restore_game(game, &snap);
    return "";
}
