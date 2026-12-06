#include "app.h"

void history_push(State *st) {
    if (st->hcount >= MAX_HISTORY) {
        int i = 1;
        while (i < st->hcount) {
            st->hist[i - 1] = st->hist[i];
            i += 1;
        }
        st->hcount -= 1;
    }
    Snapshot *snap = &st->hist[st->hcount];
    snap->cw = st->cw;
    snap->ch = st->ch;
    snap->count = st->count;
    int i = 0;
    while (i < st->count) {
        snap->items[i] = st->items[i];
        i += 1;
    }
    st->hcount += 1;
}

int history_depth(const State *st) {
    return st->hcount;
}

int history_undo(State *st, int steps) {
    if (steps < 1 || steps > st->hcount) {
        return 0;
    }
    int keep = st->hcount - steps;
    Snapshot snap = st->hist[keep];
    st->hcount = keep;
    st->cw = snap.cw;
    st->ch = snap.ch;
    restore_items(st, snap.items, snap.count);
    return 1;
}

void history_handle(State *st, const Tokens *ts) {
    if (!(ts->n == 1 || ts->n == 2)) {
        printf("ERR E_SYNTAX\n");
        return;
    }
    if (!st->ready) {
        printf("ERR E_STATE\n");
        return;
    }
    int steps = 1;
    if (ts->n == 2) {
        int value = 0;
        if (!to_int(ts->tok[1], &value)) {
            printf("ERR E_ARG\n");
            return;
        }
        if (!in_range(value, 1, MAX_HISTORY)) {
            printf("ERR E_ARG\n");
            return;
        }
        steps = value;
    }
    if (!history_undo(st, steps)) {
        printf("ERR E_UNDO\n");
        return;
    }
    printf("OK UNDO %d %d\n", steps, history_depth(st));
}
