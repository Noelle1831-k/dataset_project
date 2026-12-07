#include "app.h"

/* Undo stack recording snapshots and replaying inverse transitions. */

void hist_clear(History *h) {
    h->depth = 0;
}

void hist_push(History *h, const World *w) {
    int i;
    if (h->depth >= MAX_HIST) {
        for (i = 1; i < MAX_HIST; i += 1) {
            h->snaps[i - 1] = h->snaps[i];
        }
        h->depth = MAX_HIST - 1;
    }
    h->snaps[h->depth] = *w;
    h->depth += 1;
}

int hist_depth(const History *h) {
    return h->depth;
}

int hist_rollback(History *h, World *w, int k) {
    int step;
    if (k <= 0 || k > h->depth) {
        return 0;
    }
    for (step = 0; step < k; step += 1) {
        h->depth -= 1;
    }
    *w = h->snaps[h->depth];
    return 1;
}
