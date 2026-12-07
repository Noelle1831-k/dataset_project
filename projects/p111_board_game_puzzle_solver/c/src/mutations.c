#include "app.h"

void do_init(Board *b, History *h, Stats *s, int rows, int cols, char *out) {
    if (!dims_ok(rows, cols)) {
        strcpy(out, "ERR DIM");
        return;
    }
    board_init(b, rows, cols);
    hist_clear(h);
    stats_reset(s);
    snprintf(out, OUT_SIZE, "OK INIT %d %d", rows, cols);
}

void do_set(Board *b, History *h, Stats *s, int r, int c, int value, char *out) {
    int prev;
    if (!b->active) {
        strcpy(out, "ERR STATE");
        return;
    }
    if (!board_inside(b, r, c)) {
        strcpy(out, "ERR RANGE");
        return;
    }
    if (value < 0 || value > 1) {
        strcpy(out, "ERR VALUE");
        return;
    }
    prev = board_get(b, r, c);
    board_put(b, r, c, value);
    hist_record_set(h, r, c, prev);
    s->sets += 1;
    snprintf(out, OUT_SIZE, "OK SET %d %d %d", r, c, value);
}

void do_click(Board *b, History *h, Stats *s, int r, int c, char *out) {
    if (!b->active) {
        strcpy(out, "ERR STATE");
        return;
    }
    if (!board_inside(b, r, c)) {
        strcpy(out, "ERR RANGE");
        return;
    }
    board_press(b, r, c);
    hist_record_click(h, r, c);
    s->presses += 1;
    snprintf(out, OUT_SIZE, "OK CLICK %d %d", r, c);
}

void do_undo(Board *b, History *h, Stats *s, char *out) {
    int kind;
    if (!b->active) {
        strcpy(out, "ERR STATE");
        return;
    }
    kind = hist_undo(h, b);
    if (kind == 0) {
        strcpy(out, "ERR EMPTY");
        return;
    }
    s->undos += 1;
    if (kind == KIND_SET) {
        strcpy(out, "OK UNDO SET");
    } else {
        strcpy(out, "OK UNDO CLICK");
    }
}
