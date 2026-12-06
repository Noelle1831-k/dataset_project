#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
    store->count = 0;
}

void store_free(Store *store) {
    for (int i = 0; i < store->count; i += 1) {
        free(store->tracks[i].cues);
        store->tracks[i].cues = NULL;
    }
    store->count = 0;
}

Track *store_find(Store *store, const char *tid) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->tracks[i].state == ACTIVE && strcmp(store->tracks[i].tid, tid) == 0) {
            return &store->tracks[i];
        }
    }
    return NULL;
}

Track *store_raw(Store *store, const char *tid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->tracks[i].tid, tid) == 0) {
            return &store->tracks[i];
        }
    }
    return NULL;
}

bool store_exists(const Store *store, const char *tid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->tracks[i].tid, tid) == 0) {
            return true;
        }
    }
    return false;
}

Track *store_acquire(Store *store, const char *tid, long long video_hash, int fps, int cap) {
    if (store_exists(store, tid)) {
        return NULL;
    }
    if (store->count >= MAX_TRACKS || cap > MAX_CUES) {
        return NULL;
    }
    Track *track = &store->tracks[store->count];
    memset(track, 0, sizeof(Track));
    memcpy(track->tid, tid, strlen(tid) + 1);
    track->video_hash = video_hash;
    track->fps = fps;
    track->cap = cap;
    track->offset = 0;
    track->bp = 10000;
    track->state = ACTIVE;
    int slots = cap > 0 ? cap : 1;
    track->cues = (Cue *)calloc((size_t)slots, sizeof(Cue));
    if (track->cues == NULL) {
        return NULL;
    }
    store->count += 1;
    return track;
}

int store_active_count(const Store *store) {
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->tracks[i].state == ACTIVE) {
            total += 1;
        }
    }
    return total;
}

int store_active_tracks(Store *store, Track **out) {
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->tracks[i].state == ACTIVE) {
            out[total] = &store->tracks[i];
            total += 1;
        }
    }
    return total;
}

long long effective_start(const Track *track, const Cue *cue) {
    long long scaled = (cue->start * (long long)track->bp + 5000) / 10000;
    long long value = scaled + track->offset;
    return value < 0 ? 0 : value;
}

long long effective_end(const Track *track, const Cue *cue) {
    long long scaled = (cue->end * (long long)track->bp + 5000) / 10000;
    long long value = scaled + track->offset;
    return value < 0 ? 0 : value;
}

long long effective_duration(const Track *track, const Cue *cue) {
    long long span = effective_end(track, cue) - effective_start(track, cue);
    return span < 0 ? 0 : span;
}
