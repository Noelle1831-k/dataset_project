#include "app.h"

void hist_init(History *hist) {
    hist->depth = 0;
}

void hist_push(History *hist, const Store *store) {
    int i = 0;
    if (hist->depth >= MAX_HISTORY) {
        for (i = 1; i < MAX_HISTORY; i += 1) {
            hist->snaps[i - 1] = hist->snaps[i];
        }
        hist->depth = MAX_HISTORY - 1;
    }
    hist->snaps[hist->depth] = *store;
    hist->depth += 1;
}

bool hist_undo(History *hist, Store *store) {
    if (hist->depth <= 0) {
        return false;
    }
    hist->depth -= 1;
    *store = hist->snaps[hist->depth];
    return true;
}

void cmd_undo(Store *store, History *hist) {
    if (!hist_undo(hist, store)) {
        printf("ERR UNDO_EMPTY\n");
        return;
    }
    printf("OK UNDO\n");
}
