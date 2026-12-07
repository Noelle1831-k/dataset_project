#include "app.h"

int track_matches(const Track *track, const char *instrument, int min_bars) {
    if (strcmp(instrument, "*") != 0 && strcmp(track->instrument, instrument) != 0) {
        return 0;
    }
    if (track->bars < min_bars) {
        return 0;
    }
    return 1;
}

int filter_tracks(Store *store, const char *instrument, int min_bars, Track *out, int cap) {
    int found = 0;
    for (int i = 0; i < store->count && found < cap; i++) {
        const Track *track = &store->items[i];
        if (track_matches(track, instrument, min_bars)) {
            out[found] = *track;
            found++;
        }
    }
    return found;
}

int count_active(const Track *tracks, int count) {
    int active = 0;
    for (int i = 0; i < count; i++) {
        if (tracks[i].active == 1) {
            active++;
        }
    }
    return active;
}

int total_beats(const Track *tracks, int count) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += tracks[i].beats;
    }
    return total;
}
