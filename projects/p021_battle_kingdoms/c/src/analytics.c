#include "app.h"

static char REPORT[4096];

static int ll_compare(const void *left, const void *right) {
    ll first = *(const ll *)left;
    ll second = *(const ll *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

ll analytics_median(ll *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(ll), ll_compare);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

const char *analytics_stats(const Store *store, ll undo_depth, ll undo_total) {
    ll totals[4] = {0, 0, 0, 0};
    ll alive = 0;
    ll armies[MAX_KINGDOMS];
    int army_count = 0;
    for (int index = 0; index < store->count; index += 1) {
        const Kingdom *kingdom = &store->items[index];
        if (!kingdom->alive) {
            continue;
        }
        alive += 1;
        totals[0] += kingdom->gold;
        totals[1] += kingdom->food;
        totals[2] += kingdom->wood;
        totals[3] += kingdom->army;
        armies[army_count] = kingdom->army;
        army_count += 1;
    }
    ll mean_army = alive > 0 ? totals[3] / alive : 0;
    ll median_army = analytics_median(armies, army_count);
    ll strongest_value = 0;
    char strongest_id[MAX_ID] = "-";
    if (!query_richest(store, "army", &strongest_value, strongest_id)) {
        strongest_value = 0;
    }
    const Kingdom *leader = ranking_leader(store);
    char leader_id[MAX_ID];
    if (leader == NULL) {
        strcpy(leader_id, "-");
    } else {
        strcpy(leader_id, leader->id);
    }
    int offset = snprintf(REPORT, sizeof(REPORT),
                          "STATS kingdoms=%d alive=%lld gold=%lld food=%lld wood=%lld army=%lld"
                          " mean_army=%lld median_army=%lld battles=%lld conquests=%lld"
                          " strongest=%s tick=%lld undo=%lld recorded=%lld leader=%s",
                          store->count, alive, totals[0], totals[1], totals[2], totals[3],
                          mean_army, median_army, store->battles, store->conquests,
                          strongest_id, store->tick, undo_depth, undo_total, leader_id);
    static const char *const ORDER[5] = {"FOREST", "HILL", "MOUNTAIN", "PLAIN", "SWAMP"};
    for (int index = 0; index < 5; index += 1) {
        offset += snprintf(REPORT + offset, sizeof(REPORT) - (size_t)offset,
                           "\nTERRAIN %s %lld", ORDER[index],
                           query_terrain_count(store, ORDER[index]));
    }
    return REPORT;
}
