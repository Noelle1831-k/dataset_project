#include "app.h"

void store_init(Store *store, int capacity) {
    store->count = 0;
    store->capacity = capacity;
}

int store_size(const Store *store) {
    return store->count;
}

int store_index(const Store *store, const char *id) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, id) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int store_get(const Store *store, const char *id, Track *out) {
    int index = store_index(store, id);
    if (index < 0) {
        return 0;
    }
    if (out != NULL) {
        *out = store->items[index];
    }
    return 1;
}

int store_put(Store *store, const Track *track) {
    int index = store_index(store, track->id);
    if (index >= 0) {
        store->items[index] = *track;
        return 1;
    }
    if (store->count >= store->capacity) {
        return 0;
    }
    store->items[store->count] = *track;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *id, Track *out) {
    int index = store_index(store, id);
    if (index < 0) {
        return 0;
    }
    if (out != NULL) {
        *out = store->items[index];
    }
    int i = index;
    while (i + 1 < store->count) {
        store->items[i] = store->items[i + 1];
        i += 1;
    }
    store->count -= 1;
    return 1;
}

int store_sorted_ids(const Store *store, int *indices) {
    int count = store->count;
    int i = 0;
    while (i < count) {
        indices[i] = i;
        i += 1;
    }
    i = 1;
    while (i < count) {
        int key = indices[i];
        int j = i - 1;
        while (j >= 0 && strcmp(store->items[indices[j]].id,
                                store->items[key].id) > 0) {
            indices[j + 1] = indices[j];
            j -= 1;
        }
        indices[j + 1] = key;
        i += 1;
    }
    return count;
}

void history_init(History *history) {
    history->count = 0;
}

int history_size(const History *history) {
    return history->count;
}

static void history_push(History *history, const HistoryRecord *record) {
    if (history->count >= HISTORY_CAP) {
        int i = 0;
        while (i + 1 < history->count) {
            history->records[i] = history->records[i + 1];
            i += 1;
        }
        history->count -= 1;
    }
    history->records[history->count] = *record;
    history->count += 1;
}

void history_record_add(History *history, const Track *track) {
    HistoryRecord record;
    record.kind = 0;
    record.track = *track;
    record.field[0] = '\0';
    record.old_value = 0;
    history_push(history, &record);
}

void history_record_remove(History *history, const Track *track) {
    HistoryRecord record;
    record.kind = 1;
    record.track = *track;
    record.field[0] = '\0';
    record.old_value = 0;
    history_push(history, &record);
}

void history_record_set(History *history, const Track *track, const char *field,
                        int old_value) {
    HistoryRecord record;
    record.kind = 2;
    record.track = *track;
    snprintf(record.field, FIELD_MAX, "%s", field);
    record.old_value = old_value;
    history_push(history, &record);
}

int history_pop(History *history, HistoryRecord *out) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->records[history->count];
    return 1;
}
