#include "common.h"

static void met_sort_levels(int64_t *levels, int count) {
    int index = 0;
    for (index = 1; index < count; index++) {
        int64_t key = levels[index];
        int slot = index - 1;
        while (slot >= 0 && levels[slot] > key) {
            levels[slot + 1] = levels[slot];
            slot--;
        }
        levels[slot + 1] = key;
    }
}

Metrics met_compute(const Registry *reg) {
    Metrics metrics;
    int64_t levels[EMP_MAX_BUILDINGS];
    int index = 0;
    int64_t total = 0;
    int64_t construction = 0;
    memset(&metrics, 0, sizeof(metrics));
    for (index = 0; index < reg->nbuild; index++) {
        levels[index] = (int64_t)reg->buildings[index].level;
        total += levels[index];
        construction += dom_building_score(&reg->buildings[index]);
    }
    met_sort_levels(levels, reg->nbuild);
    metrics.count = reg->nbuild;
    metrics.mean = metrics.count ? total / metrics.count : 0;
    if (metrics.count == 1 || metrics.count % 2 == 1) {
        metrics.median = metrics.count ? levels[metrics.count / 2] : 0;
    } else if (metrics.count > 0) {
        metrics.median = (levels[metrics.count / 2 - 1] + levels[metrics.count / 2]) / 2;
    }
    if (metrics.count > 0) {
        int rank = (9 * metrics.count + 9) / 10;
        int pindex = rank - 1;
        if (pindex < 0) pindex = 0;
        metrics.p90 = levels[pindex];
    }
    metrics.score = reg->gold / 10 + reg->food / 20 + reg->army * 2 + construction;
    metrics.power = reg->army + (int64_t)reg_barracks_count(reg) * 20
                    + (int64_t)reg_total_levels(reg) * 5;
    for (index = 0; index < reg->nbuild; index++) {
        if (reg->buildings[index].level >= 3) metrics.high++;
    }
    return metrics;
}

void met_state(const Registry *reg, char *out, size_t size) {
    snprintf(out, size, "STATE turn=%" PRId64 " gold=%" PRId64 " food=%" PRId64
             " army=%" PRId64 " buildings=%d raids=%" PRId64 " wins=%" PRId64
             " losses=%" PRId64 " alert=%" PRId64,
             reg->turn, reg->gold, reg->food, reg->army, reg_count(reg),
             reg->raids, reg->wins, reg->losses, reg->alerts);
}

void met_stats(const Registry *reg, char *out, size_t size) {
    Metrics metrics = met_compute(reg);
    snprintf(out, size, "STATS score=%" PRId64 " buildings=%d farms=%d mines=%d barracks=%d"
             " power=%" PRId64 " mean_level=%" PRId64 " median_level=%" PRId64
             " p90_level=%" PRId64 " high_level=%d raids=%" PRId64 " wins=%" PRId64
             " losses=%" PRId64 " alert=%" PRId64,
             metrics.score, metrics.count, reg_type_count(reg, "farm"),
             reg_type_count(reg, "mine"), reg_barracks_count(reg), metrics.power,
             metrics.mean, metrics.median, metrics.p90, metrics.high,
             reg->raids, reg->wins, reg->losses, reg->alerts);
}

void met_filter(const Registry *reg, const char *kind, int min_level,
                char *out, size_t size) {
    Building matches[EMP_MAX_BUILDINGS];
    int count = srch_filter(reg, kind, min_level, matches, EMP_MAX_BUILDINGS);
    size_t used = 0;
    int index = 0;
    used = (size_t)snprintf(out, size, "FILTER count=%d", count);
    for (index = 0; index < count && used < size; index++) {
        int written = snprintf(out + used, size - used,
                               "\nITEM id=%s type=%s level=%d score=%" PRId64,
                               matches[index].id, matches[index].type,
                               matches[index].level, dom_building_score(&matches[index]));
        if (written < 0) break;
        used += (size_t)written;
    }
}

void met_rank(const Registry *reg, int top, char *out, size_t size) {
    Building items[EMP_MAX_BUILDINGS];
    int count = srch_rank(reg, top, items, EMP_MAX_BUILDINGS);
    size_t used = 0;
    int index = 0;
    if (count == 0) {
        snprintf(out, size, "RANK none");
        return;
    }
    for (index = 0; index < count && used < size; index++) {
        int written = 0;
        const char *prefix = index == 0 ? "" : "\n";
        written = snprintf(out + used, size - used,
                           "%sRANK rank=%d id=%s type=%s level=%d score=%" PRId64,
                           prefix, index + 1, items[index].id, items[index].type,
                           items[index].level, dom_building_score(&items[index]));
        if (written < 0) break;
        used += (size_t)written;
    }
}
