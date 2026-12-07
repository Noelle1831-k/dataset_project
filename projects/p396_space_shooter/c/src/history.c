#include "app.h"

void history_clear(History *history) {
    history->head = 0;
    history->count = 0;
}

int history_depth(const History *history) {
    return history->count;
}

void history_record(History *history, const Game *game) {
    if (history->count < MAX_HISTORY) {
        int idx = (history->head + history->count) % MAX_HISTORY;
        take_snapshot(game, &history->snaps[idx]);
        history->count += 1;
        return;
    }
    take_snapshot(game, &history->snaps[history->head]);
    history->head = (history->head + 1) % MAX_HISTORY;
}

bool history_undo(History *history, Game *game) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    int idx = (history->head + history->count) % MAX_HISTORY;
    load_snapshot(game, &history->snaps[idx]);
    return true;
}

void handle_undo(Game *game, History *history, const Tokens *tokens) {
    if (tokens->overflow || tokens->count != 1) {
        print_err("ARGS");
        return;
    }
    if (!history_undo(history, game)) {
        print_err("NOUNDO");
        return;
    }
    printf("OK UNDO %d\n", history_depth(history));
}
