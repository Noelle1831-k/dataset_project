#include "app.h"

void history_record(History *history, const State *state, const char *action) {
    HistoryEntry *entry = NULL;
    if (history->count >= MAX_HISTORY) {
        int index = 0;
        for (index = 0; index + 1 < history->count; index += 1) {
            history->entries[index] = history->entries[index + 1];
        }
        history->count -= 1;
    }
    entry = &history->entries[history->count];
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    entry->snapshot = *state;
    history->count += 1;
}

int history_undo(History *history, char *action, State *restored) {
    HistoryEntry *entry = NULL;
    if (history->count <= 0) {
        action[0] = '\0';
        return 0;
    }
    entry = &history->entries[history->count - 1];
    snprintf(action, 16, "%s", entry->action);
    *restored = entry->snapshot;
    history->count -= 1;
    return 1;
}

void history_clear(History *history) {
    history->count = 0;
}
