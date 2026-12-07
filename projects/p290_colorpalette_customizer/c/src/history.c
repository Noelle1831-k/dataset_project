#include "app.h"

void history_record(Store *store) {
    Snapshot *snapshot;
    int index;
    if (store->history_count >= MAX_HISTORY) {
        memmove(&store->history[0], &store->history[1], sizeof(Snapshot) * (MAX_HISTORY - 1));
        store->history_count -= 1;
    }
    snapshot = &store->history[store->history_count];
    snapshot->count = store->count;
    for (index = 0; index < store->count; index += 1) {
        snapshot->palettes[index] = store->palettes[index];
    }
    store->history_count += 1;
}

int history_restore(Store *store) {
    Snapshot *snapshot;
    int index;
    if (store->history_count == 0) {
        return 0;
    }
    snapshot = &store->history[store->history_count - 1];
    store->count = snapshot->count;
    for (index = 0; index < store->count; index += 1) {
        store->palettes[index] = snapshot->palettes[index];
    }
    store->history_count -= 1;
    return 1;
}
