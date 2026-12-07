#include "common.h"

static int compare_levels(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int64_t met_mean_level_x100(const Building *buildings, int count) {
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += buildings[index].level * 100;
    }
    return count == 0 ? 0 : total / count;
}

int64_t met_median_level_x100(const Building *buildings, int count) {
    int levels[CITY_MAX_BUILDINGS];
    if (count == 0) return 0;
    for (int index = 0; index < count; ++index) {
        levels[index] = buildings[index].level;
    }
    qsort(levels, (size_t)count, sizeof(int), compare_levels);
    if (count % 2 == 1) return levels[count / 2] * 100;
    return (levels[count / 2 - 1] + levels[count / 2]) * 50;
}

int64_t met_level_spread(const Building *buildings, int count) {
    if (count == 0) return 0;
    int low = buildings[0].level;
    int high = low;
    for (int index = 1; index < count; ++index) {
        if (buildings[index].level < low) low = buildings[index].level;
        if (buildings[index].level > high) high = buildings[index].level;
    }
    return high - low;
}

int64_t met_utilization_x100(int64_t population, int64_t capacity) {
    if (capacity <= 0) return 0;
    int64_t ratio = population * 100 / capacity;
    if (ratio < 0) return 0;
    if (ratio > 100) return 100;
    return ratio;
}

int64_t met_district_score(const DistrictRow *row) {
    return row->tax * 4 + row->capacity + row->jobs * 2 - row->upkeep * 3;
}

StatusCode met_render_summary(const Registry *registry, LineBuffer *output) {
    Building lots[CITY_MAX_BUILDINGS];
    int count = 0;
    reg_ordered(registry, lots, &count);
    Totals totals = reg_totals(registry);
    KindCounts counts = reg_kind_counts(registry);
    const CityState *state = &registry->state;
    char line[CITY_LINE_CAP];
    snprintf(line, sizeof(line),
             "CITY tick=%" PRId64 " treasury=%" PRId64
             " population=%" PRId64 " happiness=%" PRId64
             " buildings=%d capacity=%" PRId64 " jobs=%" PRId64
             " revenue=%" PRId64 " upkeep=%" PRId64,
             state->tick, state->treasury, state->population, state->happiness,
             count, totals.capacity, totals.jobs, totals.tax, totals.upkeep);
    lb_add(output, line);
    snprintf(line, sizeof(line),
             "METRICS mean_level_x100=%" PRId64
             " median_level_x100=%" PRId64
             " utilization_x100=%" PRId64 " level_spread=%" PRId64,
             met_mean_level_x100(lots, count),
             met_median_level_x100(lots, count),
             met_utilization_x100(state->population, totals.capacity),
             met_level_spread(lots, count));
    lb_add(output, line);
    snprintf(line, sizeof(line), "KINDS res=%d com=%d ind=%d",
             counts.counts[0], counts.counts[1], counts.counts[2]);
    lb_add(output, line);
    return ST_OK;
}

StatusCode met_render_row(const Building *building, char *output,
                          size_t capacity) {
    snprintf(output, capacity,
             "ROW id=%s kind=%s district=%s level=%d capacity=%" PRId64
             " jobs=%" PRId64 " tax=%" PRId64 " upkeep=%" PRId64,
             building->ident, dom_kind_name(building->kind), building->district,
             building->level, dom_capacity(building), dom_jobs(building),
             dom_tax(building), dom_upkeep(building));
    return ST_OK;
}

StatusCode met_render_rank(int position, const DistrictRow *row,
                           char *output, size_t capacity) {
    snprintf(output, capacity,
             "RANK pos=%d district=%s buildings=%d capacity=%" PRId64
             " jobs=%" PRId64 " tax=%" PRId64 " upkeep=%" PRId64
             " score=%" PRId64,
             position, row->district, row->buildings, row->capacity, row->jobs,
             row->tax, row->upkeep, row->score);
    return ST_OK;
}
