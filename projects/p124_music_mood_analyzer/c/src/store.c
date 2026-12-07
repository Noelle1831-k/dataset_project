#include "app.h"

int tempo_scaled(int tempo) {
    int span = tempo - 30;
    return (span * 100) / 270;
}

const char *classify_mood(int score, int energy, int valence) {
    if (score >= 145 && energy >= 80) {
        return "euphoric";
    }
    if (score >= 145) {
        return "energetic";
    }
    if (score >= 105 && valence >= 60) {
        return "happy";
    }
    if (score >= 105) {
        return "calm";
    }
    if (score >= 60 && valence <= 35) {
        return "melancholic";
    }
    if (score >= 60) {
        return "mellow";
    }
    return "tense";
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
    store->revision = 0;
}

void store_free(Store *store) {
    if (store->items != NULL) {
        free(store->items);
    }
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

int store_has(const Store *store, const char *track_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, track_id) == 0) {
            return 1;
        }
        index += 1;
    }
    return 0;
}

Track *store_get(Store *store, const char *track_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, track_id) == 0) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

static int store_reserve(Store *store, int needed) {
    if (needed <= store->capacity) {
        return 1;
    }
    int next = store->capacity == 0 ? 8 : store->capacity * 2;
    while (next < needed) {
        next = next * 2;
    }
    Track *grown = (Track *)realloc(store->items, sizeof(Track) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->capacity = next;
    return 1;
}

int store_put(Store *store, const Track *track) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, track->id) == 0) {
            store->items[index] = *track;
            store->revision += 1;
            return 1;
        }
        index += 1;
    }
    if (!store_reserve(store, store->count + 1)) {
        return 0;
    }
    store->items[store->count] = *track;
    store->count += 1;
    store->revision += 1;
    return 1;
}

int store_remove(Store *store, const char *track_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, track_id) == 0) {
            int cursor = index;
            while (cursor + 1 < store->count) {
                store->items[cursor] = store->items[cursor + 1];
                cursor += 1;
            }
            store->count -= 1;
            store->revision += 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_all(const Store *store, Track *out) {
    int count = store->count;
    int index = 0;
    while (index < count) {
        out[index] = store->items[index];
        index += 1;
    }
    int position = 1;
    while (position < count) {
        Track current = out[position];
        int cursor = position - 1;
        while (cursor >= 0 && strcmp(out[cursor].id, current.id) > 0) {
            out[cursor + 1] = out[cursor];
            cursor -= 1;
        }
        out[cursor + 1] = current;
        position += 1;
    }
    return count;
}
