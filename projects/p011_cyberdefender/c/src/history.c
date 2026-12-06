#include "app.h"

void history_init(History *history) {
    int i = 0;
    history->n = 0;
    for (i = 0; i < HIST_CAP; i += 1) {
        history->items[i].events = NULL;
        history->items[i].n = 0;
    }
}

int history_has(const History *history) {
    return history->n > 0;
}

int history_push(History *history, const Store *store) {
    Snapshot snap;
    Event *copy = NULL;
    if (history->n >= HIST_CAP) {
        free(history->items[0].events);
        for (int i = 0; i < HIST_CAP - 1; i += 1) {
            history->items[i] = history->items[i + 1];
        }
        history->n -= 1;
    }
    copy = (Event *)malloc(sizeof(Event) * (size_t)MAX_EVENTS);
    if (copy == NULL) {
        return -1;
    }
    memcpy(copy, store->events, sizeof(Event) * (size_t)store->n);
    snap.events = copy;
    snap.n = store->n;
    history->items[history->n] = snap;
    history->n += 1;
    return history->n;
}

int history_pop(History *history, Store *store) {
    Snapshot snap;
    if (history->n <= 0) {
        return -1;
    }
    history->n -= 1;
    snap = history->items[history->n];
    memcpy(store->events, snap.events, sizeof(Event) * (size_t)snap.n);
    store->n = snap.n;
    free(snap.events);
    history->items[history->n].events = NULL;
    return store->n;
}
