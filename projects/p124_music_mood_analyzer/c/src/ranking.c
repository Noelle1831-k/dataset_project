#include "app.h"

int better_track(const Track *left, const Track *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return strcmp(left->id, right->id) < 0;
}

int sort_tracks(Track *tracks, int n) {
    int index = 1;
    while (index < n) {
        Track current = tracks[index];
        int cursor = index - 1;
        while (cursor >= 0 && better_track(&current, &tracks[cursor])) {
            tracks[cursor + 1] = tracks[cursor];
            cursor -= 1;
        }
        tracks[cursor + 1] = current;
        index += 1;
    }
    return n;
}

int rank_select(const Track *in, int n, int k, Track *out) {
    int index = 0;
    while (index < n) {
        out[index] = in[index];
        index += 1;
    }
    sort_tracks(out, n);
    int limit = k;
    if (limit > n) {
        limit = n;
    }
    return limit;
}
