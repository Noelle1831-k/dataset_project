#include "app.h"

void city_init(City *city) {
    memset(city, 0, sizeof(City));
    city->initialized = false;
    city->budget = 0;
    city->tick = 0;
    city->nroads = 0;
    city->nsignals = 0;
    city->arrived = 0;
    city->moved = 0;
    city->delay = 0;
    city->peak = 0;
}

void road_init(Road *road) {
    memset(road, 0, sizeof(Road));
    road->cap = 0;
    road->demand = 0;
    road->cost = 0;
    road->queue = 0;
    road->flow = 0;
    road->moved = 0;
}

ll total_queued(const City *city) {
    ll total = 0;
    int index = 0;
    while (index < city->nroads) {
        total += city->roads[index].queue;
        index += 1;
    }
    return total;
}

int road_index(const City *city, const char *id) {
    int index = 0;
    while (index < city->nroads) {
        if (strcmp(city->roads[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Road *find_road(City *city, const char *id) {
    int index = road_index(city, id);
    if (index < 0) {
        return NULL;
    }
    return &city->roads[index];
}

Signal *find_signal(City *city, const char *node) {
    int index = 0;
    while (index < city->nsignals) {
        if (strcmp(city->signals[index].node, node) == 0) {
            return &city->signals[index];
        }
        index += 1;
    }
    return NULL;
}

ll record_peak(City *city) {
    ll waiting = total_queued(city);
    if (waiting > city->peak) {
        city->peak = waiting;
    }
    return waiting;
}
