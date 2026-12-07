#include "app.h"

void add_clip(Store *store, History *history, const char *id, int duration_ms,
              int quality, int cuts, char *out, size_t out_cap) {
    if (store_contains(store, id)) {
        snprintf(out, out_cap, "ERR DUPLICATE");
        return;
    }
    Item item = make_item(id, duration_ms, quality, cuts);
    if (!store_insert(store, &item)) {
        snprintf(out, out_cap, "ERR CAPACITY");
        return;
    }
    history_push(history, "ADD", id, NULL);
    snprintf(out, out_cap, "OK ADD %s %d", id, score_of(&item));
}

void edit_clip(Store *store, History *history, const char *id, int cut_ms,
               int transition_ms, int boost, char *out, size_t out_cap) {
    Item *item = store_find(store, id);
    if (item == NULL) {
        snprintf(out, out_cap, "ERR NOT_FOUND");
        return;
    }
    Item previous = *item;
    item->cut_ms = cut_ms;
    item->transition_ms = transition_ms;
    item->boost = boost;
    item->edits += 1;
    history_push(history, "EDIT", id, &previous);
    snprintf(out, out_cap, "OK EDIT %s %d", id, score_of(item));
}

void delete_clip(Store *store, History *history, const char *id, char *out,
                 size_t out_cap) {
    Item *item = store_find(store, id);
    if (item == NULL) {
        snprintf(out, out_cap, "ERR NOT_FOUND");
        return;
    }
    Item previous = *item;
    store_remove(store, id);
    history_push(history, "DEL", id, &previous);
    snprintf(out, out_cap, "OK DEL %s", id);
}

void undo_clip(Store *store, History *history, char *out, size_t out_cap) {
    Snapshot snapshot;
    if (!history_pop(history, &snapshot)) {
        snprintf(out, out_cap, "ERR UNDO_EMPTY");
        return;
    }
    if (strcmp(snapshot.op, "ADD") == 0) {
        store_remove(store, snapshot.id);
    } else if (snapshot.has_previous) {
        store_replace(store, &snapshot.previous);
    }
    snprintf(out, out_cap, "OK UNDO %s %s", snapshot.op, snapshot.id);
}
