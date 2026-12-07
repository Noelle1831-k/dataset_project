#include "common.h"

int srch_filter(const Registry *registry, const FilterSpec *spec, Racer *output, int maximum) {
    Racer rows[MAX_RACERS];
    int count = reg_all(registry, rows, MAX_RACERS);
    int index;
    int written = 0;
    for (index = 0; index < count; ++index) {
        if (spec->has_status && rows[index].status != spec->status) continue;
        if (spec->has_car && rows[index].car != spec->car) continue;
        if (spec->has_min_net && dom_net(&rows[index]) < spec->min_net) continue;
        if (written < maximum) output[written++] = rows[index];
    }
    return written;
}

static bool leader_better(MetricKind metric, const LeaderRow *left, const LeaderRow *right) {
    if (metric == MET_BEST) {
        if (left->value != right->value) return left->value < right->value;
    } else {
        if (left->value != right->value) return left->value > right->value;
    }
    return strcmp(left->racer.id, right->racer.id) < 0;
}

int srch_leader(const Registry *registry, MetricKind metric, int limit,
                LeaderRow *output, int maximum) {
    Racer rows[MAX_RACERS];
    LeaderRow ranked[MAX_RACERS];
    int count = reg_all(registry, rows, MAX_RACERS);
    int index;
    int length = 0;
    int written;
    for (index = 0; index < count; ++index) {
        int64_t value;
        if (metric == MET_BEST && rows[index].runs == 0) continue;
        if (metric == MET_BEST) value = rows[index].best_ms;
        else if (metric == MET_RUNS) value = rows[index].runs;
        else value = dom_net(&rows[index]);
        ranked[length].racer = rows[index];
        ranked[length].value = value;
        length += 1;
    }
    for (index = 0; index + 1 < length; ++index) {
        int best = index;
        int scan;
        for (scan = index + 1; scan < length; ++scan) {
            if (leader_better(metric, &ranked[scan], &ranked[best])) best = scan;
        }
        if (best != index) {
            LeaderRow hold = ranked[index];
            ranked[index] = ranked[best];
            ranked[best] = hold;
        }
    }
    written = length < limit ? length : limit;
    if (written > maximum) written = maximum;
    for (index = 0; index < written; ++index) output[index] = ranked[index];
    return written;
}

const char *srch_top_car(const Registry *registry) {
    CarKind choices[4] = {CAR_VIPER, CAR_PHANTOM, CAR_COMET, CAR_TITAN};
    int counts[4] = {0, 0, 0, 0};
    int index;
    int winner = 0;
    if (registry->count == 0) return "NONE";
    for (index = 0; index < registry->count; ++index) {
        int choice = (int)registry->items[index].car;
        if (choice >= 0 && choice < 4) counts[choice] += 1;
    }
    for (index = 1; index < 4; ++index) {
        if (counts[index] > counts[winner]
            || (counts[index] == counts[winner]
                && strcmp(dom_car_name(choices[index]), dom_car_name(choices[winner])) < 0)) {
            winner = index;
        }
    }
    return dom_car_name(choices[winner]);
}
