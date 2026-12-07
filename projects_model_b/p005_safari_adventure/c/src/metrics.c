#include "common.h"

static int cmp_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

Metrics met_calculate(const Sighting *items, int count) {
    Metrics stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = count;
    if (count <= 0) return stats;
    int64_t *values = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (values == NULL) return stats;
    for (int index = 0; index < count; ++index) values[index] = dom_value(&items[index]);
    qsort(values, (size_t)count, sizeof(int64_t), cmp_values);
    for (int index = 0; index < count; ++index) stats.total_value += values[index];
    stats.mean_value = stats.total_value / stats.count;
    int middle = count / 2;
    if (count % 2 == 1) {
        stats.median_value = values[middle];
    } else {
        stats.median_value = (values[middle - 1] + values[middle]) / 2;
    }
    stats.top_value = values[count - 1];
    for (int index = 0; index < count; ++index) {
        if (items[index].conservation > 0) ++stats.conserved;
        if (items[index].photos > 0) ++stats.photographed;
    }
    free(values);
    return stats;
}

void met_format_query(const Sighting *items, int count, LineList *out) {
    char header[64];
    snprintf(header, sizeof(header), "COUNT %d", count);
    ll_add(out, header);
    for (int index = 0; index < count; ++index) {
        const Sighting *item = &items[index];
        char text[360];
        snprintf(text, sizeof(text), "SIGHTING id=%" PRId64 " species=%s zone=%s"
                 " count=%" PRId64 " distance=%" PRId64 " value=%" PRId64
                 " photos=%" PRId64 " conservation=%" PRId64,
                 item->id, item->species, item->zone, item->count, item->distance,
                 dom_value(item), item->photos, item->conservation);
        ll_add(out, text);
    }
}

void met_render_report(const OperationEngine *engine, LineList *out) {
    Metrics stats = met_calculate(engine->registry.items, engine->registry.count);
    char state[320];
    snprintf(state, sizeof(state), "STATE turn=%" PRId64 " energy=%" PRId64
             " supplies=%" PRId64 " days=%" PRId64 " credits=%" PRId64
             " conservation=%" PRId64 " sightings=%d photos=%" PRId64,
             engine->turn, engine->energy, engine->supplies, engine->days,
             engine->credits, engine->conservation, engine->registry.count,
             engine->photos_total);
    char summary[320];
    snprintf(summary, sizeof(summary), "STATS count=%" PRId64 " total_value=%" PRId64
             " mean_value=%" PRId64 " median_value=%" PRId64 " top_value=%" PRId64
             " conserved=%" PRId64 " photographed=%" PRId64,
             stats.count, stats.total_value, stats.mean_value, stats.median_value,
             stats.top_value, stats.conserved, stats.photographed);
    ll_add(out, state);
    ll_add(out, summary);
}
