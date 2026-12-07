#include "app.h"

void hist_push(History *h, int kind, const char *ds, int idx, int x, int y) {
    if (h->count >= UNDO_LIMIT) {
        for (int i = 0; i + 1 < h->count; i += 1) {
            h->items[i] = h->items[i + 1];
        }
        h->count -= 1;
    }
    UndoRec *rec = &h->items[h->count];
    rec->kind = kind;
    strncpy(rec->ds, ds, MAX_NAME);
    rec->ds[MAX_NAME] = '\0';
    rec->idx = idx;
    rec->x = x;
    rec->y = y;
    h->count += 1;
}

int hist_pop(History *h, UndoRec *out) {
    if (h->count <= 0) {
        return 0;
    }
    h->count -= 1;
    *out = h->items[h->count];
    return 1;
}

void apply_undo(Store *st, const UndoRec *rec, char *out, size_t cap) {
    if (rec->kind == 1) {
        store_drop(st, rec->ds);
        snprintf(out, cap, "OK CREATE %s", rec->ds);
        return;
    }
    Dataset *d = store_find(st, rec->ds);
    if (rec->kind == 2) {
        if (d != NULL && d->n > 0) {
            d->n -= 1;
        }
        snprintf(out, cap, "OK ADD %s", rec->ds);
        return;
    }
    if (d != NULL && rec->idx >= 0 && rec->idx <= d->n) {
        for (int i = d->n; i > rec->idx; i -= 1) {
            d->xs[i] = d->xs[i - 1];
            d->ys[i] = d->ys[i - 1];
        }
        d->xs[rec->idx] = rec->x;
        d->ys[rec->idx] = rec->y;
        d->n += 1;
    }
    snprintf(out, cap, "OK DEL %s", rec->ds);
}
