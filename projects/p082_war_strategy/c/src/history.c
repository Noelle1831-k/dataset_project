#include "app.h"

int depth(const Game *game) {
    return game->hist_count;
}

void record(Game *game, const char *name) {
    if (depth(game) >= HISTORY_LIMIT) {
        for (int index = 1; index < HISTORY_LIMIT; index += 1) {
            game->hist[index - 1] = game->hist[index];
        }
        game->hist_count = HISTORY_LIMIT - 1;
    }
    snapshot_of(game, name, &game->hist[game->hist_count]);
    game->hist_count += 1;
}

bool undo(Game *game, char *name) {
    if (depth(game) == 0) {
        return false;
    }
    game->hist_count -= 1;
    strcpy(name, game->hist[game->hist_count].name);
    restore(game, &game->hist[game->hist_count]);
    return true;
}

void clear_history(Game *game) {
    while (depth(game) > 0) {
        game->hist_count -= 1;
    }
}
