#include "app.h"

int bonus_of(int goals, int shots) {
    if (shots <= 0) {
        return 0;
    }
    return (goals * 1000) / shots;
}

int penalty_of(int minutes) {
    if (minutes > 90) {
        int extra = minutes - 90;
        int scaled = extra * 5;
        return scaled > 250 ? 250 : scaled;
    }
    if (minutes < 30) {
        int shortfall = 30 - minutes;
        int scaled = shortfall * 5;
        return scaled > 150 ? 150 : scaled;
    }
    return 0;
}

int score_of(int goals, int assists, int minutes, int shots) {
    int raw = goals * 420 + assists * 180 + shots * 45;
    raw += bonus_of(goals, shots);
    raw -= penalty_of(minutes);
    if (raw < 0) {
        return 0;
    }
    if (raw > 10000) {
        return 10000;
    }
    return raw;
}

const char *tier_of(int score) {
    if (score >= 6500) {
        return "ELITE";
    }
    if (score >= 4500) {
        return "STRONG";
    }
    if (score >= 3000) {
        return "SOLID";
    }
    if (score >= 1500) {
        return "AVERAGE";
    }
    return "POOR";
}

static int compare_values(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void stats_of(const Record *records, int count, Stats *stats) {
    memset(stats, 0, sizeof(Stats));
    if (count <= 0) {
        return;
    }
    int *values = (int *)malloc((size_t)count * sizeof(int));
    if (values == NULL) {
        return;
    }
    for (int idx = 0; idx < count; idx += 1) {
        int score = score_of(records[idx].goals, records[idx].assists,
                             records[idx].minutes, records[idx].shots);
        values[idx] = score;
        stats->total += score;
        if (strcmp(tier_of(score), "ELITE") == 0) {
            stats->elite += 1;
        }
    }
    int peak = values[0];
    int low = values[0];
    for (int idx = 1; idx < count; idx += 1) {
        if (values[idx] > peak) {
            peak = values[idx];
        }
        if (values[idx] < low) {
            low = values[idx];
        }
    }
    qsort(values, (size_t)count, sizeof(int), compare_values);
    stats->records = count;
    stats->mean = (int)(stats->total / count);
    if (count % 2 == 1) {
        stats->median = values[count / 2];
    } else {
        stats->median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    stats->max_value = peak;
    stats->min_value = low;
    free(values);
}

void format_stats(int athletes, const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "STATS athletes=%d records=%d total=%lld mean=%d median=%d max=%d min=%d elite=%d",
             athletes, stats->records, stats->total, stats->mean, stats->median,
             stats->max_value, stats->min_value, stats->elite);
}
