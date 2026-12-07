#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

bool history_record_add(History *history, const Event *event) {
    if (history->count >= MAX_HISTORY) {
        return false;
    }
    Change *change = &history->changes[history->count];
    change->kind = 0;
    change->ident = event->ident;
    change->next = *event;
    history->count += 1;
    return true;
}

bool history_record_update(History *history, const Event *before, const Event *after) {
    if (history->count >= MAX_HISTORY) {
        return false;
    }
    Change *change = &history->changes[history->count];
    change->kind = 1;
    change->ident = after->ident;
    change->previous = *before;
    change->next = *after;
    history->count += 1;
    return true;
}

bool history_record_delete(History *history, const Event *event) {
    if (history->count >= MAX_HISTORY) {
        return false;
    }
    Change *change = &history->changes[history->count];
    change->kind = 2;
    change->ident = event->ident;
    change->previous = *event;
    history->count += 1;
    return true;
}

int history_undo(History *history, Store *store) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    Change *change = &history->changes[history->count];
    if (change->kind == 0) {
        store_remove(store, change->ident);
    } else if (change->kind == 1) {
        store_replace(store, &change->previous);
    } else if (change->kind == 2) {
        store_add(store, &change->previous);
    }
    return change->ident;
}
