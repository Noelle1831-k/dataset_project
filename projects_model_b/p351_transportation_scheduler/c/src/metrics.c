#include "common.h"

static int int_order(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

void met_calculate(const TripVec *trips, Stats *stats) {
    int i;
    int64_t *costs;
    int64_t *durations;
    memset(stats, 0, sizeof(*stats));
    stats->count = trips->len;
    costs = (int64_t *)malloc(sizeof(int64_t) * (size_t)(trips->len > 0 ? trips->len : 1));
    durations = (int64_t *)malloc(sizeof(int64_t) * (size_t)(trips->len > 0 ? trips->len : 1));
    for (i = 0; i < trips->len; ++i) {
        const Trip *trip = &trips->items[i];
        int index;
        stats->total_distance_m += trip->distance_m;
        stats->total_duration_min += trip->duration_min;
        stats->total_cost_cents += trip->cost_cents;
        costs[i] = trip->cost_cents;
        durations[i] = trip->duration_min;
        index = dom_mode_index(trip->mode);
        if (index >= 0) {
            stats->modes[index] += 1;
        }
    }
    if (stats->count > 0 && costs != NULL && durations != NULL) {
        stats->mean_cost_cents = stats->total_cost_cents / stats->count;
        qsort(costs, (size_t)trips->len, sizeof(int64_t), int_order);
        qsort(durations, (size_t)trips->len, sizeof(int64_t), int_order);
        stats->median_cost_cents = costs[(stats->count - 1) / 2];
        stats->p90_duration_min = durations[((9 * stats->count + 9) / 10) - 1];
        for (i = 0; i < trips->len; ++i) {
            if (costs[i] > 2 * stats->mean_cost_cents) {
                stats->outliers += 1;
            }
        }
    }
    free(costs);
    free(durations);
}

void met_filter(const TripVec *trips, FILE *out) {
    int i;
    fprintf(out, "FILTER count=%d\n", trips->len);
    for (i = 0; i < trips->len; ++i) {
        const Trip *trip = &trips->items[i];
        fprintf(out, "TRIP id=%s mode=%s origin=%s destination=%s distance_m=%" PRId64
                     " duration_min=%" PRId64 " cost_cents=%" PRId64 " seats=%" PRId64 "\n",
                trip->id, trip->mode, trip->origin, trip->destination,
                trip->distance_m, trip->duration_min, trip->cost_cents, trip->seats);
    }
}

void met_plan(const Trip *trip, int64_t score, FILE *out) {
    fprintf(out, "PLAN id=%s score=%" PRId64 " mode=%s duration_min=%" PRId64
                 " cost_cents=%" PRId64 "\n",
            trip->id, score, trip->mode, trip->duration_min, trip->cost_cents);
}

void met_report(const TripVec *trips, FILE *out) {
    Stats stats;
    met_calculate(trips, &stats);
    fprintf(out, "REPORT count=%" PRId64 " total_distance_m=%" PRId64
                 " total_duration_min=%" PRId64 " total_cost_cents=%" PRId64
                 " mean_cost_cents=%" PRId64 " median_cost_cents=%" PRId64
                 " p90_duration_min=%" PRId64 " outliers=%" PRId64
                 " bus=%" PRId64 " car=%" PRId64 " rail=%" PRId64 " walk=%" PRId64 "\n",
            stats.count, stats.total_distance_m, stats.total_duration_min,
            stats.total_cost_cents, stats.mean_cost_cents, stats.median_cost_cents,
            stats.p90_duration_min, stats.outliers, stats.modes[0], stats.modes[1],
            stats.modes[2], stats.modes[3]);
}
