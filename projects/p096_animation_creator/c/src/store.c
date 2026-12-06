#include "app.h"

Track *store_find(Store *store, int id) {
    int i = 0;
    for (i = 0; i < store->count; i++) {
        if (store->tracks[i].id == id) {
            return &store->tracks[i];
        }
    }
    return NULL;
}

int store_find_index(Store *store, int id) {
    int i = 0;
    for (i = 0; i < store->count; i++) {
        if (store->tracks[i].id == id) {
            return i;
        }
    }
    return -1;
}

bool store_add(Store *store, const Track *track) {
    if (store->count >= MAX_TRACKS) {
        return false;
    }
    store->tracks[store->count] = *track;
    store->count++;
    return true;
}

bool store_remove_at(Store *store, int index, Track *out) {
    int i = 0;
    if (index < 0 || index >= store->count) {
        return false;
    }
    if (out != NULL) {
        *out = store->tracks[index];
    }
    for (i = index; i + 1 < store->count; i++) {
        store->tracks[i] = store->tracks[i + 1];
    }
    store->count--;
    return true;
}

int key_find(const Track *track, long long frame) {
    int i = 0;
    for (i = 0; i < track->key_count; i++) {
        if (track->frames[i].frame == frame) {
            return i;
        }
    }
    return -1;
}

bool key_insert(Track *track, long long frame, long long x, long long y, int ease) {
    int pos = 0;
    int i = 0;
    Keyframe key;
    if (track->key_count >= MAX_KEYS) {
        return false;
    }
    if (key_find(track, frame) >= 0) {
        return false;
    }
    key.frame = frame;
    key.x = x;
    key.y = y;
    key.ease = ease;
    while (pos < track->key_count && track->frames[pos].frame < frame) {
        pos++;
    }
    for (i = track->key_count; i > pos; i--) {
        track->frames[i] = track->frames[i - 1];
    }
    track->frames[pos] = key;
    track->key_count++;
    return true;
}

bool key_remove(Track *track, long long frame) {
    int index = key_find(track, frame);
    int i = 0;
    if (index < 0) {
        return false;
    }
    for (i = index; i + 1 < track->key_count; i++) {
        track->frames[i] = track->frames[i + 1];
    }
    track->key_count--;
    return true;
}
