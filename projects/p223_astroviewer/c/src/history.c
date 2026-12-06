#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
    memset(hist->entries, 0, sizeof(hist->entries));
}

void history_clear(History *hist) {
    hist->count = 0;
}

void history_record(History *hist, int id, int existed, const Object *before) {
    int i = 0;
    HistoryEntry *slot = NULL;
    if (hist->count >= MAX_HISTORY) {
        while (i + 1 < hist->count) {
            hist->entries[i] = hist->entries[i + 1];
            i += 1;
        }
        hist->count -= 1;
    }
    slot = &hist->entries[hist->count];
    slot->id = id;
    slot->existed = existed;
    if (before == NULL) {
        memset(&slot->before, 0, sizeof(Object));
    } else {
        slot->before = *before;
    }
    hist->count += 1;
}

int history_undo(History *hist, Catalog *cat) {
    HistoryEntry entry;
    int idx = 0;
    if (hist->count <= 0) {
        return 0;
    }
    hist->count -= 1;
    entry = hist->entries[hist->count];
    if (!entry.existed) {
        catalog_remove(cat, entry.id);
        return 1;
    }
    idx = catalog_find(cat, entry.id);
    if (idx < 0) {
        catalog_insert(cat, &entry.before);
    } else {
        cat->items[idx].ra = entry.before.ra;
        cat->items[idx].dec = entry.before.dec;
        cat->items[idx].mag = entry.before.mag;
        strncpy(cat->items[idx].name, entry.before.name, sizeof(cat->items[idx].name) - 1);
        strncpy(cat->items[idx].kind, entry.before.kind, sizeof(cat->items[idx].kind) - 1);
        strncpy(cat->items[idx].cons, entry.before.cons, sizeof(cat->items[idx].cons) - 1);
    }
    return 1;
}
