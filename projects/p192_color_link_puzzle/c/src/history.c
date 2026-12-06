#include "app.h"

void history_record(Game *game) {
    int i = 0;
    if (game->history_count >= MAX_HISTORY) {
        for (i = 1; i < game->history_count; i += 1) {
            game->history[i - 1] = game->history[i];
        }
        game->history_count -= 1;
    }
    game_snapshot(game, &game->history[game->history_count]);
    game->history_count += 1;
}

void history_undo(Game *game, int argc) {
    Snapshot snap;
    if (argc != 1) {
        print_error("ARGS");
        return;
    }
    if (!game->initialized) {
        print_error("NOSTATE");
        return;
    }
    if (game->history_count == 0) {
        print_error("UNDO_EMPTY");
        return;
    }
    game->history_count -= 1;
    snap = game->history[game->history_count];
    game_restore(game, &snap);
    printf("OK UNDO %d %d %d\n", game->score, game->moves, game->links);
}
