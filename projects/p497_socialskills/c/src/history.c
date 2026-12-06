#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

int history_depth(const History *history) {
    return history->count;
}

void history_record(History *history, const char *uid, int present, const User *user) {
    if (history->count >= MAX_HISTORY) {
        for (int pos = 0; pos + 1 < history->count; pos += 1) {
            history->items[pos] = history->items[pos + 1];
        }
        history->count -= 1;
    }
    Snapshot *slot = &history->items[history->count];
    slot->present = present;
    snprintf(slot->uid, sizeof(slot->uid), "%s", uid);
    user_copy(&slot->user, user);
    history->count += 1;
}

int history_undo(History *history, Store *store, int count) {
    int done = 0;
    while (done < count && history->count > 0) {
        history->count -= 1;
        Snapshot *last = &history->items[history->count];
        store_restore(store, last->uid, last->present, &last->user);
        done += 1;
    }
    return done;
}
