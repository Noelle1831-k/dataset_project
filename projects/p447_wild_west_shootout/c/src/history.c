#include "app.h"

void history_clear(History *history) {
    history->depth = 0;
}

void history_push(History *history, const Game *game, const char *label) {
    int index = 0;
    if (history->depth >= MAX_HISTORY) {
        for (index = 1; index < history->depth; index += 1) {
            history->snapshots[index - 1] = history->snapshots[index];
        }
        history->depth -= 1;
    }
    history->snapshots[history->depth].game = *game;
    snprintf(history->snapshots[history->depth].label, sizeof(history->snapshots[history->depth].label), "%s", label);
    history->depth += 1;
}

int history_undo(History *history, Game *game, char *label, int label_size) {
    Snapshot snapshot;
    if (history->depth <= 0) {
        return 0;
    }
    history->depth -= 1;
    snapshot = history->snapshots[history->depth];
    *game = snapshot.game;
    snprintf(label, (size_t)label_size, "%s", snapshot.label);
    return 1;
}
