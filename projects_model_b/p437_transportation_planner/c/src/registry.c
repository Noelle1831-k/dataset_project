#include "common.h"

static int reg_grow(Registry *reg, int needed) {
    Route *grown = NULL;
    int capacity = reg->capacity == 0 ? 8 : reg->capacity;
    if (needed <= reg->capacity) {
        return 1;
    }
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Route *)realloc(reg->routes, sizeof(Route) * (size_t)capacity);
    if (grown == NULL) {
        return 0;
    }
    reg->routes = grown;
    reg->capacity = capacity;
    return 1;
}

void reg_init(Registry *reg) {
    int index = 0;
    reg->routes = NULL;
    reg->count = 0;
    reg->capacity = 0;
    for (index = 0; index < MODE_COUNT; index += 1) {
        reg->mode_counts[index] = 0;
    }
}

void reg_free(Registry *reg) {
    free(reg->routes);
    reg->routes = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

int reg_find_index(const Registry *reg, const char *rid) {
    int index = 0;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->routes[index].id, rid) == 0) {
            return index;
        }
    }
    return -1;
}

Route *reg_find(Registry *reg, const char *rid) {
    int index = reg_find_index(reg, rid);
    if (index < 0) {
        return NULL;
    }
    return &reg->routes[index];
}

int reg_add(Registry *reg, const Route *route) {
    int index = 0;
    if (reg_find_index(reg, route->id) >= 0) {
        return 0;
    }
    if (!reg_grow(reg, reg->count + 1)) {
        return 0;
    }
    index = reg->count;
    reg->routes[index] = *route;
    reg->count += 1;
    reg->mode_counts[route->mode] += 1;
    return 1;
}

int reg_update(Registry *reg, const char *rid, const char *field, int64_t value) {
    Route *route = reg_find(reg, rid);
    if (route == NULL) {
        return 0;
    }
    if (strcmp(field, "dist") == 0) {
        route->dist_m = value;
    } else if (strcmp(field, "dur") == 0) {
        route->dur_min = value;
    } else {
        route->cost_cents = value;
    }
    return 1;
}

int reg_remove(Registry *reg, const char *rid) {
    int index = reg_find_index(reg, rid);
    if (index < 0) {
        return 0;
    }
    reg->mode_counts[reg->routes[index].mode] -= 1;
    if (index + 1 < reg->count) {
        memmove(&reg->routes[index], &reg->routes[index + 1],
                sizeof(Route) * (size_t)(reg->count - index - 1));
    }
    reg->count -= 1;
    return 1;
}

static int compare_route_id(const void *left, const void *right) {
    const Route *first = (const Route *)left;
    const Route *second = (const Route *)right;
    return strcmp(first->id, second->id);
}

int reg_ordered(const Registry *reg, Route **out, int *count) {
    Route *copy = NULL;
    *out = NULL;
    *count = 0;
    if (reg->count == 0) {
        return 1;
    }
    copy = (Route *)malloc(sizeof(Route) * (size_t)reg->count);
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, reg->routes, sizeof(Route) * (size_t)reg->count);
    qsort(copy, (size_t)reg->count, sizeof(Route), compare_route_id);
    *out = copy;
    *count = reg->count;
    return 1;
}

void reg_totals(const Registry *reg, int64_t *dist, int64_t *dur, int64_t *cost) {
    int index = 0;
    *dist = 0;
    *dur = 0;
    *cost = 0;
    for (index = 0; index < reg->count; index += 1) {
        *dist += reg->routes[index].dist_m;
        *dur += reg->routes[index].dur_min;
        *cost += reg->routes[index].cost_cents;
    }
}

int reg_snapshot(const Registry *reg, Snapshot *out) {
    out->routes = NULL;
    out->count = 0;
    out->capacity = 0;
    if (reg->count == 0) {
        return 1;
    }
    out->routes = (Route *)malloc(sizeof(Route) * (size_t)reg->count);
    if (out->routes == NULL) {
        return 0;
    }
    memcpy(out->routes, reg->routes, sizeof(Route) * (size_t)reg->count);
    out->count = reg->count;
    out->capacity = reg->count;
    return 1;
}

void snap_free(Snapshot *snap) {
    free(snap->routes);
    snap->routes = NULL;
    snap->count = 0;
    snap->capacity = 0;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    int index = 0;
    reg_free(reg);
    reg_init(reg);
    if (snap->count == 0) {
        return;
    }
    reg->routes = (Route *)malloc(sizeof(Route) * (size_t)snap->count);
    if (reg->routes == NULL) {
        return;
    }
    memcpy(reg->routes, snap->routes, sizeof(Route) * (size_t)snap->count);
    reg->count = snap->count;
    reg->capacity = snap->count;
    for (index = 0; index < reg->count; index += 1) {
        reg->mode_counts[reg->routes[index].mode] += 1;
    }
}

int64_t reg_mode_count(const Registry *reg, int mode) {
    if (mode < 0 || mode >= MODE_COUNT) {
        return 0;
    }
    return reg->mode_counts[mode];
}
