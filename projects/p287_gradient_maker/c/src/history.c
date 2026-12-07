#include "app.h"

void history_push(History *hist, const Store *store) {
    int slot;
    if (hist->count < HISTORY_LIMIT) {
        slot = (hist->start + hist->count) % HISTORY_LIMIT;
        store_snapshot(store, &hist->slots[slot]);
        hist->count += 1;
        return;
    }
    slot = hist->start;
    store_snapshot(store, &hist->slots[slot]);
    hist->start = (hist->start + 1) % HISTORY_LIMIT;
}

int history_undo(Store *store, History *hist, int k) {
    int done = 0;
    while (done < k && hist->count > 0) {
        int slot;
        hist->count -= 1;
        slot = (hist->start + hist->count) % HISTORY_LIMIT;
        store_restore(store, &hist->slots[slot]);
        done += 1;
    }
    return done;
}

void handle_undo(Store *store, History *hist, char **args, int argc, Out *out) {
    int k = 1;
    int rolled;
    if (argc > 1) {
        out_push(out, "ERR ARG");
        return;
    }
    if (argc == 1) {
        if (!parse_int(args[0], &k) || !in_range(k, 1, HISTORY_LIMIT)) {
            out_push(out, "ERR RANGE");
            return;
        }
    }
    rolled = history_undo(store, hist, k);
    out_pushf(out, "OK UNDO %d", rolled);
}
