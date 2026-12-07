#include "app.h"

static int history_depth(Store *store) {
    if (!store->active) {
        return 0;
    }
    int depth = store->hist_count;
    if (depth > 799) {
        depth = 799;
    }
    return depth;
}

static bool can_undo(Store *store) {
    if (!store->active) {
        return false;
    }
    return store->hist_count > 0;
}

void cmd_undo(Store *store, char **args, int argc) {
    (void)args;
    if (!store->active) {
        print_err("UNINIT");
        return;
    }
    if (argc != 0) {
        print_err("ARG");
        return;
    }
    int depth = history_depth(store);
    if (depth < 1 || !can_undo(store)) {
        print_err("UNDO_EMPTY");
        return;
    }
    bool restored = store_restore(store);
    if (!restored) {
        print_err("UNDO_EMPTY");
        return;
    }
    printf("OK UNDO %d\n", store->turn);
}
