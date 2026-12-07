#include "app.h"

void compute_stats(const Dataset *ds, Stats *stats) {
    int values[CAPACITY];
    int index = 0;
    while (index < ds->count) {
        values[index] = ds->values[index];
        index += 1;
    }
    sort_values(values, ds->count);
    stats->count = ds->count;
    if (ds->count == 0) {
        stats->total = 0;
        stats->minimum = 0;
        stats->maximum = 0;
        stats->mean = 0;
        stats->median = 0;
        stats->mad = 0;
        stats->p10 = 0;
        stats->p90 = 0;
        return;
    }
    long long total = 0;
    index = 0;
    while (index < ds->count) {
        total += values[index];
        index += 1;
    }
    int median = median_of(values, ds->count);
    int deviations[CAPACITY];
    index = 0;
    while (index < ds->count) {
        deviations[index] = abs(values[index] - median);
        index += 1;
    }
    sort_values(deviations, ds->count);
    stats->total = total;
    stats->minimum = values[0];
    stats->maximum = values[ds->count - 1];
    stats->mean = (int)trunc_div(total, (long long)ds->count);
    stats->median = median;
    stats->mad = median_of(deviations, ds->count);
    stats->p10 = percentile_at(values, ds->count, 10);
    stats->p90 = percentile_at(values, ds->count, 90);
}

int deviation_scores(const Dataset *ds, long long alpha, Anomaly *out) {
    int values[CAPACITY];
    int index = 0;
    while (index < ds->count) {
        values[index] = ds->values[index];
        index += 1;
    }
    sort_values(values, ds->count);
    int median = median_of(values, ds->count);
    int deviations[CAPACITY];
    index = 0;
    while (index < ds->count) {
        deviations[index] = abs(values[index] - median);
        index += 1;
    }
    sort_values(deviations, ds->count);
    int mad = median_of(deviations, ds->count);
    int found = 0;
    index = 0;
    while (index < ds->count) {
        long long deviation = (long long)abs(ds->values[index] - median);
        long long score = score_of(deviation, mad);
        if (score >= alpha) {
            memset(&out[found], 0, sizeof(Anomaly));
            memcpy(out[found].id, ds->ids[index], ID_BUF);
            out[found].value = ds->values[index];
            out[found].score = score;
            found += 1;
        }
        index += 1;
    }
    return found;
}

int detect_anomalies(const Dataset *ds, long long alpha, int limit, Anomaly *out, int *found) {
    int hits = deviation_scores(ds, alpha, out);
    int shown = rank_anomalies(out, hits, limit);
    *found = hits;
    return shown;
}

void format_stats(const Stats *stats, char *buffer, size_t size) {
    snprintf(buffer, size, "STATS %d %lld %d %d %d %d %d %d %d",
             stats->count, stats->total, stats->minimum, stats->maximum,
             stats->mean, stats->median, stats->mad, stats->p10, stats->p90);
}

int clamp_value(int value) {
    if (value < VALUE_MIN) {
        return VALUE_MIN;
    }
    if (value > VALUE_MAX) {
        return VALUE_MAX;
    }
    return value;
}
