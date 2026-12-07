#include "app.h"

int mutation_add(Store *store, History *history, const Route *route) {
    if (history->top >= MAX_HISTORY) {
        return 3;
    }
    int status = store_add(store, route);
    if (status != 0) {
        return status;
    }
    history_push(history, KIND_ADD, route);
    return 0;
}

int mutation_update(Store *store, History *history, const char *id, int duration, int cost, int traffic) {
    Route *current = store_find(store, id);
    if (current == NULL) {
        return 4;
    }
    if (history->top >= MAX_HISTORY) {
        return 3;
    }
    history_push(history, KIND_UPDATE, current);
    current->duration = duration;
    current->cost = cost;
    current->traffic = traffic;
    return 0;
}

int mutation_delete(Store *store, History *history, const char *id) {
    Route *current = store_find(store, id);
    if (current == NULL) {
        return 4;
    }
    if (history->top >= MAX_HISTORY) {
        return 3;
    }
    history_push(history, KIND_DELETE, current);
    store_remove(store, id);
    return 0;
}
