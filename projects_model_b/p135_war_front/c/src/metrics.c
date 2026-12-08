#include "common.h"

static int compare_i64(const void *left, const void *right) {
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

void met_compute(const Registry *reg, Stats *stats) {
    memset(stats, 0, sizeof *stats);
    int64_t live = 0;
    for (int64_t i = 0; i < reg->count; i++) {
        if (dom_is_live(&reg->units[i])) {
            live++;
        }
    }
    int64_t *powers = NULL;
    if (live > 0) {
        powers = (int64_t *)malloc((size_t)live * sizeof(int64_t));
    }
    int64_t used = 0;
    char fronts[WF_MAX_UNITS][8];
    int64_t front_count = 0;
    for (int64_t i = 0; i < reg->count; i++) {
        const Unit *unit = &reg->units[i];
        if (!dom_is_live(unit)) {
            continue;
        }
        if (strcmp(unit->status, DOM_DEPLOYED) == 0) {
            stats->deployed++;
        } else if (strcmp(unit->status, DOM_RESERVE) == 0) {
            stats->reserve++;
        }
        if (strcmp(unit->front, DOM_NO_FRONT) != 0) {
            bool known = false;
            for (int64_t f = 0; f < front_count; f++) {
                if (strcmp(fronts[f], unit->front) == 0) {
                    known = true;
                    break;
                }
            }
            if (!known && front_count < WF_MAX_UNITS) {
                snprintf(fronts[front_count], sizeof fronts[0], "%s",
                         unit->front);
                front_count++;
            }
        }
        int64_t power = dom_power(unit);
        if (powers != NULL && used < live) {
            powers[used] = power;
            used++;
        }
        stats->total_power += power;
    }
    stats->units = live;
    stats->destroyed = reg->destroyed;
    stats->fronts = front_count;
    if (live > 0 && powers != NULL && used > 0) {
        size_t n = (size_t)used;
        qsort(powers, n, sizeof(int64_t), compare_i64);
        stats->mean_power = stats->total_power / live;
        if (live % 2 == 1) {
            stats->median_power = powers[n / 2];
        } else {
            stats->median_power = (powers[n / 2 - 1] + powers[n / 2]) / 2;
        }
        stats->max_power = powers[n - 1];
    }
    free(powers);
}

void met_render_stats(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "STATS units=%" PRId64 " deployed=%" PRId64 " reserve=%" PRId64
             " destroyed=%" PRId64 " fronts=%" PRId64 " total_power=%" PRId64
             " mean_power=%" PRId64 " median_power=%" PRId64
             " max_power=%" PRId64,
             stats->units, stats->deployed, stats->reserve, stats->destroyed,
             stats->fronts, stats->total_power, stats->mean_power,
             stats->median_power, stats->max_power);
}

void met_render_unit(const Unit *unit, char *out, size_t cap) {
    snprintf(out, cap, "UNIT %s %s %" PRId64 " %" PRId64 " %s %s %" PRId64,
             unit->uid, unit->kind, unit->strength, unit->supply, unit->front,
             unit->status, dom_power(unit));
}

void met_render_rank(int64_t index, const Unit *unit, char *out, size_t cap) {
    snprintf(out, cap, "RANK %" PRId64 " %s %" PRId64, index, unit->uid,
             dom_power(unit));
}
