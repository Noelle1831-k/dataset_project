#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

size_t reg_find_index(const Registry *reg, const char *id) {
    size_t index;
    for (index = 0; index < reg->count; index += 1)
        if (strcmp(reg->records[index].id, id) == 0) return index;
    return RECORDS_MAX;
}

Sale *reg_find(Registry *reg, const char *id) {
    size_t index = reg_find_index(reg, id);
    return index == RECORDS_MAX ? NULL : &reg->records[index];
}

const Sale *reg_find_const(const Registry *reg, const char *id) {
    size_t index = reg_find_index(reg, id);
    return index == RECORDS_MAX ? NULL : &reg->records[index];
}

StatusCode reg_add(Registry *reg, const Sale *sale) {
    if (reg->count >= RECORDS_MAX) return ST_BAD_ARG;
    reg->records[reg->count] = *sale;
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id, Sale *removed) {
    size_t index = reg_find_index(reg, id);
    if (index == RECORDS_MAX) return ST_NOT_FOUND;
    if (removed != NULL) *removed = reg->records[index];
    reg->count -= 1;
    if (index != reg->count) reg->records[index] = reg->records[reg->count];
    return ST_OK;
}

int reg_goal(const Registry *reg, const char *rep, int64_t *target) {
    size_t index;
    for (index = 0; index < reg->goal_count; index += 1) {
        if (strcmp(reg->goals[index].rep, rep) == 0) {
            if (target != NULL) *target = reg->goals[index].target;
            return 1;
        }
    }
    return 0;
}

StatusCode reg_set_goal(Registry *reg, const char *rep, int64_t target) {
    size_t index;
    for (index = 0; index < reg->goal_count; index += 1) {
        if (strcmp(reg->goals[index].rep, rep) == 0) {
            reg->goals[index].target = target;
            return ST_OK;
        }
    }
    if (reg->goal_count >= GOALS_MAX) return ST_BAD_ARG;
    strcpy(reg->goals[reg->goal_count].rep, rep);
    reg->goals[reg->goal_count].target = target;
    reg->goal_count += 1;
    return ST_OK;
}

StatusCode reg_remove_goal(Registry *reg, const char *rep) {
    size_t index;
    for (index = 0; index < reg->goal_count; index += 1) {
        if (strcmp(reg->goals[index].rep, rep) == 0) {
            reg->goal_count -= 1;
            if (index != reg->goal_count) reg->goals[index] = reg->goals[reg->goal_count];
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_sales_for(const Registry *reg, const char *rep, Sale *out, size_t cap, size_t *count) {
    size_t index;
    *count = 0;
    for (index = 0; index < reg->count && *count < cap; index += 1)
        if (strcmp(reg->records[index].rep, rep) == 0) out[(*count)++] = reg->records[index];
}
