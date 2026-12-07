#include "app.h"

void history_record(Game *game, const Snapshot *saved) {
    Snapshot copy;
    if (saved == NULL) {
        copy = snapshot_game(game);
    } else {
        copy = *saved;
    }
    if (game->history.count == UNDO_LIMIT) {
        for (int index = 1; index < UNDO_LIMIT; ++index) {
            game->history.items[index - 1] = game->history.items[index];
        }
        game->history.count -= 1;
    }
    game->history.items[game->history.count] = copy;
    game->history.count += 1;
}

int history_undo(Game *game, Snapshot *restored) {
    if (game->history.count == 0) {
        return 0;
    }
    game->history.count -= 1;
    *restored = game->history.items[game->history.count];
    restore_game(game, restored);
    return 1;
}

int can_undo(const Game *game) {
    return game->history.count > 0;
}
