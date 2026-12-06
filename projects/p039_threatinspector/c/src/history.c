#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
}

void history_push(History *hist, const Entry *entry) {
    if (hist->count >= HISTORY_LIMIT) {
        for (int i = 0; i + 1 < hist->count; i += 1) {
            hist->entries[i] = hist->entries[i + 1];
        }
        hist->count -= 1;
    }
    hist->entries[hist->count] = *entry;
    hist->count += 1;
}

bool history_pop(History *hist, Entry *entry) {
    if (hist->count <= 0) {
        return false;
    }
    hist->count -= 1;
    *entry = hist->entries[hist->count];
    return true;
}

static void restore_snapshot(Store *st, const Entry *entry) {
    int idx = store_find(st, entry->id);
    if (idx < 0) {
        return;
    }
    Rec *rec = store_at(st, idx);
    *rec = entry->snap;
}

void apply_undo(Store *st, History *hist) {
    Entry entry;
    if (!history_pop(hist, &entry)) {
        emit_error("EMPTY_HISTORY");
        return;
    }
    if (strcmp(entry.kind, "ADD") == 0) {
        store_erase(st, entry.id);
    } else if (strcmp(entry.kind, "REMOVE") == 0) {
        store_insert(st, &entry.snap);
    } else {
        restore_snapshot(st, &entry);
    }
    printf("OK UNDO %s %s\n", entry.kind, entry.id);
}
