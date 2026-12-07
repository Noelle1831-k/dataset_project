#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
    reg->count = 0;
    reg->dist_total = 0;
    reg->mins_total = 0;
    reg->budget_total = 0;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

int reg_find(const Registry *reg, int64_t id) {
    int low = 0;
    int high = reg->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (reg->trips[mid].id == id) {
            return mid;
        }
        if (reg->trips[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

const Trip *reg_get(const Registry *reg, int64_t id) {
    int index = reg_find(reg, id);
    if (index < 0) {
        return NULL;
    }
    return &reg->trips[index];
}

StatusCode reg_add(Registry *reg, const Trip *trip) {
    int index;
    int low = 0;
    int high = reg->count;
    if (reg->count >= MAX_TRIPS) {
        return ST_EMPTY;
    }
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (reg->trips[mid].id < trip->id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    index = low;
    if (index < reg->count) {
        memmove(&reg->trips[index + 1], &reg->trips[index],
                (size_t)(reg->count - index) * sizeof(Trip));
    }
    reg->trips[index] = *trip;
    reg->count += 1;
    reg->dist_total += trip->dist;
    reg->mins_total += trip->mins;
    reg->budget_total += trip->budget;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Trip *trip) {
    int index = reg_find(reg, trip->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->dist_total -= reg->trips[index].dist;
    reg->mins_total -= reg->trips[index].mins;
    reg->budget_total -= reg->trips[index].budget;
    reg->trips[index] = *trip;
    reg->dist_total += trip->dist;
    reg->mins_total += trip->mins;
    reg->budget_total += trip->budget;
    return ST_OK;
}

bool reg_drop(Registry *reg, int64_t id, Trip *evicted) {
    int index = reg_find(reg, id);
    if (index < 0) {
        return false;
    }
    *evicted = reg->trips[index];
    reg->dist_total -= evicted->dist;
    reg->mins_total -= evicted->mins;
    reg->budget_total -= evicted->budget;
    if (index + 1 < reg->count) {
        memmove(&reg->trips[index], &reg->trips[index + 1],
                (size_t)(reg->count - index - 1) * sizeof(Trip));
    }
    reg->count -= 1;
    return true;
}

int reg_ordered(const Registry *reg, bool descending, const Trip **out, int cap) {
    int i;
    int limit = reg->count < cap ? reg->count : cap;
    for (i = 0; i < limit; i++) {
        int index = descending ? (reg->count - 1 - i) : i;
        out[i] = &reg->trips[index];
    }
    return limit;
}

int64_t reg_closed_budget(const Registry *reg) {
    int i;
    int64_t total = 0;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->trips[i].status, "CLOSED") == 0) {
            total += reg->trips[i].budget;
        }
    }
    return total;
}
