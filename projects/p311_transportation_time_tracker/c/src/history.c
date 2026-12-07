#include "app.h"

void history_init(History *h) {
    h->count = 0;
}

int history_depth(const History *h) {
    return h->count;
}

static void history_push(History *h, const HistoryEntry *entry) {
    if (h->count >= HISTORY_LIMIT) {
        for (int i = 0; i + 1 < h->count; i += 1) {
            h->entries[i] = h->entries[i + 1];
        }
        h->count -= 1;
    }
    h->entries[h->count] = *entry;
    h->count += 1;
}

void history_record_add(History *h, const char *rid) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "add");
    strcpy(entry.id, rid);
    history_push(h, &entry);
}

void history_record_delete(History *h, const Record *rec) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "del");
    entry.rec = *rec;
    history_push(h, &entry);
}

void history_record_update(History *h, const Record *rec) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "upd");
    entry.rec = *rec;
    history_push(h, &entry);
}

void history_record_done(History *h, const char *rid, int prev) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.kind, "done");
    strcpy(entry.id, rid);
    entry.prev = prev;
    history_push(h, &entry);
}

bool history_undo(History *h, Store *st, int *left) {
    if (h->count == 0) {
        *left = store_count(st);
        return false;
    }
    h->count -= 1;
    HistoryEntry entry = h->entries[h->count];
    if (strcmp(entry.kind, "add") == 0) {
        store_remove(st, entry.id);
    } else if (strcmp(entry.kind, "del") == 0) {
        store_insert(st, &entry.rec);
    } else if (strcmp(entry.kind, "upd") == 0) {
        store_replace(st, &entry.rec);
    } else {
        Record *rec = store_get(st, entry.id);
        if (rec != NULL) {
            rec->actual = entry.prev;
        }
    }
    *left = store_count(st);
    return true;
}
