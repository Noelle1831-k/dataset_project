#include "app.h"

long long track_energy(const Track *track) {
    long long energy = 0;
    for (int index = 0; index < track->count; index += 1) {
        int value = track->samples[index];
        energy += (long long)value * value;
    }
    return energy;
}

int track_peak(const Track *track) {
    int peak = 0;
    for (int index = 0; index < track->count; index += 1) {
        int value = track->samples[index];
        int magnitude = value >= 0 ? value : -value;
        if (magnitude > peak) {
            peak = magnitude;
        }
    }
    return peak;
}

static int rank_better(const Track *left, const Track *right) {
    long long left_energy = track_energy(left);
    long long right_energy = track_energy(right);
    if (left_energy != right_energy) {
        return left_energy > right_energy;
    }
    int left_peak = track_peak(left);
    int right_peak = track_peak(right);
    if (left_peak != right_peak) {
        return left_peak > right_peak;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_ranked(const Track **items, int count) {
    for (int index = 1; index < count; index += 1) {
        const Track *key = items[index];
        int hole = index;
        while (hole > 0 && rank_better(key, items[hole - 1])) {
            items[hole] = items[hole - 1];
            hole -= 1;
        }
        items[hole] = key;
    }
}

int rank_all(const Store *store, const Track **out) {
    for (int index = 0; index < store->count; index += 1) {
        out[index] = &store->tracks[index];
    }
    sort_ranked(out, store->count);
    return store->count;
}

const Track *best_track(const Store *store) {
    const Track *ordered[MAX_TRACKS];
    int count = rank_all(store, ordered);
    if (count == 0) {
        return NULL;
    }
    return ordered[0];
}

void track_summary(const Track *track, Summary *summary) {
    summary->energy = track_energy(track);
    summary->peak = track_peak(track);
    summary->rms = 0;
    if (track->count > 0) {
        summary->rms = (int)isqrt_ll(summary->energy / track->count);
    }
}
