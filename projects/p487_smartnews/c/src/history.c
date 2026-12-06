#include "app.h"

void history_init(History *hist) {
    hist->items = (Snapshot *)calloc(HISTORY_LIMIT, sizeof(Snapshot));
    hist->count = 0;
}

void history_free(History *hist) {
    free(hist->items);
    hist->items = NULL;
    hist->count = 0;
}

void history_push(History *hist, const Catalog *catalog, const char *label) {
    if (hist->items == NULL) {
        return;
    }
    if (hist->count >= HISTORY_LIMIT) {
        for (int i = 0; i + 1 < hist->count; i += 1) {
            hist->items[i] = hist->items[i + 1];
        }
        hist->count -= 1;
    }
    Snapshot *slot = &hist->items[hist->count];
    copy_catalog(&slot->state, catalog);
    snprintf(slot->label, sizeof(slot->label), "%s", label);
    hist->count += 1;
}

void history_abort(History *hist) {
    if (hist->count > 0) {
        hist->count -= 1;
    }
}

int history_depth(const History *hist) {
    return hist->count;
}

void history_undo(History *hist, Catalog *catalog, char *out, size_t out_size) {
    if (hist->count <= 0) {
        snprintf(out, out_size, "ERR EMPTY");
        return;
    }
    hist->count -= 1;
    Snapshot *slot = &hist->items[hist->count];
    copy_catalog(catalog, &slot->state);
    snprintf(out, out_size, "OK UNDO %s", slot->label);
}
