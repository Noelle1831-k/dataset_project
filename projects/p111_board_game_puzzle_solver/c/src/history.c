#include "app.h"

void hist_clear(History *h) {
    h->size = 0;
}

int hist_size(const History *h) {
    return h->size;
}

static void hist_push(History *h, Entry entry) {
    if (h->size < MAX_HIST) {
        h->items[h->size] = entry;
        h->size += 1;
        return;
    }
    memmove(&h->items[0], &h->items[1], sizeof(Entry) * (MAX_HIST - 1));
    h->items[MAX_HIST - 1] = entry;
}

void hist_record_set(History *h, int r, int c, int prev) {
    Entry entry;
    entry.kind = KIND_SET;
    entry.r = r;
    entry.c = c;
    entry.prev = prev;
    hist_push(h, entry);
}

void hist_record_click(History *h, int r, int c) {
    Entry entry;
    entry.kind = KIND_CLICK;
    entry.r = r;
    entry.c = c;
    entry.prev = 0;
    hist_push(h, entry);
}

int hist_undo(History *h, Board *b) {
    Entry entry;
    if (h->size <= 0) {
        return 0;
    }
    h->size -= 1;
    entry = h->items[h->size];
    if (entry.kind == KIND_SET) {
        board_put(b, entry.r, entry.c, entry.prev);
    } else {
        board_press(b, entry.r, entry.c);
    }
    return entry.kind;
}

void stats_reset(Stats *s) {
    s->presses = 0;
    s->sets = 0;
    s->undos = 0;
    s->solves = 0;
}
