#include "app.hpp"

static long long total_duration(const std::vector<Track> &tracks) {
    long long total = 0;
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        total += tracks[i].dur;
    }
    return total;
}

static int mean_bpm(const std::vector<Track> &tracks) {
    if (tracks.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        total += tracks[i].bpm;
    }
    return static_cast<int>(total / static_cast<long long>(tracks.size()));
}

static int median_bpm(const std::vector<Track> &tracks) {
    if (tracks.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        values.push_back(tracks[i].bpm);
    }
    for (std::size_t i = 1; i < values.size(); i += 1) {
        int key = values[i];
        std::size_t j = i;
        while (j > 0 && values[j - 1] > key) {
            values[j] = values[j - 1];
            j -= 1;
        }
        values[j] = key;
    }
    std::size_t n = values.size();
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

static const Track *loudest(const std::vector<Track> &tracks) {
    const Track *best = nullptr;
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        const Track &track = tracks[i];
        if (best == nullptr) {
            best = &track;
            continue;
        }
        if (track.gain > best->gain) {
            best = &track;
        } else if (track.gain == best->gain && track.id < best->id) {
            best = &track;
        }
    }
    return best;
}

std::string stats_line(const Store &store) {
    std::vector<Track> tracks;
    std::vector<std::string> ids = store.ids();
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Track *track = store.get(ids[i]);
        if (track != nullptr) {
            tracks.push_back(*track);
        }
    }
    if (tracks.empty()) {
        return "STATS count=0 dur=0 mean_bpm=0 median_bpm=0 max_gain=-:0";
    }
    const Track *best = loudest(tracks);
    return "STATS count=" + std::to_string(tracks.size()) +
           " dur=" + std::to_string(total_duration(tracks)) +
           " mean_bpm=" + std::to_string(mean_bpm(tracks)) +
           " median_bpm=" + std::to_string(median_bpm(tracks)) +
           " max_gain=" + best->id + ":" + std::to_string(best->gain);
}
