#include "app.h"

static int compare_durations(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

long long duration_median(const Store *store) {
    if (store->count == 0) {
        return 0;
    }
    long long values[MAX_CLIPS];
    for (int index = 0; index < store->count; index += 1) {
        values[index] = store->clips[index].duration;
    }
    qsort(values, (size_t)store->count, sizeof(long long), compare_durations);
    int middle = store->count / 2;
    if (store->count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void render_stats(const Store *store) {
    int count = store->count;
    long long total = 0;
    long long overlays = 0;
    long long audio_sum = 0;
    for (int index = 0; index < count; index += 1) {
        total += store->clips[index].duration;
        overlays += store->clips[index].overlays;
        audio_sum += store->clips[index].gain;
    }
    long long average = count == 0 ? 0 : total / count;
    long long median = duration_median(store);
    const char *best = best_clip_id(store);
    printf("STATS %d %lld %lld %lld %lld %lld %d %s\n", count, total,
           average, median, overlays, audio_sum, filtered_count(store), best);
}

long long render_export(const Store *store, long long low, long long high) {
    Clip selected[MAX_CLIPS];
    int count = query_collect(store, low, high, selected);
    long long source_duration = 0;
    long long cost = 0;
    for (int index = 0; index < count; index += 1) {
        const Clip *clip = &selected[index];
        source_duration += clip->duration;
        cost += clip->duration;
        cost += clip->duration * clip->intensity / 20000;
        cost += clip->overlays * 500;
        if (clip->gain >= 0) {
            cost += clip->gain * 2;
        } else {
            cost += (-clip->gain) * 2;
        }
    }
    printf("EXPORT %d %lld %lld\n", count, source_duration, cost);
    return cost;
}
