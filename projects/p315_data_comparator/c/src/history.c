#include "app.h"

void hist_init(History *hist) {
    hist->depth = 0;
}

void hist_push(History *hist, const Store *store) {
    if (hist->depth >= MAX_HISTORY) {
        free(hist->frames[0]);
        for (int i = 1; i < hist->depth; i += 1) {
            hist->frames[i - 1] = hist->frames[i];
        }
        hist->depth -= 1;
    }
    Store *frame = (Store *)malloc(sizeof(Store));
    if (frame == NULL) {
        return;
    }
    clone_store(store, frame);
    hist->frames[hist->depth] = frame;
    hist->depth += 1;
}

int hist_depth(const History *hist) {
    return hist->depth;
}

int hist_undo(History *hist, Store *store, int count) {
    Store *picked[MAX_UNDO];
    int applied = 0;
    while (applied < count && hist->depth > 0) {
        hist->depth -= 1;
        picked[applied] = hist->frames[hist->depth];
        applied += 1;
    }
    if (applied > 0) {
        clone_store(picked[applied - 1], store);
    }
    for (int i = 0; i < applied; i += 1) {
        free(picked[i]);
    }
    return applied;
}
