#include "app.hpp"

Track make_track(const std::string &tid, const std::string &title, int rate,
                 const std::string &style) {
    Track track;
    track.id = tid;
    track.title = title;
    track.rate = rate;
    track.style = style;
    track.zoom = 100;
    track.pan = 0;
    track.rot = 0;
    return track;
}

Track clone_track(const Track &track) {
    return track;
}

Track *get_track(Store &store, const std::string &tid) {
    for (size_t index = 0; index < store.tracks.size(); index += 1) {
        if (store.tracks[index].id == tid) {
            return &store.tracks[index];
        }
    }
    return NULL;
}

bool has_track(const Store &store, const std::string &tid) {
    for (size_t index = 0; index < store.tracks.size(); index += 1) {
        if (store.tracks[index].id == tid) {
            return true;
        }
    }
    return false;
}

bool add_track(Store &store, const Track &track) {
    if (static_cast<int>(store.tracks.size()) >= MAX_TRACKS || has_track(store, track.id)) {
        return false;
    }
    store.tracks.push_back(track);
    return true;
}

bool drop_track(Store &store, const std::string &tid) {
    for (size_t index = 0; index < store.tracks.size(); index += 1) {
        if (store.tracks[index].id == tid) {
            store.tracks.erase(store.tracks.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

bool amplitude_ok(int value) {
    return value >= AMP_MIN && value <= AMP_MAX;
}
