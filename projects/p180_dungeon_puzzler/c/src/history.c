#include "app.h"

void history_clear(History *hist) {
    while (hist->size > 0) {
        hist->size -= 1;
        snapshot_free(hist->stack[hist->size]);
        hist->stack[hist->size] = NULL;
    }
}

void history_push(History *hist, Snapshot *snap) {
    if (snap == NULL) {
        return;
    }
    if (hist->size >= HISTORY_LIMIT) {
        snapshot_free(hist->stack[0]);
        memmove(&hist->stack[0], &hist->stack[1],
                sizeof(Snapshot *) * (size_t)(HISTORY_LIMIT - 1));
        hist->size = HISTORY_LIMIT - 1;
    }
    hist->stack[hist->size] = snap;
    hist->size += 1;
}

Snapshot *history_pop(History *hist) {
    if (hist->size <= 0) {
        return NULL;
    }
    hist->size -= 1;
    return hist->stack[hist->size];
}

int history_size(History *hist) {
    return hist->size;
}

void do_undo(Store *store, History *hist) {
    Snapshot *snap = history_pop(hist);
    if (snap == NULL) {
        printf("ERR UNDO\n");
        return;
    }
    store_restore(store, snap);
    snapshot_free(snap);
    printf("OK UNDO %d\n", hist->size);
}
