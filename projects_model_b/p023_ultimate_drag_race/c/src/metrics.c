#include "common.h"

static int met_compare_time(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const RacerList *racers) {
    int64_t total = 0;
    int index;
    if (racers->count == 0) {
        return 0;
    }
    for (index = 0; index < racers->count; index += 1) {
        total += racers->items[index].best;
    }
    return total / (int64_t)racers->count;
}

int64_t met_median(const RacerList *racers) {
    int64_t times[DRC_MAX_RACERS];
    int count = racers->count;
    int middle;
    int index;
    if (count == 0) {
        return 0;
    }
    for (index = 0; index < count; index += 1) {
        times[index] = racers->items[index].best;
    }
    qsort(times, (size_t)count, sizeof(int64_t), met_compare_time);
    middle = count / 2;
    if (count % 2 == 1) {
        return times[middle];
    }
    return (times[middle - 1] + times[middle]) / 2;
}

void met_summary(const RacerList *racers, char *out, size_t out_size) {
    snprintf(out, out_size, "LEADERBOARD count=%d mean_ticks=%" PRId64 " median_ticks=%" PRId64,
             racers->count, met_mean(racers), met_median(racers));
}

void met_append(Response *response, const char *text) {
    if (response->count >= DRC_MAX_LINES) {
        return;
    }
    snprintf(response->lines[response->count], DRC_LINE_MAX, "%s", text);
    response->count += 1;
}

void met_append_rank(Response *response, const RacerList *racers) {
    int index;
    for (index = 0; index < racers->count; index += 1) {
        const Racer *racer = &racers->items[index];
        if (response->count >= DRC_MAX_LINES) {
            return;
        }
        snprintf(response->lines[response->count], DRC_LINE_MAX,
                 "RANK %d id=%s best=%" PRId64 " score=%" PRId64 " runs=%" PRId64,
                 index + 1, racer->id, racer->best, racer->best_score, racer->total_runs);
        response->count += 1;
    }
}
