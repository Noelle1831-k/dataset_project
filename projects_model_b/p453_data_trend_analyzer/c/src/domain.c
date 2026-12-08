#include "common.h"

void dom_init(Series *series, const char *ident, const char *label) {
    memset(series, 0, sizeof(*series));
    snprintf(series->id, sizeof(series->id), "%s", ident);
    snprintf(series->label, sizeof(series->label), "%s", label);
    series->npoints = 0;
}

int64_t dom_latest_period(const Series *series) {
    if (series->npoints == 0) { return 0; }
    return series->points[series->npoints - 1].period;
}

int dom_find_index(const Series *series, int64_t period) {
    for (int index = 0; index < series->npoints; index += 1) {
        if (series->points[index].period == period) { return index; }
    }
    return -1;
}

bool dom_can_append(const Series *series, int64_t period) {
    return series->npoints == 0 || period > dom_latest_period(series);
}

StatusCode dom_append(Series *series, int64_t period, int64_t value) {
    if (!dom_can_append(series, period)) { return ST_ORDER; }
    if (series->npoints >= MAX_POINTS) { return ST_FULL; }
    Point *point = &series->points[series->npoints];
    point->period = period;
    point->value = value;
    series->npoints += 1;
    return ST_OK;
}

StatusCode dom_remove_point(Series *series, int64_t period) {
    int index = dom_find_index(series, period);
    if (index < 0) { return ST_NOT_FOUND; }
    for (int cursor = index; cursor + 1 < series->npoints; cursor += 1) {
        series->points[cursor] = series->points[cursor + 1];
    }
    series->npoints -= 1;
    return ST_OK;
}

int dom_values(const Series *series, int64_t *out, int capacity) {
    int count = series->npoints;
    if (count > capacity) { count = capacity; }
    for (int index = 0; index < count; index += 1) {
        out[index] = series->points[index].value;
    }
    return count;
}

int dom_window_start(const Series *series, int64_t window) {
    if (window <= 0 || window >= series->npoints) { return 0; }
    return series->npoints - (int)window;
}
