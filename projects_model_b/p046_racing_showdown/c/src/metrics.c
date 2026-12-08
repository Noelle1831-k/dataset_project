#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static int64_t mean_floor(const int64_t *values, int count) {
    int i;
    int64_t total = 0;
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

static int64_t lower_median(int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    return values[(count - 1) / 2];
}

static int64_t percentile90(int64_t *values, int count) {
    int index;
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    index = (9 * count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    return values[index];
}

void met_evaluate(const RaceState *state, const int *indices, int count, MetricSummary *out) {
    int64_t scores[MAX_CARS];
    int64_t distances[MAX_CARS];
    int i;
    for (i = 0; i < count; ++i) {
        scores[i] = state->cars[indices[i]].score;
        distances[i] = state->cars[indices[i]].dist;
    }
    out->count = count;
    out->mean_score = mean_floor(scores, count);
    out->median_score = lower_median(scores, count);
    out->p90_score = percentile90(scores, count);
    out->mean_distance = mean_floor(distances, count);
}

void met_print_car(const Car *car) {
    printf("CAR id=%s team=%s speed=%" PRId64 " grip=%" PRId64 " boost=%" PRId64
           " mode=%s aggression=%" PRId64 " dist=%" PRId64 " lap=%" PRId64
           " energy=%" PRId64 " score=%" PRId64 " status=%s pos=%" PRId64 "\n",
           car->cid, car->team, car->speed, car->grip, car->boost,
           dom_mode_name(car->mode), car->aggression, car->dist, car->lap,
           car->energy, car->score,
           car->status == CAR_FINISHED ? "FINISHED" : "ACTIVE", car->finish_pos);
}

void met_print_rank(int rank, const Car *car) {
    printf("RANK n=%d id=%s team=%s score=%" PRId64 " dist=%" PRId64 " lap=%" PRId64
           " energy=%" PRId64 " status=%s pos=%" PRId64 "\n",
           rank, car->cid, car->team, car->score, car->dist, car->lap,
           car->energy, car->status == CAR_FINISHED ? "FINISHED" : "ACTIVE",
           car->finish_pos);
}

void met_print_metric(const MetricSummary *summary) {
    printf("METRIC count=%" PRId64 " mean_score=%" PRId64 " median_score=%" PRId64
           " p90_score=%" PRId64 " mean_distance=%" PRId64 "\n",
           summary->count, summary->mean_score, summary->median_score,
           summary->p90_score, summary->mean_distance);
}
