#include "app.hpp"

long long track_energy(const Track &track) {
    long long energy = 0;
    for (size_t index = 0; index < track.samples.size(); index += 1) {
        int value = track.samples[index];
        energy += static_cast<long long>(value) * value;
    }
    return energy;
}

int track_peak(const Track &track) {
    int peak = 0;
    for (size_t index = 0; index < track.samples.size(); index += 1) {
        int value = track.samples[index];
        int magnitude = value >= 0 ? value : -value;
        if (magnitude > peak) {
            peak = magnitude;
        }
    }
    return peak;
}

static bool rank_less(const Track *left, const Track *right) {
    long long left_energy = track_energy(*left);
    long long right_energy = track_energy(*right);
    if (left_energy != right_energy) {
        return left_energy > right_energy;
    }
    int left_peak = track_peak(*left);
    int right_peak = track_peak(*right);
    if (left_peak != right_peak) {
        return left_peak > right_peak;
    }
    return left->id < right->id;
}

std::vector<const Track *> ranked(const Store &store) {
    std::vector<const Track *> ordered;
    for (size_t index = 0; index < store.tracks.size(); index += 1) {
        ordered.push_back(&store.tracks[index]);
    }
    std::sort(ordered.begin(), ordered.end(), rank_less);
    return ordered;
}

std::vector<std::pair<int, const Track *> > top_k(const Store &store, int k) {
    std::vector<const Track *> ordered = ranked(store);
    int limit = k < static_cast<int>(ordered.size()) ? k : static_cast<int>(ordered.size());
    std::vector<std::pair<int, const Track *> > rows;
    for (int index = 0; index < limit; index += 1) {
        rows.push_back(std::make_pair(index + 1, ordered[static_cast<size_t>(index)]));
    }
    return rows;
}

const Track *best_track(const Store &store) {
    std::vector<const Track *> ordered = ranked(store);
    if (ordered.empty()) {
        return NULL;
    }
    return ordered[0];
}

Summary track_summary(const Track &track) {
    Summary summary;
    summary.energy = track_energy(track);
    summary.peak = track_peak(track);
    int count = static_cast<int>(track.samples.size());
    summary.rms = 0;
    if (count > 0) {
        summary.rms = static_cast<int>(isqrt_ll(summary.energy / count));
    }
    return summary;
}
