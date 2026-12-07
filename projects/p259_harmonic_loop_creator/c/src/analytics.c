#include "app.h"

static int median_beats(Store *store) {
    if (store->count == 0) {
        return 0;
    }
    int values[MAX_STEPS];
    for (int index = 0; index < store->count; index += 1) {
        values[index] = store->steps[index].beats;
    }
    for (int index = 1; index < store->count; index += 1) {
        int key = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > key) {
            values[slot + 1] = values[slot];
            slot -= 1;
        }
        values[slot + 1] = key;
    }
    int middle = store->count / 2;
    if (store->count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static const char *dominant_quality(Store *store) {
    const char *best = "none";
    int best_count = 0;
    for (int index = 0; index < 9; index += 1) {
        int seen = 0;
        for (int pos = 0; pos < store->count; pos += 1) {
            if (strcmp(store->steps[pos].quality, QUAL_NAMES[index]) == 0) {
                seen += 1;
            }
        }
        if (seen == 0) {
            continue;
        }
        if (seen > best_count || (seen == best_count && strcmp(QUAL_NAMES[index], best) < 0)) {
            best = QUAL_NAMES[index];
            best_count = seen;
        }
    }
    return best;
}

static int distinct_roots(Store *store) {
    int mask = 0;
    for (int index = 0; index < store->count; index += 1) {
        mask |= 1 << store->steps[index].root;
    }
    int bits = 0;
    while (mask != 0) {
        bits += mask & 1;
        mask >>= 1;
    }
    return bits;
}

void cmd_stats(Store *store, char tokens[][TOKEN_MAX], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int beats = store_beats(store);
    int velocity = 0;
    for (int index = 0; index < store->count; index += 1) {
        velocity += store->steps[index].velocity;
    }
    int millis = beats * 60000 / store->bpm;
    int mean_beats = store->count > 0 ? beats / store->count : 0;
    int mean_velocity = store->count > 0 ? velocity / store->count : 0;
    printf("STATS count=%d beats=%d ms=%d mean_beats=%d median_beats=%d mean_vel=%d roots=%d top_quality=%s shift=%d\n",
           store->count, beats, millis, mean_beats, median_beats(store), mean_velocity,
           distinct_roots(store), dominant_quality(store), store->shift);
}
