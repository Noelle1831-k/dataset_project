#include "app.h"

void record_step(Store *store, int restore, const Event *event) {
    if (store->hist_count >= HISTORY_CAP) {
        int pos = 1;
        while (pos < store->hist_count) {
            store->hist[pos - 1] = store->hist[pos];
            pos += 1;
        }
        store->hist_count -= 1;
    }
    HistEntry *entry = &store->hist[store->hist_count];
    entry->restore = restore;
    entry->event = *event;
    store->hist_count += 1;
}

int history_depth(Store *store) {
    return store->hist_count;
}

int undo_step(Store *store, Event *out) {
    if (store->hist_count == 0) {
        return 0;
    }
    store->hist_count -= 1;
    HistEntry entry = store->hist[store->hist_count];
    if (!entry.restore) {
        remove_event(store, entry.event.eid);
    } else {
        Event *existing = find_event(store, entry.event.eid);
        if (existing == NULL) {
            insert_event(store, &entry.event);
        } else {
            *existing = entry.event;
        }
    }
    *out = entry.event;
    return 1;
}

void clear_history(Store *store) {
    store->hist_count = 0;
}
