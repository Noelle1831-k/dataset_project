#include "app.h"

void mutate_add(Store *st, History *hist, const char *kind, const char *category, int amount, int has_note, const char *note) {
    Snapshot snap;
    store_snapshot(st, &snap);
    history_push(hist, &snap);
    snapshot_free(&snap);
    Entry *entry = store_insert(st, kind, category, amount, has_note, note);
    if (entry == NULL) {
        printf("ERR STATE\n");
        return;
    }
    printf("OK %d\n", entry->eid);
}

void mutate_update(Store *st, History *hist, int eid, int amount) {
    Entry *entry = store_find(st, eid);
    if (entry == NULL) {
        printf("ERR NOTFOUND %d\n", eid);
        return;
    }
    Snapshot snap;
    store_snapshot(st, &snap);
    history_push(hist, &snap);
    snapshot_free(&snap);
    entry->amount = amount;
    printf("OK %d\n", entry->eid);
}

void mutate_delete(Store *st, History *hist, int eid) {
    int index = store_find_index(st, eid);
    if (index < 0) {
        printf("ERR NOTFOUND %d\n", eid);
        return;
    }
    Snapshot snap;
    store_snapshot(st, &snap);
    history_push(hist, &snap);
    snapshot_free(&snap);
    store_remove_at(st, index);
    printf("OK %d\n", eid);
}

void mutate_limit(Store *st, History *hist, int limit) {
    Snapshot snap;
    store_snapshot(st, &snap);
    history_push(hist, &snap);
    snapshot_free(&snap);
    st->limit = limit;
    printf("OK %d\n", st->limit);
}

void mutate_undo(Store *st, History *hist) {
    Snapshot snap;
    if (!history_pop(hist, &snap)) {
        printf("ERR STATE\n");
        return;
    }
    store_restore(st, &snap);
    printf("OK undo %d\n", st->rows.count);
    snapshot_free(&snap);
}
