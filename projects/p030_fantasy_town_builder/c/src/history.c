#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

int history_push(History *history, const Town *town) {
    if (history->count >= MAX_HISTORY) {
        int index = 1;
        while (index < MAX_HISTORY) {
            history->snapshots[index - 1] = history->snapshots[index];
            index += 1;
        }
        history->count = MAX_HISTORY - 1;
    }
    history->snapshots[history->count] = *town;
    history->count += 1;
    return 1;
}

int history_undo(History *history, Town *restored) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *restored = history->snapshots[history->count];
    return 1;
}

int history_depth(const History *history) {
    return history->count;
}
