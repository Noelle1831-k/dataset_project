#include "app.h"

static long long total_duration(const Track *tracks, int count) {
    long long total = 0;
    int i = 0;
    while (i < count) {
        total += tracks[i].dur;
        i += 1;
    }
    return total;
}

static int mean_bpm(const Track *tracks, int count) {
    long long total = 0;
    int i = 0;
    while (i < count) {
        total += tracks[i].bpm;
        i += 1;
    }
    return (int)(total / count);
}

static int median_bpm(const Track *tracks, int count) {
    int values[STORE_CAP];
    int i = 0;
    while (i < count) {
        values[i] = tracks[i].bpm;
        i += 1;
    }
    i = 1;
    while (i < count) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
        i += 1;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int loudest_index(const Track *tracks, int count) {
    int best = -1;
    int i = 0;
    while (i < count) {
        if (best < 0) {
            best = i;
        } else if (tracks[i].gain > tracks[best].gain) {
            best = i;
        } else if (tracks[i].gain == tracks[best].gain &&
                   strcmp(tracks[i].id, tracks[best].id) < 0) {
            best = i;
        }
        i += 1;
    }
    return best;
}

void stats_line(const Store *store, char *buffer, int size) {
    Track tracks[STORE_CAP];
    int indices[STORE_CAP];
    int count = store_sorted_ids(store, indices);
    int used = 0;
    int i = 0;
    while (i < count) {
        tracks[used] = store->items[indices[i]];
        used += 1;
        i += 1;
    }
    if (used == 0) {
        snprintf(buffer, (size_t)size,
                 "STATS count=0 dur=0 mean_bpm=0 median_bpm=0 max_gain=-:0");
        return;
    }
    int best = loudest_index(tracks, used);
    snprintf(buffer, (size_t)size,
             "STATS count=%d dur=%lld mean_bpm=%d median_bpm=%d max_gain=%s:%d",
             used, total_duration(tracks, used), mean_bpm(tracks, used),
             median_bpm(tracks, used), tracks[best].id, tracks[best].gain);
}
