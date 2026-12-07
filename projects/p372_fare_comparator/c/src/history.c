#include "app.h"

const char *history_record(History *history, const char *kind, const char *id, const Plan *plan) {
    if (history->count >= MAX_HISTORY) {
        int i = 0;
        while (i + 1 < history->count) {
            history->entries[i] = history->entries[i + 1];
            i += 1;
        }
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    memset(entry, 0, sizeof(HistoryEntry));
    strncpy(entry->kind, kind, 7);
    entry->kind[7] = '\0';
    strncpy(entry->id, id, MAX_ID);
    entry->id[MAX_ID] = '\0';
    if (plan != NULL) {
        entry->has_plan = true;
        entry->plan = *plan;
    }
    history->count += 1;
    return NULL;
}

const char *history_undo(Store *store, History *history, long long steps) {
    if (steps < 1 || steps > MAX_HISTORY) {
        return "RANGE";
    }
    if (history->count < steps) {
        return "UNDO_RANGE";
    }
    long long restored = 0;
    while (restored < steps) {
        history->count -= 1;
        HistoryEntry *entry = &history->entries[history->count];
        if (strcmp(entry->kind, "ADD") == 0) {
            remove_plan(store, entry->id);
        } else if (strcmp(entry->kind, "TRIP") == 0) {
            remove_trip(store, entry->id);
        } else if (strcmp(entry->kind, "UPDATE") == 0 || strcmp(entry->kind, "DEL") == 0) {
            if (entry->has_plan) {
                put_plan(store, &entry->plan);
            }
        }
        restored += 1;
    }
    return NULL;
}

const char *parse_undo(char *tokens[], int count, long long *steps) {
    *steps = 1;
    if (count == 1) {
        return NULL;
    }
    if (count != 2) {
        return "ARGS";
    }
    long long value = 0;
    if (!parse_ll(tokens[1], 1, MAX_HISTORY, &value)) {
        return "RANGE";
    }
    *steps = value;
    return NULL;
}
