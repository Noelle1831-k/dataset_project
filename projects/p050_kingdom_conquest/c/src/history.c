#include "app.h"

void history_clear(History *h) {
    h->count = 0;
}

void history_push(History *h, const Kingdom *k) {
    if (h->count >= MAX_HISTORY) {
        memmove(&h->items[0], &h->items[1],
                sizeof(Snapshot) * (size_t)(MAX_HISTORY - 1));
        h->count = MAX_HISTORY - 1;
    }
    kingdom_snapshot(k, &h->items[h->count]);
    h->count += 1;
}

int history_depth(const History *h) {
    return h->count;
}

int history_undo(History *h, Kingdom *k, int steps) {
    int available = h->count;
    int count;
    Snapshot restored;
    if (available == 0) {
        return 0;
    }
    count = steps;
    if (count > available) {
        count = available;
    }
    while (count > 0) {
        h->count -= 1;
        restored = h->items[h->count];
        count -= 1;
    }
    kingdom_restore(k, &restored);
    if (steps < available) {
        return steps;
    }
    return available;
}
