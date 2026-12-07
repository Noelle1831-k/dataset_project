#include "app.h"

void mutations_init(Mutations *mutations, Store *store, History *history) {
    mutations->store = store;
    mutations->history = history;
}

bool mutations_add(Mutations *mutations, int ident, int start, int end, int score) {
    Event event;
    event.ident = ident;
    event.start = start;
    event.end = end;
    event.score = score;
    if (store_find_index(mutations->store, ident) >= 0) {
        return false;
    }
    if (!store_add(mutations->store, &event)) {
        return false;
    }
    history_record_add(mutations->history, &event);
    return true;
}

bool mutations_update(Mutations *mutations, int ident, int start, int end, int score) {
    Event *slot = store_find(mutations->store, ident);
    if (slot == NULL) {
        return false;
    }
    Event previous = *slot;
    Event event;
    event.ident = ident;
    event.start = start;
    event.end = end;
    event.score = score;
    store_replace(mutations->store, &event);
    history_record_update(mutations->history, &previous, &event);
    return true;
}

bool mutations_delete(Mutations *mutations, int ident) {
    Event *slot = store_find(mutations->store, ident);
    if (slot == NULL) {
        return false;
    }
    Event previous = *slot;
    store_remove(mutations->store, ident);
    history_record_delete(mutations->history, &previous);
    return true;
}

int mutations_undo(Mutations *mutations) {
    return history_undo(mutations->history, mutations->store);
}
