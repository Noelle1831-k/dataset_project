#include "app.h"

void query_range(State *state, Series *series, long long low, long long high,
                 char *out, int cap) {
    Point chosen[MAX_POINTS];
    int count = 0;
    for (int i = 0; i < series->point_count; i += 1) {
        Point point = series->points[i];
        if (point.ts < low) {
            continue;
        }
        if (point.ts > high) {
            break;
        }
        chosen[count] = point;
        count += 1;
    }
    long long minimum = 0;
    long long maximum = 0;
    long long mean = 0;
    range_summary(chosen, count, &minimum, &maximum, &mean);
    int alerts = 0;
    for (int i = 0; i < state->anomaly_count; i += 1) {
        Anomaly *item = &state->anomalies[i];
        if (strcmp(item->sid, series->id) != 0) {
            continue;
        }
        if (item->ts >= low && item->ts <= high) {
            alerts += 1;
        }
    }
    if (count == 0) {
        snprintf(out, (size_t)cap,
                 "OK QUERY %s n=0 min=- max=- mean=- anomalies=%d",
                 series->id, alerts);
    } else {
        snprintf(out, (size_t)cap,
                 "OK QUERY %s n=%d min=%lld max=%lld mean=%lld anomalies=%d",
                 series->id, count, minimum, maximum, mean, alerts);
    }
}
