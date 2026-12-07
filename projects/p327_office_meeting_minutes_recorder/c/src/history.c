#include "app.h"

void history_init(History *history) {
    history->depth = 0;
}

void history_record(History *history, const Catalog *catalog) {
    if (history->depth >= MAX_HISTORY) {
        memmove(&history->snapshots[0], &history->snapshots[1], (MAX_HISTORY - 1) * sizeof(Catalog));
        history->depth = MAX_HISTORY - 1;
    }
    history->snapshots[history->depth] = *catalog;
    history->depth += 1;
}

int history_undo(History *history, Catalog *restored) {
    if (history->depth <= 0) {
        return 0;
    }
    history->depth -= 1;
    *restored = history->snapshots[history->depth];
    return 1;
}

int history_depth(const History *history) {
    return history->depth;
}
