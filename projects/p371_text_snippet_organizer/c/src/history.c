#include "app.h"

void hist_record(History *hist, const char *op, const char *sid, const Item *before) {
    if (hist->count >= MAX_HISTORY) {
        for (int i = 1; i < hist->count; i++) {
            hist->entries[i - 1] = hist->entries[i];
        }
        hist->count--;
    }
    HistEntry *entry = &hist->entries[hist->count];
    memset(entry, 0, sizeof(HistEntry));
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    snprintf(entry->id, sizeof(entry->id), "%s", sid);
    entry->has_before = 0;
    if (before != NULL) {
        entry->has_before = 1;
        entry->before = *before;
    }
    hist->count++;
}

void op_undo(Store *st, History *hist) {
    if (hist->count == 0) {
        printf("ERR NOHIST\n");
        return;
    }
    HistEntry entry = hist->entries[hist->count - 1];
    hist->count--;
    if (strcmp(entry.op, "ADD") == 0) {
        store_drop(st, entry.id);
        printf("OK UNDO ADD %d\n", store_count(st));
        return;
    }
    if (!entry.has_before) {
        printf("ERR NOHIST\n");
        return;
    }
    store_put(st, &entry.before);
    if (strcmp(entry.op, "DEL") == 0) {
        printf("OK UNDO DEL %s %d\n", entry.before.id, store_count(st));
        return;
    }
    printf("OK UNDO %s %s\n", entry.op, entry.before.id);
}
