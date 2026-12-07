#include "app.hpp"

Store make_store() {
    Store store;
    store.tempo = 120;
    store.tracks.clear();
    return store;
}

bool store_has(Store &store, const std::string &id) {
    for (const Track &track : store.tracks) {
        if (track.id == id) {
            return true;
        }
    }
    return false;
}

Track *store_get(Store &store, const std::string &id) {
    for (Track &track : store.tracks) {
        if (track.id == id) {
            return &track;
        }
    }
    return nullptr;
}

void store_put(Store &store, const Track &track) {
    for (Track &existing : store.tracks) {
        if (existing.id == track.id) {
            existing = track;
            return;
        }
    }
    store.tracks.push_back(track);
}

bool store_remove(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.tracks.size(); ++i) {
        if (store.tracks[i].id == id) {
            store.tracks.erase(store.tracks.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

int store_count(Store &store) {
    return static_cast<int>(store.tracks.size());
}

bool store_is_full(Store &store) {
    return store.tracks.size() >= 200;
}
