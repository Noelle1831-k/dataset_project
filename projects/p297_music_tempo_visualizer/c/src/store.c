#include "app.h"

long long track_last_ms(const Track *track) {
    if (track->count == 0) {
        return -1;
    }
    return track->samples[track->count - 1].ms;
}

int track_index_of(const Track *track, long long ms) {
    int low = 0;
    int high = track->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (track->samples[mid].ms == ms) {
            return mid;
        }
        if (track->samples[mid].ms < ms) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

static bool grow_samples(Track *track) {
    int cap = track->cap == 0 ? 4 : track->cap * 2;
    Sample *next = (Sample *)realloc(track->samples, sizeof(Sample) * (size_t)cap);
    if (next == NULL) {
        return false;
    }
    track->samples = next;
    track->cap = cap;
    return true;
}

bool track_add_sample(Track *track, long long ms, int bpm) {
    if (track->count == track->cap && !grow_samples(track)) {
        return false;
    }
    Sample *slot = &track->samples[track->count];
    slot->ms = ms;
    slot->bpm = bpm;
    track->count += 1;
    return true;
}

bool track_insert_sample(Track *track, long long ms, int bpm) {
    int pos = 0;
    while (pos < track->count && track->samples[pos].ms < ms) {
        pos += 1;
    }
    if (pos < track->count && track->samples[pos].ms == ms) {
        return false;
    }
    if (track->count == track->cap && !grow_samples(track)) {
        return false;
    }
    int i = track->count;
    while (i > pos) {
        track->samples[i] = track->samples[i - 1];
        i -= 1;
    }
    track->samples[pos].ms = ms;
    track->samples[pos].bpm = bpm;
    track->count += 1;
    return true;
}

bool track_set_sample(Track *track, long long ms, int bpm) {
    int pos = track_index_of(track, ms);
    if (pos < 0) {
        return false;
    }
    track->samples[pos].bpm = bpm;
    return true;
}

bool track_del_sample(Track *track, long long ms) {
    int pos = track_index_of(track, ms);
    if (pos < 0) {
        return false;
    }
    int i = pos;
    while (i + 1 < track->count) {
        track->samples[i] = track->samples[i + 1];
        i += 1;
    }
    track->count -= 1;
    return true;
}

Track *store_find(Store *store, const char *tid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].tid, tid) == 0) {
            return &store->items[i];
        }
        i += 1;
    }
    return NULL;
}

static bool grow_store(Store *store) {
    int cap = store->cap == 0 ? 4 : store->cap * 2;
    Track *next = (Track *)realloc(store->items, sizeof(Track) * (size_t)cap);
    if (next == NULL) {
        return false;
    }
    store->items = next;
    store->cap = cap;
    return true;
}

bool store_create(Store *store, const char *tid, long long base) {
    if (store_find(store, tid) != NULL) {
        return false;
    }
    if (store->count == store->cap && !grow_store(store)) {
        return false;
    }
    Track *track = &store->items[store->count];
    memset(track, 0, sizeof(Track));
    strncpy(track->tid, tid, MAX_ID);
    track->tid[MAX_ID] = '\0';
    track->base = base;
    store->count += 1;
    return true;
}

bool store_drop(Store *store, const char *tid) {
    int pos = -1;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].tid, tid) == 0) {
            pos = i;
            break;
        }
        i += 1;
    }
    if (pos < 0) {
        return false;
    }
    free(store->items[pos].samples);
    i = pos;
    while (i + 1 < store->count) {
        store->items[i] = store->items[i + 1];
        i += 1;
    }
    store->count -= 1;
    return true;
}

void store_free(Store *store) {
    int i = 0;
    while (i < store->count) {
        free(store->items[i].samples);
        i += 1;
    }
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}
