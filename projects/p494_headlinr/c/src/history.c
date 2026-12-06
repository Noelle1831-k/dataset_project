#include "app.h"

void history_init(History *h) {
    h->depth = 0;
}

int history_depth(const History *h) {
    return h->depth;
}

int history_push(History *h, const Record *rec) {
    int i = 0;
    if (h->depth >= MAX_HISTORY) {
        for (i = 0; i < MAX_HISTORY - 1; i += 1) {
            h->entries[i] = h->entries[i + 1];
        }
        h->depth = MAX_HISTORY - 1;
    }
    h->entries[h->depth] = *rec;
    h->depth += 1;
    return 1;
}

int history_can_undo(const History *h) {
    return h->depth > 0;
}

int history_take(History *h, int count, Record *out, int cap) {
    int taken = 0;
    int step = 0;
    while (step < count && h->depth > 0 && taken < cap) {
        out[taken] = h->entries[h->depth - 1];
        h->depth -= 1;
        taken += 1;
        step += 1;
    }
    return taken;
}
