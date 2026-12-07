#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

static void entry_release(HistoryEntry *entry) {
    if (entry->present) {
        free(entry->previous.pix);
        entry->previous.pix = NULL;
    }
}

void history_record(History *history, const char *iid, const Image *previous) {
    if (history->count >= MAX_HISTORY) {
        entry_release(&history->entries[0]);
        for (int index = 0; index + 1 < history->count; index += 1) {
            history->entries[index] = history->entries[index + 1];
        }
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    snprintf(entry->iid, ID_SIZE, "%s", iid);
    entry->present = previous != NULL;
    entry->previous.pix = NULL;
    entry->previous.w = 0;
    entry->previous.h = 0;
    if (previous != NULL) {
        Image *copy = image_clone(previous);
        if (copy != NULL) {
            entry->previous = *copy;
            free(copy);
        } else {
            entry->present = false;
        }
    }
    history->count += 1;
}

int history_undo(History *history, Store *store, int count) {
    int actual = 0;
    while (actual < count && history->count > 0) {
        history->count -= 1;
        HistoryEntry *entry = &history->entries[history->count];
        store_remove(store, entry->iid);
        if (entry->present) {
            Image *restored = (Image *)malloc(sizeof(Image));
            if (restored != NULL) {
                *restored = entry->previous;
                entry->previous.pix = NULL;
                if (!store_add(store, restored)) {
                    image_free(restored);
                }
            } else {
                free(entry->previous.pix);
            }
        }
        actual += 1;
    }
    return actual;
}

void history_clear(History *history) {
    for (int index = 0; index < history->count; index += 1) {
        entry_release(&history->entries[index]);
    }
    history->count = 0;
}
