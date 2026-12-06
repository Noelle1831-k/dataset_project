#include "app.h"

void history_init(History *hist) {
    hist->frames = NULL;
    hist->count = 0;
    hist->capacity = 0;
}

void history_free(History *hist) {
    for (int i = 0; i < hist->count; i += 1) {
        snapshot_free(&hist->frames[i]);
    }
    free(hist->frames);
    hist->frames = NULL;
    hist->count = 0;
    hist->capacity = 0;
}

void history_push(History *hist, const Snapshot *snap) {
    if (hist->count >= MAX_HISTORY) {
        snapshot_free(&hist->frames[0]);
        for (int i = 0; i + 1 < hist->count; i += 1) {
            hist->frames[i] = hist->frames[i + 1];
        }
        hist->count -= 1;
    }
    if (hist->count == hist->capacity) {
        int next = hist->capacity == 0 ? 8 : hist->capacity * 2;
        Snapshot *frames = (Snapshot *)realloc(hist->frames, (size_t)next * sizeof(Snapshot));
        if (frames == NULL) {
            return;
        }
        hist->frames = frames;
        hist->capacity = next;
    }
    Snapshot *slot = &hist->frames[hist->count];
    slot->rows.count = snap->rows.count;
    slot->rows.capacity = snap->rows.count;
    slot->limit = snap->limit;
    slot->next_id = snap->next_id;
    slot->rows.items = NULL;
    if (snap->rows.count > 0) {
        slot->rows.items = (Entry *)malloc((size_t)snap->rows.count * sizeof(Entry));
        if (slot->rows.items == NULL) {
            slot->rows.count = 0;
            slot->rows.capacity = 0;
            return;
        }
        memcpy(slot->rows.items, snap->rows.items, (size_t)snap->rows.count * sizeof(Entry));
    }
    hist->count += 1;
}

int history_pop(History *hist, Snapshot *out) {
    if (hist->count == 0) {
        return 0;
    }
    hist->count -= 1;
    *out = hist->frames[hist->count];
    return 1;
}
