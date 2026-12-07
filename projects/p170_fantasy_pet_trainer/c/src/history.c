#include "app.h"

int history_available(const Game *game) {
    return game->history_count;
}

int history_record(Game *game) {
    if (game->history_count >= MAX_HISTORY) {
        memmove(&game->history[0], &game->history[1],
                sizeof(Snapshot) * (MAX_HISTORY - 1));
        game->history_count -= 1;
    }
    Snapshot *snapshot = &game->history[game->history_count];
    game_capture(game, snapshot);
    game->history_count += 1;
    return game->history_count;
}

bool history_can_undo(const Game *game, int steps) {
    if (steps < 1 || steps > MAX_HISTORY) {
        return false;
    }
    return history_available(game) >= steps;
}

bool history_undo(Game *game, int steps) {
    if (!history_can_undo(game, steps)) {
        return false;
    }
    Snapshot snapshot;
    for (int i = 0; i < steps; i += 1) {
        game->history_count -= 1;
        snapshot = game->history[game->history_count];
    }
    game_restore(game, &snapshot);
    return true;
}
