#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
}

void reg_reset(Registry *reg, const char *track, int64_t laps, int64_t limit) {
    reg->count = 0;
    dom_session_init(&reg->session, track, laps, limit);
}

bool reg_has_session(const Registry *reg) {
    return reg->session.active;
}

int reg_add(Registry *reg, const Car *car) {
    if (reg->count >= MAX_CARS) {
        return -1;
    }
    reg->cars[reg->count] = *car;
    reg->count += 1;
    return reg->count - 1;
}

Car *reg_find(Registry *reg, const char *cid) {
    int i;
    for (i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->cars[i].cid, cid) == 0) {
            return &reg->cars[i];
        }
    }
    return NULL;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_collect(Registry *reg, Car **out, int cap) {
    int i;
    int total = 0;
    for (i = 0; i < reg->count && total < cap; i += 1) {
        out[total] = &reg->cars[i];
        total += 1;
    }
    return total;
}

int reg_collect_moved(Registry *reg, Car **out, int cap) {
    int i;
    int total = 0;
    for (i = 0; i < reg->count && total < cap; i += 1) {
        if (reg->cars[i].moves > 0) {
            out[total] = &reg->cars[i];
            total += 1;
        }
    }
    return total;
}

int64_t reg_total_moves(const Registry *reg) {
    int64_t total = 0;
    int i;
    for (i = 0; i < reg->count; i += 1) {
        total += reg->cars[i].moves;
    }
    return total;
}

int reg_count_status(const Registry *reg, const char *status) {
    int total = 0;
    int i;
    for (i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->cars[i].status, status) == 0) {
            total += 1;
        }
    }
    return total;
}
