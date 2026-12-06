#include "app.h"

void clear_history(History *history) {
    history->count = 0;
}

void push_snapshot(History *history, const Colony *colony) {
    int index;
    if (history->count >= MAX_HISTORY) {
        for (index = 1; index < MAX_HISTORY; index += 1) {
            history->snapshots[index - 1] = history->snapshots[index];
        }
        history->count = MAX_HISTORY - 1;
    }
    history->snapshots[history->count] = *colony;
    history->count += 1;
}

int restore_snapshot(History *history, Colony *out) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->snapshots[history->count];
    return 1;
}

void format_undo(const Colony *colony, const History *history, char *out, size_t cap) {
    snprintf(out, cap, "UNDO turn=%lld structures=%d depth=%d",
        colony->turn, colony->nstructs, history->count);
}
