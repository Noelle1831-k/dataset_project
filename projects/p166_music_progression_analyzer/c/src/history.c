#include "app.h"

void hist_record(History *hist, const char *tid, const Track *snapshot) {
    if (hist->count >= MAX_HISTORY) {
        int i = 0;
        while (i + 1 < hist->count) {
            hist->entries[i] = hist->entries[i + 1];
            i += 1;
        }
        hist->count -= 1;
    }
    HistoryEntry *entry = &hist->entries[hist->count];
    memset(entry, 0, sizeof(HistoryEntry));
    memcpy(entry->tid, tid, ID_MAX);
    if (snapshot != NULL) {
        entry->has_snapshot = 1;
        track_copy(&entry->snapshot, snapshot);
    }
    hist->count += 1;
}

int hist_rollback(History *hist, Store *store, int count) {
    int applied = 0;
    while (applied < count && hist->count > 0) {
        hist->count -= 1;
        HistoryEntry *entry = &hist->entries[hist->count];
        if (entry->has_snapshot) {
            store_restore(store, entry->tid, 1, &entry->snapshot);
        } else {
            store_restore(store, entry->tid, 0, NULL);
        }
        applied += 1;
    }
    return applied;
}

void cmd_undo(Store *store, History *hist, char tokens[][TOKEN_MAX], int count) {
    if (count - 1 > 1) {
        printf("ERR ARG\n");
        return;
    }
    long long steps = 1;
    if (count - 1 == 1) {
        if (!parse_int_strict(tokens[1], &steps)) {
            printf("ERR ARG\n");
            return;
        }
        if (steps < 1 || steps > 64) {
            printf("ERR ARG\n");
            return;
        }
    }
    if (hist->count == 0) {
        printf("ERR NOHIST\n");
        return;
    }
    int applied = hist_rollback(hist, store, (int)steps);
    printf("OK UNDO %d %d\n", applied, hist->count);
}
