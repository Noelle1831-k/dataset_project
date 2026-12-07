#include "app.h"

int history_depth(const Store *store) {
    return store->hist_len;
}

void cmd_undo(Store *store, char *out, int cap) {
    if (store->hist_len <= 0) {
        snprintf(out, (size_t)cap, "ERR NO_UNDO");
        return;
    }
    int restored = store_restore(store);
    snprintf(out, (size_t)cap, "OK UNDO %d", restored);
}

void history_trim(Store *store) {
    int index = 0;
    while (index + 1 < store->hist_len) {
        store->history[index] = store->history[index + 1];
        index += 1;
    }
    store->hist_len -= 1;
}

int history_peek_size(const Store *store) {
    if (store->hist_len <= 0) {
        return 0;
    }
    return store->history[store->hist_len - 1].count;
}
