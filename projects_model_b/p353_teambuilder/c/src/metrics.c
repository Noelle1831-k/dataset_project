#include "common.h"

static int met_compare_int64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

Stats met_calculate(const int64_t *values, int count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = count;
    if (count <= 0) {
        return stats;
    }
    int64_t total = 0;
    int64_t ordered[TB_MAX_ATHLETES];
    for (int index = 0; index < count; ++index) {
        total += values[index];
        ordered[index] = values[index];
    }
    stats.mean = total / stats.count;
    qsort(ordered, (size_t)count, sizeof(int64_t), met_compare_int64);
    stats.median = dom_median(ordered, count);
    int rank = (count * 9 + 9) / 10;
    stats.p90 = ordered[rank - 1];
    stats.top = ordered[count - 1];
    int64_t outliers = 0;
    for (int index = 0; index < count; ++index) {
        if (values[index] > stats.mean + 15) {
            ++outliers;
        }
    }
    stats.outliers = outliers;
    return stats;
}

void met_filter_header(const Stats *stats, char *out, size_t capacity) {
    snprintf(out, capacity,
             "OK FILTER count=%" PRId64 " mean_skill=%" PRId64
             " median_skill=%" PRId64 " p90_skill=%" PRId64
             " top_skill=%" PRId64 " outliers=%" PRId64,
             stats->count, stats->mean, stats->median,
             stats->p90, stats->top, stats->outliers);
}

void met_athlete_row(const Athlete *athlete, char *out, size_t capacity) {
    snprintf(out, capacity,
             "ROW athlete=%s team=%s role=%s skill=%" PRId64
             " stamina=%" PRId64 " salary=%" PRId64,
             athlete->id, athlete->team, athlete->role,
             athlete->skill, athlete->stamina, athlete->salary);
}

void met_rank_header(const char *metric, int count, char *out, size_t capacity) {
    snprintf(out, capacity, "OK LEADERBOARD metric=%s count=%d", metric, count);
}

void met_rank_row(int position, const char *team, int64_t value,
                  char *out, size_t capacity) {
    snprintf(out, capacity, "RANK pos=%d team=%s value=%" PRId64,
             position, team, value);
}
