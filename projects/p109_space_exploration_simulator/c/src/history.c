#include "app.h"

void push_history(Game *game) {
    if (game->past_count >= MAX_UNDO) {
        for (int i = 1; i < game->past_count; i += 1) {
            game->past[i - 1] = game->past[i];
        }
        game->past_count -= 1;
    }
    if (game->past_count >= game->past_cap) {
        int next = game->past_cap == 0 ? 8 : game->past_cap * 2;
        if (next > MAX_UNDO) {
            next = MAX_UNDO;
        }
        Snapshot *grown = (Snapshot *)realloc(game->past, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return;
        }
        game->past = grown;
        game->past_cap = next;
    }
    take_snapshot(game, &game->past[game->past_count]);
    game->past_count += 1;
}

void cmd_undo(Game *game, char *out, size_t cap) {
    if (!game->ready) {
        snprintf(out, cap, "ERR STATE");
        return;
    }
    if (game->past_count == 0) {
        snprintf(out, cap, "ERR HISTORY");
        return;
    }
    Snapshot snap = game->past[game->past_count - 1];
    game->past_count -= 1;
    restore_snapshot(game, &snap);
    snprintf(out, cap, "OK UNDO tick=%d credits=%lld ships=%d colonies=%d",
             game->tick, game->credits, game->ship_count, game->colony_count);
}
