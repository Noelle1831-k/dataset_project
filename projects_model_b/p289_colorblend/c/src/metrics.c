#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_evaluate(const int64_t *values, int count, MetricBundle *bundle) {
    int64_t sorted[MAX_ENTITIES];
    int index;
    int64_t total = 0;
    int64_t rank;
    bundle->count = count;
    bundle->mean = 0;
    bundle->median = 0;
    bundle->p90 = 0;
    bundle->outliers = 0;
    if (count <= 0) {
        return;
    }
    for (index = 0; index < count; index++) {
        sorted[index] = values[index];
        total += values[index];
    }
    bundle->mean = total / count;
    qsort(sorted, (size_t)count, sizeof(int64_t), compare_values);
    if (count % 2 == 1) {
        bundle->median = sorted[count / 2];
    } else {
        bundle->median = (sorted[count / 2 - 1] + sorted[count / 2]) / 2;
    }
    rank = (9 * (int64_t)count + 9) / 10;
    bundle->p90 = sorted[rank - 1];
    for (index = 0; index < count; index++) {
        if (sorted[index] > bundle->mean * 2) {
            bundle->outliers++;
        }
    }
}

void met_render_aggregate(const MetricBundle *bundle, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT count=%" PRId64 " mean_opacity=%" PRId64
             " median_opacity=%" PRId64 " p90_opacity=%" PRId64
             " outliers=%" PRId64,
             bundle->count, bundle->mean, bundle->median,
             bundle->p90, bundle->outliers);
}

void met_render_entity(const Entity *entity, const char *alert,
                       char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT id=%s color=%s opacity=%" PRId64 " position=%" PRId64
             " direction=%s strength=%" PRId64 " alert=%s",
             entity->ident, entity->color, entity->opacity, entity->position,
             entity->direction, dom_strength(entity), alert);
}
