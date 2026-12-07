#include "common.h"

void met_entity_line(const Entity *entity, int children, const char *prefix,
                     char *out, size_t cap) {
    snprintf(out, cap,
             "%s id=%s name=%s kind=%s parent=%s orbit_km=%" PRId64
             " radius_km=%" PRId64 " period_days=%" PRId64,
             prefix, entity->id, entity->name, entity->kind, entity->parent,
             entity->orbit_km, entity->radius_km, entity->period_days);
    if (children >= 0) {
        size_t used = strlen(out);
        snprintf(out + used, cap - used, " children=%d", children);
    }
}

void met_compute_stats(const int64_t *values, int count, MetricStats *stats) {
    int64_t ordered[MAX_ENTITIES];
    memset(stats, 0, sizeof(*stats));
    if (count <= 0) {
        return;
    }
    int limit = count < MAX_ENTITIES ? count : MAX_ENTITIES;
    for (int i = 0; i < limit; ++i) {
        ordered[i] = values[i];
    }
    for (int i = 1; i < limit; ++i) {
        int64_t value = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > value) {
            ordered[j + 1] = ordered[j];
            --j;
        }
        ordered[j + 1] = value;
    }
    stats->count = limit;
    for (int i = 0; i < limit; ++i) {
        stats->total += ordered[i];
    }
    stats->mean = stats->total / stats->count;
    stats->median = ordered[(limit - 1) / 2];
    int index = (90 * limit + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= limit) {
        index = limit - 1;
    }
    stats->p90 = ordered[index];
    stats->minimum = ordered[0];
    stats->maximum = ordered[limit - 1];
}

void met_stats_line(const char *metric, const MetricStats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "STATS metric=%s count=%d total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64,
             metric, stats->count, stats->total, stats->mean, stats->median,
             stats->p90, stats->minimum, stats->maximum);
}
