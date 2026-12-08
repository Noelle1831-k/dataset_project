#include "common.h"

static int reg_find(const Registry *reg, const char *eid);

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->lat_count = 0;
}

StatusCode reg_add(Registry *reg, const Exercise *ex) {
    if (reg_has(reg, ex->id)) {
        return ST_DUPLICATE;
    }
    if (reg->count >= REG_MAX_ITEMS) {
        return ST_BAD_ARG;
    }
    reg->items[reg->count] = *ex;
    reg->count++;
    return ST_OK;
}

static int reg_find(const Registry *reg, const char *eid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, eid) == 0) {
            return i;
        }
    }
    return -1;
}

bool reg_remove(Registry *reg, const char *eid) {
    int at = reg_find(reg, eid);
    if (at < 0) {
        return false;
    }
    for (int i = at; i + 1 < reg->count; i++) {
        reg->items[i] = reg->items[i + 1];
    }
    reg->count--;
    return true;
}

Exercise *reg_get(Registry *reg, const char *eid) {
    int at = reg_find(reg, eid);
    if (at < 0) {
        return NULL;
    }
    return &reg->items[at];
}

bool reg_has(const Registry *reg, const char *eid) {
    return reg_find(reg, eid) >= 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int64_t reg_total_attempts(const Registry *reg) {
    int64_t sum = 0;
    for (int i = 0; i < reg->count; i++) {
        sum += reg->items[i].attempts;
    }
    return sum;
}

int64_t reg_total_correct(const Registry *reg) {
    int64_t sum = 0;
    for (int i = 0; i < reg->count; i++) {
        sum += reg->items[i].correct;
    }
    return sum;
}

void reg_record_latency(Registry *reg, int64_t value) {
    if (reg->lat_count < REG_MAX_LAT) {
        reg->latencies[reg->lat_count] = value;
        reg->lat_count++;
    }
}

int64_t reg_latency_count(const Registry *reg) {
    return (int64_t)reg->lat_count;
}

void reg_truncate_latency(Registry *reg, int64_t size) {
    if (size < 0) {
        size = 0;
    }
    if (size < (int64_t)reg->lat_count) {
        reg->lat_count = (int)size;
    }
}

void reg_restore(Registry *reg, const Exercise *ex) {
    int at = reg_find(reg, ex->id);
    if (at < 0) {
        reg_add(reg, ex);
        return;
    }
    reg->items[at] = *ex;
}

int reg_sorted_ids(const Registry *reg, const char **ids, int cap) {
    int used = 0;
    for (int i = 0; i < reg->count && used < cap; i++) {
        ids[used] = reg->items[i].id;
        used++;
    }
    for (int i = 1; i < used; i++) {
        const char *held = ids[i];
        int j = i - 1;
        while (j >= 0 && strcmp(ids[j], held) > 0) {
            ids[j + 1] = ids[j];
            j--;
        }
        ids[j + 1] = held;
    }
    return used;
}
