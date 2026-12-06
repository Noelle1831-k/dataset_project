#include "app.h"

void state_init(State *state) {
    memset(state, 0, sizeof(State));
    state->next_anomaly = 1;
}

void state_free(State *state) {
    for (int i = 0; i < state->series_count; i += 1) {
        free(state->series[i].points);
        state->series[i].points = NULL;
    }
    free(state->anomalies);
    state->anomalies = NULL;
    for (int i = 0; i < state->snapshot_count; i += 1) {
        free_snapshot(&state->snapshots[i]);
    }
}

int find_series(State *state, const char *id) {
    for (int i = 0; i < state->series_count; i += 1) {
        if (strcmp(state->series[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int find_point(Series *series, long long timestamp) {
    for (int i = 0; i < series->point_count; i += 1) {
        if (series->points[i].ts == timestamp) {
            return i;
        }
    }
    return -1;
}

int insert_point(Series *series, Point point) {
    int pos = 0;
    while (pos < series->point_count && series->points[pos].ts < point.ts) {
        pos += 1;
    }
    if (pos < series->point_count && series->points[pos].ts == point.ts) {
        series->points[pos].value = point.value;
        return 0;
    }
    if (series->point_count >= series->point_cap) {
        int cap = series->point_cap == 0 ? 8 : series->point_cap * 2;
        Point *grown = realloc(series->points, sizeof(Point) * (size_t)cap);
        if (grown == NULL) {
            return -1;
        }
        series->points = grown;
        series->point_cap = cap;
    }
    for (int i = series->point_count; i > pos; i -= 1) {
        series->points[i] = series->points[i - 1];
    }
    series->points[pos] = point;
    series->point_count += 1;
    return 1;
}

int find_anomaly(State *state, const char *aid) {
    for (int i = 0; i < state->anomaly_count; i += 1) {
        if (strcmp(state->anomalies[i].aid, aid) == 0) {
            return i;
        }
    }
    return -1;
}

int find_anomaly_at(State *state, const char *sid, long long ts) {
    for (int i = 0; i < state->anomaly_count; i += 1) {
        Anomaly *item = &state->anomalies[i];
        if (strcmp(item->sid, sid) == 0 && item->ts == ts) {
            return i;
        }
    }
    return -1;
}

void clone_core(Snapshot *dst, const State *src) {
    memset(dst, 0, sizeof(Snapshot));
    dst->series_count = src->series_count;
    dst->anomaly_count = src->anomaly_count;
    dst->next_anomaly = src->next_anomaly;
    for (int i = 0; i < src->series_count; i += 1) {
        dst->series[i] = src->series[i];
        dst->series[i].points = NULL;
        dst->series[i].point_cap = src->series[i].point_count;
        if (src->series[i].point_count > 0) {
            size_t bytes = sizeof(Point) * (size_t)src->series[i].point_count;
            dst->series[i].points = malloc(bytes);
            if (dst->series[i].points != NULL) {
                memcpy(dst->series[i].points, src->series[i].points, bytes);
            }
        }
    }
    if (src->anomaly_count > 0) {
        size_t bytes = sizeof(Anomaly) * (size_t)src->anomaly_count;
        dst->anomalies = malloc(bytes);
        if (dst->anomalies != NULL) {
            memcpy(dst->anomalies, src->anomalies, bytes);
        }
    }
}

void free_snapshot(Snapshot *snap) {
    for (int i = 0; i < snap->series_count; i += 1) {
        free(snap->series[i].points);
        snap->series[i].points = NULL;
    }
    free(snap->anomalies);
    snap->anomalies = NULL;
}

void restore_core(State *state, Snapshot *snap) {
    for (int i = 0; i < state->series_count; i += 1) {
        free(state->series[i].points);
    }
    free(state->anomalies);
    state->series_count = snap->series_count;
    memcpy(state->series, snap->series, sizeof(Series) * (size_t)snap->series_count);
    state->anomalies = snap->anomalies;
    state->anomaly_count = snap->anomaly_count;
    state->anomaly_cap = snap->anomaly_count;
    state->next_anomaly = snap->next_anomaly;
    snap->anomalies = NULL;
}

long long trunc_div(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    long long magnitude = llabs(num) / llabs(den);
    return num < 0 ? -magnitude : magnitude;
}
