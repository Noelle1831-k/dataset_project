#include "app.h"

static int average_beats(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static long long duration_millis(int beats, int tempo) {
    if (tempo <= 0) {
        return 0;
    }
    return (long long)beats * 60000LL / (long long)tempo;
}

void build_stats(Store *store, char *out, size_t cap) {
    int count = store->count;
    int beats = total_beats(store->items, count);
    int active = count_active(store->items, count);
    int values[MAX_TRACKS];
    for (int i = 0; i < count; i++) {
        values[i] = store->items[i].beats;
    }
    int mean = average_beats(beats, count);
    int median = median_of(values, count);
    long long millis = duration_millis(beats, store->tempo);
    snprintf(out, cap, "STATS %d %d %d %d %d %d %lld",
             count, beats, mean, median, active, store->tempo, millis);
}
