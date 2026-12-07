#include "app.h"

void hist_init(History *h) {
    h->count = 0;
}

int hist_commit(History *h, const Store *snap) {
    if (h->count >= HISTORY_LIMIT) {
        store_free(&h->frames[0]);
        int i = 1;
        while (i < h->count) {
            h->frames[i - 1] = h->frames[i];
            i += 1;
        }
        h->count -= 1;
        h->frames[h->count].items = NULL;
        h->frames[h->count].count = 0;
        h->frames[h->count].cap = 0;
    }
    Store *slot = &h->frames[h->count];
    store_init(slot);
    if (!store_clone(snap, slot)) {
        return 0;
    }
    h->count += 1;
    return 1;
}

int hist_handle(Store *st, History *h, const Tokens *t, char *line) {
    if (!arity(t, 0, 1)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    int want = 1;
    if (t->count == 2) {
        if (!parse_uint(t->tok[1], 1, HISTORY_LIMIT, &want)) {
            snprintf(line, LINE_LEN, "ERR ARGS");
            return 0;
        }
    }
    if (h->count == 0) {
        snprintf(line, LINE_LEN, "ERR UNDO");
        return 0;
    }
    int taken = 0;
    int have = 0;
    Store target;
    store_init(&target);
    while (taken < want && h->count > 0) {
        if (have) {
            store_free(&target);
        }
        target = h->frames[h->count - 1];
        h->frames[h->count - 1].items = NULL;
        h->frames[h->count - 1].count = 0;
        h->frames[h->count - 1].cap = 0;
        h->count -= 1;
        taken += 1;
        have = 1;
    }
    if (!have) {
        snprintf(line, LINE_LEN, "ERR UNDO");
        return 0;
    }
    store_free(st);
    *st = target;
    snprintf(line, LINE_LEN, "OK UNDO %d", taken);
    return 1;
}

void hist_free(History *h) {
    int i = 0;
    while (i < h->count) {
        store_free(&h->frames[i]);
        i += 1;
    }
    h->count = 0;
}
