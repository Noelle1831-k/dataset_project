#include "app.h"

void hist_init(History *h) {
    h->count = 0;
}

void hist_clear(History *h) {
    h->count = 0;
}

void hist_record(History *h, Store *s) {
    if (h->count >= HISTORY_DEPTH) {
        memmove(&h->stack[0], &h->stack[1],
                sizeof(Snapshot) * (size_t)(HISTORY_DEPTH - 1));
        h->count = HISTORY_DEPTH - 1;
    }
    store_snapshot(s, &h->stack[h->count]);
    h->count += 1;
}

int hist_undo(History *h, Store *s) {
    if (h->count <= 0) {
        return 0;
    }
    h->count -= 1;
    store_restore(s, &h->stack[h->count]);
    return 1;
}

int hist_depth(const History *h) {
    return h->count;
}

void hist_undo_line(History *h, Store *s, char *out) {
    if (!hist_undo(h, s)) {
        strcpy(out, "ERR UNDO_EMPTY");
        return;
    }
    snprintf(out, OUT_MAX, "OK UNDO %d", hist_depth(h));
}
