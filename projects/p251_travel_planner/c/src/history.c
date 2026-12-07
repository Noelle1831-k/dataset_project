#include "app.h"

void record_mutation(Store *store, const char *op, const Leg *before, const Leg *after) {
    if (store->hist_count >= HISTORY_LIMIT) {
        memmove(&store->history[0], &store->history[1],
                sizeof(HistEntry) * (size_t)(HISTORY_LIMIT - 1));
        store->hist_count = HISTORY_LIMIT - 1;
    }
    HistEntry *entry = &store->history[store->hist_count];
    memset(entry, 0, sizeof(HistEntry));
    copy_text(entry->op, sizeof(entry->op), op);
    entry->before.present = before != NULL;
    if (before != NULL) {
        entry->before.leg = *before;
    }
    entry->after.present = after != NULL;
    if (after != NULL) {
        entry->after.leg = *after;
    }
    store->hist_count += 1;
}

void cmd_undo(Store *store, char tokens[][TOKEN_MAX], int argc) {
    (void)tokens;
    if (argc != 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (store->hist_count == 0) {
        printf("ERR NO_UNDO\n");
        return;
    }
    store->hist_count -= 1;
    HistEntry entry = store->history[store->hist_count];
    const Leg *live = entry.after.present ? &entry.after.leg : &entry.before.leg;
    if (strcmp(entry.op, "ADD") == 0) {
        store_drop(store, live->id);
    } else {
        store_put(store, &entry.before.leg);
    }
    printf("OK UNDO %s %s\n", entry.op, live->id);
}
