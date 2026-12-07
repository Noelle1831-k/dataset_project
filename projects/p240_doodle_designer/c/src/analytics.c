#include "app.h"

static int compare_ink(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void stats_view(Doodle *doodle) {
    int count = doodle->current.stroke_count;
    long long total = 0;
    long long inks[MAX_STROKES];
    int index = 0;
    while (index < count) {
        inks[index] = doodle->current.strokes[index].ink;
        total += inks[index];
        index += 1;
    }
    qsort(inks, (size_t)count, sizeof(long long), compare_ink);
    long long mean = 0;
    long long median = 0;
    long long minimum = 0;
    long long maximum = 0;
    if (count > 0) {
        mean = total / count;
        median = inks[(count - 1) / 2];
        minimum = inks[0];
        maximum = inks[count - 1];
    }
    printf("STATS layers=%d strokes=%d ink=%lld mean=%lld median=%lld "
           "min=%lld max=%lld undo=%d\n",
           doodle->current.layer_count, count, total, mean, median, minimum,
           maximum, depth(doodle));
}

void histogram_view(Doodle *doodle, int buckets) {
    int counts[32];
    int index = 0;
    while (index < buckets) {
        counts[index] = 0;
        index += 1;
    }
    long long maximum = 0;
    index = 0;
    while (index < doodle->current.stroke_count) {
        long long ink = doodle->current.strokes[index].ink;
        if (ink > maximum) {
            maximum = ink;
        }
        index += 1;
    }
    index = 0;
    while (index < doodle->current.stroke_count) {
        long long ink = doodle->current.strokes[index].ink;
        long long slot = ink * buckets / (maximum + 1);
        counts[slot] += 1;
        index += 1;
    }
    printf("HIST %d", buckets);
    index = 0;
    while (index < buckets) {
        printf(" %d", counts[index]);
        index += 1;
    }
    printf("\n");
}
