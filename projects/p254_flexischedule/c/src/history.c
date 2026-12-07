#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
}

void history_push(History *hist, const char *cmd, const Store *store) {
    if (hist->count >= MAX_HIST) {
        int i = 0;
        while (i + 1 < hist->count) {
            hist->entries[i] = hist->entries[i + 1];
            i += 1;
        }
        hist->count -= 1;
    }
    HistEntry *entry = &hist->entries[hist->count];
    strncpy(entry->cmd, cmd, 15);
    entry->cmd[15] = '\0';
    store_snapshot(store, &entry->snap);
    hist->count += 1;
}

int history_empty(const History *hist) {
    return hist->count == 0;
}

int history_undo(History *hist, Store *store, char *label) {
    if (history_empty(hist)) {
        return 0;
    }
    hist->count -= 1;
    HistEntry *entry = &hist->entries[hist->count];
    strncpy(label, entry->cmd, 15);
    label[15] = '\0';
    store_restore(store, &entry->snap);
    return 1;
}

int history_depth(const History *hist) {
    return hist->count;
}
