#include "app.h"

int record_snapshot(Game *game, const char *action) {
    if (game->undo_count >= game->undo_cap) {
        int next_cap = game->undo_cap == 0 ? 16 : game->undo_cap * 2;
        Snapshot *next_stack = realloc(game->undo_stack,
            (size_t)next_cap * sizeof(Snapshot));
        if (next_stack == NULL) {
            return 0;
        }
        game->undo_stack = next_stack;
        game->undo_cap = next_cap;
    }
    Snapshot *snap = &game->undo_stack[game->undo_count];
    strncpy(snap->action, action, ACTION_LEN - 1);
    snap->action[ACTION_LEN - 1] = '\0';
    snap->piece_count = game->piece_count;
    for (int index = 0; index < game->piece_count; ++index) {
        snap->pieces[index] = game->pieces[index];
    }
    game->undo_count += 1;
    return 1;
}

int history_size(const Game *game) {
    return game->undo_count;
}

const char *last_action(const Game *game) {
    if (game->undo_count == 0) {
        return "NONE";
    }
    return game->undo_stack[game->undo_count - 1].action;
}

void undo_count(Game *game, int count, char *out, size_t cap) {
    if (count < 1 || count > game->undo_count) {
        snprintf(out, cap, "ERR UNDO_EMPTY");
        return;
    }
    for (int step = 0; step < count; ++step) {
        Snapshot *snap = &game->undo_stack[game->undo_count - 1];
        game->piece_count = snap->piece_count;
        for (int index = 0; index < snap->piece_count; ++index) {
            game->pieces[index] = snap->pieces[index];
        }
        game->undo_count -= 1;
    }
    snprintf(out, cap, "OK UNDO");
}

void clear_history(Game *game) {
    free(game->undo_stack);
    game->undo_stack = NULL;
    game->undo_count = 0;
    game->undo_cap = 0;
}
