#include "app.h"

void range_summary(const Point *points, int count, long long *low,
                   long long *high, long long *mean) {
    if (count == 0) {
        *low = 0;
        *high = 0;
        *mean = 0;
        return;
    }
    *low = points[0].value;
    *high = points[0].value;
    long long total = 0;
    for (int i = 0; i < count; i += 1) {
        long long value = points[i].value;
        total += value;
        if (value < *low) {
            *low = value;
        }
        if (value > *high) {
            *high = value;
        }
    }
    *mean = trunc_div(total, (long long)count);
}

void global_stats(State *state, char *out, int cap) {
    long long points = 0;
    for (int i = 0; i < state->series_count; i += 1) {
        points += state->series[i].point_count;
    }
    long long unacked = 0;
    long long score = 0;
    for (int i = 0; i < state->anomaly_count; i += 1) {
        score += state->anomalies[i].score;
        if (!state->anomalies[i].acked) {
            unacked += 1;
        }
    }
    snprintf(out, (size_t)cap,
             "OK STATS series=%d points=%lld anomalies=%d unacked=%lld score=%lld",
             state->series_count, points, state->anomaly_count, unacked, score);
}
