#include "app.h"

int undo_steps(Store *store, int steps) {
    int applied = 0;
    int limit = steps < MAX_HISTORY ? steps : MAX_HISTORY;
    while (applied < limit && store_history_size(store) > 0) {
        Snapshot *entry = &store->history[store->hist_count - 1];
        store->hist_count -= 1;
        store_restore(store, entry);
        applied += 1;
    }
    return applied;
}

void handle_undo(Store *store, char *args[], int argc, OutBuf *out) {
    int steps = 0;
    const char *code = NULL;
    int applied = 0;
    if (argc != 1) {
        out_err(out, "ARGS");
        return;
    }
    code = parse_in_range(args[0], 1, 1000, &steps);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    applied = undo_steps(store, steps);
    out_addf(out, "UNDO %d %d", applied, store_history_size(store));
}
