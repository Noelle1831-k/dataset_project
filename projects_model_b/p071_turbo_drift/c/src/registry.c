#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

bool reg_add(Registry *reg, const Car *car) {
    if (reg->count >= TD_MAX_CARS) return false;
    reg->cars[reg->count] = *car;
    reg->count += 1;
    return true;
}

Car *reg_get(Registry *reg, const char *car_id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->cars[i].id, car_id) == 0) return &reg->cars[i];
    }
    return NULL;
}

const Car *reg_get_const(const Registry *reg, const char *car_id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->cars[i].id, car_id) == 0) return &reg->cars[i];
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *car_id) {
    return reg_get_const(reg, car_id) != NULL;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

void reg_note_run(Registry *reg) {
    reg->runs += 1;
}

int64_t reg_run_count(const Registry *reg) {
    return reg->runs;
}
