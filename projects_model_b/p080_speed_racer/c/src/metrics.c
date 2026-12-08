#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}

static int track_index(const char *track) {
    for (int i = 0; i < 3; i++) {
        if (strcmp(track, DOM_TRACKS[i]) == 0) return i;
    }
    return -1;
}

int64_t met_simulate(const Racer *racer, const char *track, const char *weather) {
    int index = track_index(track);
    if (index < 0) index = 0;
    int effective[3];
    dom_effective(racer, effective);
    int64_t ability = (int64_t)effective[0] * DOM_TRACK_WEIGHTS[index][0] +
                      (int64_t)effective[1] * DOM_TRACK_WEIGHTS[index][1] +
                      (int64_t)effective[2] * DOM_TRACK_WEIGHTS[index][2];
    if (strcmp(weather, "RAIN") == 0) {
        int penalty = 80 - effective[2];
        if (penalty < 0) penalty = 0;
        ability -= (int64_t)penalty * 3;
    } else if (strcmp(weather, "FOG") == 0) {
        int penalty = 75 - effective[0];
        if (penalty < 0) penalty = 0;
        ability -= (int64_t)penalty * 2;
    }
    if (ability < 1) ability = 1;
    return (int64_t)DOM_TRACK_WEIGHTS[index][3] * 1000 / ability;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t total = 0;
    for (int i = 0; i < count; i++) total += values[i];
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t *ordered = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (ordered == NULL) return 0;
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_values);
    int middle = count / 2;
    int64_t result = count % 2 == 1 ? ordered[middle]
                                    : (ordered[middle - 1] + ordered[middle]) / 2;
    free(ordered);
    return result;
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) return 0;
    int64_t *ordered = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (ordered == NULL) return 0;
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_values);
    int index = (count - 1) * percent / 100;
    int64_t result = ordered[index];
    free(ordered);
    return result;
}

int met_outliers(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t ceiling = met_mean(values, count) + 50;
    int outliers = 0;
    for (int i = 0; i < count; i++) {
        if (values[i] > ceiling) outliers++;
    }
    return outliers;
}

StatusCode met_report(Registry *registry, const char *racer_id) {
    Racer *racer = reg_find(registry, racer_id);
    if (racer == NULL) return ST_NOT_FOUND;
    int effective[3];
    dom_effective(racer, effective);
    printf("PROFILE id=%s vehicle=%s setup=%s speed=%d accel=%d handling=%d "
           "points=%" PRId64 " races=%" PRId64 " best_ms=%" PRId64 "\n",
           racer->id, racer->vehicle, racer->setup, effective[0], effective[1],
           effective[2], racer->points, racer->races, racer->best_ms);
    int count = reg_count(registry);
    int64_t *points = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (points == NULL) return ST_BAD_ARG;
    for (int i = 0; i < count; i++) points[i] = registry->items[i].points;
    printf("FIELD racers=%d mean_points=%" PRId64 " median_points=%" PRId64
           " p90_points=%" PRId64 " outliers=%d\n",
           count, met_mean(points, count), met_median(points, count),
           met_percentile(points, count, 90), met_outliers(points, count));
    free(points);
    return ST_OK;
}
