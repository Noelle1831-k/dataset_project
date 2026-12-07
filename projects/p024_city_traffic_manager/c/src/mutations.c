#include "app.h"

const char *cmd_init(City *city, char **tokens, int ntok) {
    ll budget = 0;
    if (ntok != 2) {
        return "ARG";
    }
    if (!parse_range(tokens[1], 0, 1000000000LL, &budget)) {
        return "ARG";
    }
    if (city->initialized) {
        return "STATE";
    }
    city->initialized = true;
    city->budget = budget;
    printf("OK %lld\n", budget);
    return NULL;
}

const char *cmd_add(City *city, char **tokens, int ntok, Recorder *rec) {
    ll cap = 0;
    ll demand = 0;
    ll cost = 0;
    if (ntok != 7) {
        return "ARG";
    }
    if (!is_name(tokens[1]) || !is_name(tokens[2])) {
        return "ARG";
    }
    if (!is_name(tokens[3]) || strcmp(tokens[2], tokens[3]) == 0) {
        return "ARG";
    }
    if (!parse_range(tokens[4], 1, 100000, &cap)) {
        return "ARG";
    }
    if (!parse_range(tokens[5], 0, 100000, &demand)) {
        return "ARG";
    }
    if (!parse_range(tokens[6], 0, 1000000000LL, &cost)) {
        return "ARG";
    }
    if (road_index(city, tokens[1]) >= 0) {
        return "DUP";
    }
    if (cost > city->budget) {
        return "BUDGET";
    }
    if (city->nroads >= MAX_ROADS) {
        return "ARG";
    }
    Road road;
    road_init(&road);
    strcpy(road.id, tokens[1]);
    strcpy(road.src, tokens[2]);
    strcpy(road.dst, tokens[3]);
    road.cap = cap;
    road.demand = demand;
    road.cost = cost;
    city->roads[city->nroads] = road;
    city->nroads += 1;
    city->budget -= cost;
    record_add(rec, road.id, cost);
    printf("OK %s %lld\n", road.id, city->budget);
    return NULL;
}

const char *cmd_drop(City *city, char **tokens, int ntok, Recorder *rec) {
    if (ntok != 2) {
        return "ARG";
    }
    if (!is_name(tokens[1])) {
        return "ARG";
    }
    int index = road_index(city, tokens[1]);
    if (index < 0) {
        return "NOENT";
    }
    Road road = city->roads[index];
    ll refund = floor_div(road.cost, 2);
    int move = index;
    while (move + 1 < city->nroads) {
        city->roads[move] = city->roads[move + 1];
        move += 1;
    }
    city->nroads -= 1;
    city->budget += refund;
    record_drop(rec, &road, index, refund);
    printf("OK %s %lld %lld\n", road.id, refund, city->budget);
    return NULL;
}

const char *cmd_signal(City *city, char **tokens, int ntok, Recorder *rec) {
    ll green = 0;
    ll cycle = 0;
    if (ntok != 4) {
        return "ARG";
    }
    if (!is_name(tokens[1])) {
        return "ARG";
    }
    if (!parse_range(tokens[2], 1, 100000, &green)) {
        return "ARG";
    }
    if (!parse_range(tokens[3], 1, 100000, &cycle)) {
        return "ARG";
    }
    if (green > cycle) {
        return "ARG";
    }
    Signal *previous = find_signal(city, tokens[1]);
    record_signal(rec, tokens[1], previous);
    if (previous == NULL) {
        if (city->nsignals >= MAX_SIGNALS) {
            return "ARG";
        }
        Signal entry;
        memset(&entry, 0, sizeof(Signal));
        strcpy(entry.node, tokens[1]);
        entry.green = green;
        entry.cycle = cycle;
        city->signals[city->nsignals] = entry;
        city->nsignals += 1;
    } else {
        previous->green = green;
        previous->cycle = cycle;
    }
    printf("OK %s %lld %lld\n", tokens[1], green, cycle);
    return NULL;
}

const char *cmd_step(City *city, char **tokens, int ntok, Recorder *rec) {
    ll ticks = 0;
    if (ntok != 2) {
        return "ARG";
    }
    if (!parse_int(tokens[1], &ticks)) {
        return "ARG";
    }
    if (ticks < 1 || ticks > 1000) {
        return "RANGE";
    }
    ll before = city->moved;
    record_step(rec, city);
    ll round = 0;
    while (round < ticks) {
        city->tick += 1;
        int index = 0;
        while (index < city->nroads) {
            Road *road = &city->roads[index];
            Signal *signal = find_signal(city, road->src);
            bool opened = true;
            if (signal != NULL) {
                opened = (city->tick % signal->cycle) < signal->green;
            }
            ll avail = road->queue + road->demand;
            ll flow = opened ? road->cap : 0;
            if (flow > avail) {
                flow = avail;
            }
            road->queue = avail - flow;
            road->flow = flow;
            road->moved += flow;
            city->arrived += road->demand;
            city->moved += flow;
            city->delay += road->queue;
            index += 1;
        }
        record_peak(city);
        round += 1;
    }
    printf("STEP %lld %lld %lld\n", city->tick, city->moved - before,
           total_queued(city));
    return NULL;
}
