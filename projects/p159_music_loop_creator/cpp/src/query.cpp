#include "app.hpp"

bool matches(const Track &track, const std::string &instrument, int min_bars) {
    if (instrument != "*" && track.instrument != instrument) {
        return false;
    }
    if (track.bars < min_bars) {
        return false;
    }
    return true;
}

std::vector<Track> filter_tracks(Store &store, const std::string &instrument, int min_bars) {
    std::vector<Track> result;
    for (const Track &track : store.tracks) {
        if (matches(track, instrument, min_bars)) {
            result.push_back(track);
        }
    }
    return result;
}

int count_active(const std::vector<Track> &tracks) {
    int active = 0;
    for (const Track &track : tracks) {
        if (track.active == 1) {
            active += 1;
        }
    }
    return active;
}

int total_beats(const std::vector<Track> &tracks) {
    int total = 0;
    for (const Track &track : tracks) {
        total += track.beats;
    }
    return total;
}

std::vector<Track> lookup(Store &store, const std::vector<std::string> &ids) {
    std::vector<Track> found;
    for (const std::string &track_id : ids) {
        Track *pointer = store_get(store, track_id);
        if (pointer != nullptr) {
            found.push_back(*pointer);
        }
    }
    std::sort(found.begin(), found.end(), [](const Track &a, const Track &b) {
        return a.id < b.id;
    });
    return found;
}
