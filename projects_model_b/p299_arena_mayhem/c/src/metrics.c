#include "common.h"

static int met_cmp_score(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return left < right ? -1 : (left > right ? 1 : 0);
}

static int64_t met_percentile(const int64_t *values, int count, int pct) {
    int index;
    if (count == 0) {
        return 0;
    }
    index = (pct * (count - 1)) / 100;
    return values[index];
}

void met_compute(const Registry *registry, MetricsData *data) {
    int64_t scores[ARENA_MAX_PLAYERS];
    int count = reg_count(registry);
    int index;
    memset(data, 0, sizeof(*data));
    data->players = count;
    data->alive = reg_alive_count(registry);
    data->down = reg_down_count(registry);
    data->red = reg_team_count(registry, "red");
    data->blue = reg_team_count(registry, "blue");
    data->total_score = reg_total_score(registry);
    for (index = 0; index < count; ++index) {
        scores[index] = registry->players[index].score;
    }
    qsort(scores, (size_t)count, sizeof(scores[0]), met_cmp_score);
    data->avg_score = count == 0 ? 0 : data->total_score / count;
    data->median = met_percentile(scores, count, 50);
    data->p25 = met_percentile(scores, count, 25);
    data->p75 = met_percentile(scores, count, 75);
    data->max_score = count == 0 ? 0 : scores[count - 1];
    data->min_score = count == 0 ? 0 : scores[0];
    if (data->avg_score > 0) {
        for (index = 0; index < count; ++index) {
            if (scores[index] > data->avg_score * 2) {
                data->outliers += 1;
            }
        }
    }
}

void met_report(const Registry *registry, int64_t tick, char *out, size_t out_size) {
    MetricsData data;
    met_compute(registry, &data);
    snprintf(out, out_size,
             "REPORT players=%" PRId64 " alive=%" PRId64 " down=%" PRId64
             " red=%" PRId64 " blue=%" PRId64 " tick=%" PRId64
             " total_score=%" PRId64 " avg_score=%" PRId64 " median=%" PRId64
             " p25=%" PRId64 " p75=%" PRId64 " max=%" PRId64 " min=%" PRId64
             " outliers=%" PRId64,
             data.players, data.alive, data.down, data.red, data.blue, tick,
             data.total_score, data.avg_score, data.median, data.p25, data.p75,
             data.max_score, data.min_score, data.outliers);
}
