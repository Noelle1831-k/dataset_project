#include "app.h"

static int compare_scores(const void *left, const void *right) {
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

void compute_stats(const Run *runs, int count, Stats *stats) {
    memset(stats, 0, sizeof(Stats));
    stats->runs = count;
    if (count == 0) {
        return;
    }
    long long scores[RUN_LIMIT];
    int top_combo = 0;
    int index = 0;
    while (index < count) {
        scores[index] = runs[index].score;
        if (runs[index].max_combo > top_combo) {
            top_combo = runs[index].max_combo;
        }
        index += 1;
    }
    qsort(scores, (size_t)count, sizeof(long long), compare_scores);
    long long total = total_score(runs, count);
    int middle = count / 2;
    long long median = scores[middle];
    if (count % 2 == 0) {
        median = (scores[middle - 1] + scores[middle]) / 2;
    }
    stats->total = total;
    stats->mean = total / count;
    stats->median = median;
    stats->max = scores[count - 1];
    stats->min = scores[0];
    stats->top_combo = top_combo;
    stats->cars = count_distinct(runs, count, 1);
    stats->tracks = count_distinct(runs, count, 0);
}

void format_stats(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "STATS runs=%d total=%lld mean=%lld median=%lld max=%lld min=%lld top_combo=%d cars=%d tracks=%d",
             stats->runs, stats->total, stats->mean, stats->median, stats->max,
             stats->min, stats->top_combo, stats->cars, stats->tracks);
}
