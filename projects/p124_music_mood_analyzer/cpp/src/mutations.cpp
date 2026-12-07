#include "app.hpp"

bool addTrack(Store &store, History &history, const std::string &trackId,
              const std::vector<int> &features, Track &out) {
    if (store.has(trackId)) {
        return false;
    }
    const Track *pre = store.get(trackId);
    bool present = pre != NULL;
    Track preImage;
    if (present) {
        preImage = *pre;
    }
    history.recordAdd(trackId, present, preImage);
    Track track(trackId, features[0], features[1], features[2], features[3]);
    store.put(track);
    out = track;
    return true;
}

bool setTrack(Store &store, History &history, const std::string &trackId,
              const std::vector<int> &features, Track &out) {
    const Track *existing = store.get(trackId);
    if (existing == NULL) {
        return false;
    }
    history.recordSet(trackId, true, *existing);
    Track replacement(trackId, features[0], features[1], features[2], features[3]);
    store.put(replacement);
    out = replacement;
    return true;
}

bool deleteTrack(Store &store, History &history, const std::string &trackId) {
    const Track *existing = store.get(trackId);
    if (existing == NULL) {
        return false;
    }
    history.recordDel(trackId, true, *existing);
    store.remove(trackId);
    return true;
}

void applySnapshot(Store &store, const HistoryEntry &entry) {
    if (!entry.present) {
        store.remove(entry.trackId);
        return;
    }
    Track restored = entry.snapshot;
    store.put(restored);
}

bool invariantOk(const Track &track) {
    if (track.id.empty()) {
        return false;
    }
    if (track.tempo < 30 || track.tempo > 300) {
        return false;
    }
    std::vector<int> values = track.features();
    for (std::size_t index = 1; index < values.size(); index += 1) {
        if (values[index] < 0 || values[index] > 100) {
            return false;
        }
    }
    return track.score >= 0;
}
