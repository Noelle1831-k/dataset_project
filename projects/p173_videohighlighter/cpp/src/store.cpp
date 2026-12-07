#include "app.hpp"

using namespace std;

Store new_store() {
    Store store;
    store.clips = vector<Clip>();
    store.target_ms = DEFAULT_TARGET_MS;
    store.max_clips = DEFAULT_MAX_CLIPS;
    store.min_score = DEFAULT_MIN_SCORE;
    return store;
}

int clip_count(const Store &store) {
    return static_cast<int>(store.clips.size());
}

const Clip *find_clip(const Store &store, const string &cid) {
    for (size_t i = 0; i < store.clips.size(); i += 1) {
        if (store.clips[i].id == cid) {
            return &store.clips[i];
        }
    }
    return NULL;
}

Clip *find_clip_mut(Store &store, const string &cid) {
    for (size_t i = 0; i < store.clips.size(); i += 1) {
        if (store.clips[i].id == cid) {
            return &store.clips[i];
        }
    }
    return NULL;
}

bool has_clip(const Store &store, const string &cid) {
    if (find_clip(store, cid) == NULL) {
        return false;
    }
    return true;
}

void put_clip(Store &store, const Clip &clip) {
    store.clips.push_back(clip);
}

bool drop_clip(Store &store, const string &cid) {
    size_t i = 0;
    while (i < store.clips.size()) {
        if (store.clips[i].id == cid) {
            store.clips.erase(store.clips.begin() + static_cast<long>(i));
            return true;
        }
        i += 1;
    }
    return false;
}

vector<string> clip_ids(const Store &store) {
    vector<string> ids;
    for (size_t i = 0; i < store.clips.size(); i += 1) {
        ids.push_back(store.clips[i].id);
    }
    return ids;
}

void set_config(Store &store, int target_ms, int max_clips, int min_score) {
    store.target_ms = target_ms;
    store.max_clips = max_clips;
    store.min_score = min_score;
}

Store snapshot(const Store &store) {
    Store copy;
    copy.clips = store.clips;
    copy.target_ms = store.target_ms;
    copy.max_clips = store.max_clips;
    copy.min_score = store.min_score;
    return copy;
}

void restore(Store &store, const Store &snap) {
    store.clips = snap.clips;
    store.target_ms = snap.target_ms;
    store.max_clips = snap.max_clips;
    store.min_score = snap.min_score;
}
