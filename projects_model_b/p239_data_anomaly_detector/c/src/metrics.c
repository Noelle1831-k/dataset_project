#include "common.h"

int64_t met_trunc_div(int64_t numerator, int64_t denominator) {
    if (numerator >= 0) return numerator / denominator;
    return -((-numerator) / denominator);
}

Summary met_summarize(const Entity *entity) {
    Summary stats;
    memset(&stats, 0, sizeof(stats));
    int64_t values[MAX_POINTS];
    int count = entity->npoints;
    for (int i = 0; i < count; ++i) values[i] = entity->points[i];
    for (int i = 1; i < count; ++i) {
        int64_t key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    stats.n = count;
    if (count == 0) return stats;
    int64_t total = 0;
    int64_t maxdev = 0;
    int64_t anomalies = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
        int64_t deviation = dom_deviation(entity, values[i]);
        if (deviation > maxdev) maxdev = deviation;
        if (deviation > entity->threshold) anomalies += 1;
    }
    stats.median = (count % 2 == 1) ? values[count / 2]
        : met_trunc_div(values[count / 2 - 1] + values[count / 2], 2);
    stats.score = met_trunc_div(maxdev * 10000, entity->threshold);
    if (stats.score > 10000) stats.score = 10000;
    stats.rate = met_trunc_div(anomalies * 10000, count);
    stats.mean = met_trunc_div(total, count);
    stats.anomalies = anomalies;
    stats.maxdev = maxdev;
    return stats;
}

int64_t met_entity_score(const Entity *entity) {
    return met_summarize(entity).score;
}

void met_render_analysis(const Entity *entity, char *out, size_t size) {
    Summary stats = met_summarize(entity);
    snprintf(out, size, "OK ANALYZE id=%s n=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " anomalies=%" PRId64 " maxdev=%" PRId64
             " score=%" PRId64 " rate=%" PRId64,
             entity->id, stats.n, stats.mean, stats.median, stats.anomalies,
             stats.maxdev, stats.score, stats.rate);
}

void met_render_item(const Entity *entity, char *out, size_t size) {
    Summary stats = met_summarize(entity);
    snprintf(out, size, "ITEM id=%s name=%s baseline=%" PRId64
             " threshold=%" PRId64 " points=%" PRId64 " anomalies=%" PRId64
             " score=%" PRId64,
             entity->id, entity->name, entity->baseline, entity->threshold,
             stats.n, stats.anomalies, stats.score);
}
