#include "app.h"

void history_record(Store *store) {
    if (store->hist_count >= MAX_HISTORY) {
        memmove(&store->history[0], &store->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(State));
        store->hist_count = MAX_HISTORY - 1;
    }
    store_snapshot(store, &store->history[store->hist_count]);
    store->hist_count += 1;
}

int history_undo(Store *store, int steps) {
    if (steps <= 0) {
        return -1;
    }
    int available = store->hist_count;
    if (available == 0) {
        return 0;
    }
    int bounded = steps < MAX_HISTORY ? steps : MAX_HISTORY;
    int actual = bounded < available ? bounded : available;
    int position = available - actual;
    store_restore(store, &store->history[position]);
    store->hist_count = position;
    return actual;
}

int history_size(const Store *store) {
    return store->hist_count;
}
