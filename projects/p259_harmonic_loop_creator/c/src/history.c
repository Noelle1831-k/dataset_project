#include "app.h"

void hist_push(Store *store) {
    if (store->hist_count >= MAX_HISTORY) {
        for (int index = 1; index < MAX_HISTORY; index += 1) {
            store->history[index - 1] = store->history[index];
        }
        store->hist_count = MAX_HISTORY - 1;
    }
    store_snapshot(store, &store->history[store->hist_count]);
    store->hist_count += 1;
}

int hist_depth(Store *store) {
    return store->hist_count;
}

void cmd_undo(Store *store, char tokens[][TOKEN_MAX], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (store->hist_count <= 0) {
        printf("ERR EMPTY\n");
        return;
    }
    store->hist_count -= 1;
    Snapshot snap = store->history[store->hist_count];
    store_restore(store, &snap);
    printf("OK UNDO %d\n", store->hist_count);
}
