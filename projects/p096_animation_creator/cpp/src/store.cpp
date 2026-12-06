#include "app.hpp"

using namespace std;

Track *storeFind(Store &store, int id) {
    for (size_t i = 0; i < store.tracks.size(); i++) {
        if (store.tracks[i].id == id) {
            return &store.tracks[i];
        }
    }
    return NULL;
}

int storeFindIndex(const Store &store, int id) {
    for (size_t i = 0; i < store.tracks.size(); i++) {
        if (store.tracks[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

bool storeAdd(Store &store, const Track &track) {
    if ((int)store.tracks.size() >= MAX_TRACKS) {
        return false;
    }
    store.tracks.push_back(track);
    return true;
}

bool storeRemoveAt(Store &store, int index, Track &out) {
    if (index < 0 || index >= (int)store.tracks.size()) {
        return false;
    }
    out = store.tracks[(size_t)index];
    store.tracks.erase(store.tracks.begin() + index);
    return true;
}

int keyFind(const Track &track, long long frame) {
    for (size_t i = 0; i < track.frames.size(); i++) {
        if (track.frames[i].frame == frame) {
            return (int)i;
        }
    }
    return -1;
}

bool keyInsert(Track &track, long long frame, long long x, long long y, int ease) {
    if ((int)track.frames.size() >= MAX_KEYS) {
        return false;
    }
    if (keyFind(track, frame) >= 0) {
        return false;
    }
    Keyframe key;
    key.frame = frame;
    key.x = x;
    key.y = y;
    key.ease = ease;
    size_t pos = 0;
    while (pos < track.frames.size() && track.frames[pos].frame < frame) {
        pos++;
    }
    track.frames.insert(track.frames.begin() + (long)pos, key);
    return true;
}

bool keyRemove(Track &track, long long frame) {
    int index = keyFind(track, frame);
    if (index < 0) {
        return false;
    }
    track.frames.erase(track.frames.begin() + index);
    return true;
}
