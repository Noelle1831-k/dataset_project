#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_floor_div(int64_t total, int64_t divisor) {
    if (total >= 0) return total / divisor;
    return -((-total + divisor - 1) / divisor);
}

int64_t met_median(int64_t *values, int count) {
    if (count <= 0) return -1;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    return values[(count - 1) / 2];
}

int64_t met_percentile_90(int64_t *values, int count) {
    int index;
    if (count <= 0) return -1;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    index = (count * 9 + 9) / 10 - 1;
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    return values[index];
}

void met_racer_line(const Racer *racer) {
    printf("RACER id=%s car=%s status=%s score=%" PRId64 " penalty=%" PRId64
           " net=%" PRId64 " best=%" PRId64 " runs=%d\n",
           racer->id, dom_car_name(racer->car), dom_status_name(racer->status),
           racer->score, racer->penalty, dom_net(racer), racer->best_ms, racer->runs);
}

void met_inspect_line(const Racer *racer) {
    printf("RACER id=%s car=%s pace=%d grip=%d status=%s score=%" PRId64
           " penalty=%" PRId64 " net=%" PRId64 " best=%" PRId64 " runs=%d\n",
           racer->id, dom_car_name(racer->car), racer->pace, racer->grip,
           dom_status_name(racer->status), racer->score, racer->penalty,
           dom_net(racer), racer->best_ms, racer->runs);
}

void met_filter(const Racer *rows, int count) {
    int index;
    printf("FILTER count=%d\n", count);
    for (index = 0; index < count; ++index) met_racer_line(&rows[index]);
}

void met_leaderboard(MetricKind metric, const LeaderRow *rows, int count) {
    int index;
    printf("LEADERBOARD metric=%s count=%d\n", dom_metric_name(metric), count);
    for (index = 0; index < count; ++index) {
        printf("RANK %d id=%s value=%" PRId64 "\n", index + 1,
               rows[index].racer.id, rows[index].value);
    }
}

void met_report(const Registry *registry) {
    Racer rows[MAX_RACERS];
    int64_t bests[MAX_RACERS];
    int count = reg_all(registry, rows, MAX_RACERS);
    int best_count = 0;
    int index;
    int64_t total = 0;
    int64_t average;
    for (index = 0; index < count; ++index) {
        total += dom_net(&rows[index]);
        if (rows[index].runs > 0) bests[best_count++] = rows[index].best_ms;
    }
    average = count > 0 ? met_floor_div(total, count) : 0;
    printf("REPORT total=%d ready=%d raced=%d penalty=%d banned=%d avg_net=%" PRId64
           " median_best=%" PRId64 " p90_best=%" PRId64 " top_car=%s\n",
           count,
           reg_status_count(registry, RS_READY),
           reg_status_count(registry, RS_RACED),
           reg_status_count(registry, RS_PENALTY),
           reg_status_count(registry, RS_BANNED),
           average, met_median(bests, best_count),
           met_percentile_90(bests, best_count), srch_top_car(registry));
}
