#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

void history_record(History *history, const PlannerState *state, int action) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->entries[0], &history->entries[1],
                sizeof(HistoryEntry) * (size_t)(history->count - 1));
        history->count -= 1;
    }
    history->entries[history->count].action = action;
    history->entries[history->count].state = *state;
    history->count += 1;
}

bool history_undo(History *history, PlannerState *state, int *action) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    int index = history->count;
    *state = history->entries[index].state;
    *action = history->entries[index].action;
    return true;
}

const char *history_label(int action) {
    if (action == ACTION_ADD) {
        return "ADD";
    }
    if (action == ACTION_PLAN) {
        return "PLAN";
    }
    return "NONE";
}
