#include "app.h"

void cmd_create(Store *st, History *h, char *toks[], int nt) {
    if (nt != 3) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    if (!valid_name(toks[1]) || !valid_name(toks[2])) {
        printf("%s\n", ERR_ARG);
        return;
    }
    if (store_find(st, toks[1]) != NULL) {
        printf("%s\n", ERR_EXISTS);
        return;
    }
    if (st->count >= MAX_DATASETS) {
        printf("%s\n", ERR_LIMIT);
        return;
    }
    store_create(st, toks[1], toks[2]);
    hist_push(h, 1, toks[1], 0, 0, 0);
    printf("OK %s\n", toks[1]);
}

void cmd_add(Store *st, History *h, char *toks[], int nt) {
    if (nt != 4) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    Dataset *d = store_find(st, toks[1]);
    if (d == NULL) {
        printf("%s\n", ERR_NO_DS);
        return;
    }
    int x = 0;
    int y = 0;
    if (!parse_coord(toks[2], &x) || !parse_coord(toks[3], &y)) {
        printf("%s\n", ERR_ARG);
        return;
    }
    if (d->n >= MAX_POINTS) {
        printf("%s\n", ERR_FULL);
        return;
    }
    d->xs[d->n] = x;
    d->ys[d->n] = y;
    d->n += 1;
    hist_push(h, 2, toks[1], 0, x, y);
    printf("OK %d\n", d->n);
}

void cmd_del(Store *st, History *h, char *toks[], int nt) {
    if (nt != 3) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    Dataset *d = store_find(st, toks[1]);
    if (d == NULL) {
        printf("%s\n", ERR_NO_DS);
        return;
    }
    int idx = 0;
    if (!parse_positive(toks[2], 1, MAX_POINTS, &idx)) {
        printf("%s\n", ERR_ARG);
        return;
    }
    if (idx > d->n) {
        printf("%s\n", ERR_RANGE);
        return;
    }
    int pos = idx - 1;
    int x = d->xs[pos];
    int y = d->ys[pos];
    for (int i = pos; i + 1 < d->n; i += 1) {
        d->xs[i] = d->xs[i + 1];
        d->ys[i] = d->ys[i + 1];
    }
    d->n -= 1;
    hist_push(h, 3, toks[1], pos, x, y);
    printf("OK %d\n", d->n);
}

void cmd_undo(Store *st, History *h, char *toks[], int nt) {
    (void)toks;
    if (nt != 1) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    UndoRec rec;
    char out[64];
    if (!hist_pop(h, &rec)) {
        printf("%s\n", ERR_EMPTY);
        return;
    }
    apply_undo(st, &rec, out, sizeof(out));
    printf("%s\n", out);
}
