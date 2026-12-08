#include "common.h"

static void met_fail(char *err, size_t cap, const char *code) {
    snprintf(err, cap, "%s", code);
}

static int met_compare(const void *left, const void *right) {
    const int64_t first = *(const int64_t *)left;
    const int64_t second = *(const int64_t *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

static int64_t met_median(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int64_t met_percentile(const int64_t *values, int count, int64_t percentage) {
    if (count == 0) {
        return 0;
    }
    int64_t rank = (percentage * (int64_t)count + 99) / 100;
    int64_t index = rank > 0 ? rank - 1 : 0;
    if (index >= (int64_t)count) {
        index = (int64_t)count - 1;
    }
    return values[index];
}

void out_add_line(Response *response, const char *line) {
    if (response->count >= RES_MAX_LINES) {
        return;
    }
    snprintf(response->lines[response->count], RES_LINE_MAX, "%s", line);
    ++response->count;
}

void met_render_row(char *buffer, size_t cap, const char *prefix, const Target *target) {
    snprintf(buffer, cap,
             "%s id=%s distance=%" PRId64 " threat=%" PRId64
             " priority=%" PRId64 " armor=%" PRId64 " status=%s hp=%" PRId64
             " shots=%" PRId64 " score=%" PRId64,
             prefix, target->ident, target->distance, target->threat,
             target->priority, target->armor, dom_target_label(target->state),
             target->hp, target->shots, target->best);
}

StatusCode met_summarize(const Registry *registry, const LexLine *line,
                         Response *response, char *err, size_t err_cap) {
    if (lex_require_no_args(line, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    const int total = registry->count;
    int active = 0;
    for (int index = 0; index < total; ++index) {
        if (registry->items[index].state == TS_ACTIVE) {
            ++active;
        }
    }
    if (total == 0) {
        out_add_line(response,
                     "STATS total=0 active=0 mean_distance=0 median_distance=0 "
                     "p90_distance=0 mean_threat=0 max_threat=0 outliers=0");
        return ST_OK;
    }
    int64_t distances[MAX_TARGETS];
    int64_t distance_sum = 0;
    int64_t threat_sum = 0;
    int64_t max_threat = 0;
    for (int index = 0; index < total; ++index) {
        const Target *target = &registry->items[index];
        distances[index] = target->distance;
        distance_sum += target->distance;
        threat_sum += target->threat;
        if (target->threat > max_threat) {
            max_threat = target->threat;
        }
    }
    qsort(distances, (size_t)total, sizeof(int64_t), met_compare);
    const int64_t mean_distance = distance_sum / total;
    const int64_t median_distance = met_median(distances, total);
    const int64_t p90_distance = met_percentile(distances, total, 90);
    const int64_t mean_threat = threat_sum / total;
    int64_t outliers = 0;
    for (int index = 0; index < total; ++index) {
        if (distances[index] > mean_distance * 2) {
            ++outliers;
        }
    }
    char output[RES_LINE_MAX];
    snprintf(output, sizeof(output),
             "STATS total=%d active=%d mean_distance=%" PRId64
             " median_distance=%" PRId64 " p90_distance=%" PRId64
             " mean_threat=%" PRId64 " max_threat=%" PRId64 " outliers=%" PRId64,
             total, active, mean_distance, median_distance, p90_distance,
             mean_threat, max_threat, outliers);
    out_add_line(response, output);
    return ST_OK;
}
