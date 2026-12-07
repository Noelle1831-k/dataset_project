#include "app.h"

void capture_snapshot(Store *st, Snap *snap) {
    snap->count = st->count;
    for (int i = 0; i < st->count; i++) {
        snap->items[i] = st->items[i];
    }
}

void commit_snapshot(Store *st, const Snap *snap) {
    int slot = (st->head + st->depth) % HIST_MAX;
    if (st->depth == HIST_MAX) {
        st->head = (st->head + 1) % HIST_MAX;
        st->depth -= 1;
        slot = (st->head + st->depth) % HIST_MAX;
    }
    st->frames[slot].count = snap->count;
    for (int i = 0; i < snap->count; i++) {
        st->frames[slot].items[i] = snap->items[i];
    }
    st->depth += 1;
}

bool undo_snapshots(Store *st, int count, int *left, Reject *err) {
    if (st->depth < count) {
        raise_error(err, "EMPTY");
        return false;
    }
    for (int step = 0; step < count; step++) {
        int slot = (st->head + st->depth - 1) % HIST_MAX;
        st->count = st->frames[slot].count;
        for (int i = 0; i < st->count; i++) {
            st->items[i] = st->frames[slot].items[i];
        }
        st->depth -= 1;
    }
    *left = st->count;
    return true;
}
