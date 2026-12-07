#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->cap = 0;
    history->limit = 200;
}

bool history_push(History *history, const Record *record) {
    if (record == NULL || record->op[0] == '\0') {
        return false;
    }
    if (history->count == history->cap) {
        int cap = history->cap == 0 ? 8 : history->cap * 2;
        Record *next = (Record *)realloc(history->items, sizeof(Record) * (size_t)cap);
        if (next == NULL) {
            return false;
        }
        history->items = next;
        history->cap = cap;
    }
    history->items[history->count] = *record;
    history->count += 1;
    while ((size_t)history->count > history->limit) {
        int i = 1;
        while (i < history->count) {
            history->items[i - 1] = history->items[i];
            i += 1;
        }
        history->count -= 1;
    }
    return true;
}

bool history_empty(const History *history) {
    return history->count == 0;
}

bool history_pop(History *history, Record *out) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    *out = history->items[history->count];
    return true;
}

void history_label(const Record *record, char *out, size_t cap) {
    const char *label = "NONE";
    if (strcmp(record->op, "DROP") == 0) {
        label = "LOAD";
    } else if (strcmp(record->op, "REMSAMPLE") == 0) {
        label = "SAMPLE";
    } else if (strcmp(record->op, "SET") == 0) {
        label = "SET";
    } else if (strcmp(record->op, "ADD") == 0) {
        label = "DEL";
    }
    strncpy(out, label, cap - 1);
    out[cap - 1] = '\0';
}

bool history_apply(Store *store, const Record *record) {
    if (strcmp(record->op, "DROP") == 0) {
        return store_drop(store, record->id);
    }
    Track *track = store_find(store, record->id);
    if (track == NULL) {
        return false;
    }
    if (strcmp(record->op, "REMSAMPLE") == 0) {
        return track_del_sample(track, record->ms);
    }
    if (strcmp(record->op, "SET") == 0) {
        return track_set_sample(track, record->ms, (int)record->bpm);
    }
    if (strcmp(record->op, "ADD") == 0) {
        return track_insert_sample(track, record->ms, (int)record->bpm);
    }
    return false;
}

void history_free(History *history) {
    free(history->items);
    history->items = NULL;
    history->count = 0;
    history->cap = 0;
}
