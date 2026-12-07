#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

void reg_set(Registry *reg, const char *name, i64 value) {
    for (int index = 0; index < reg->var_count; ++index) {
        if (strcmp(reg->variables[index].name, name) == 0) {
            reg->variables[index].value = value;
            reg->set_count += 1;
            reg->revision += 1;
            return;
        }
    }
    if (reg->var_count >= MAX_VARS) return;
    Variable *variable = &reg->variables[reg->var_count];
    snprintf(variable->name, MAX_ID, "%s", name);
    variable->value = value;
    reg->var_count += 1;
    reg->set_count += 1;
    reg->revision += 1;
}

Variable *reg_var(Registry *reg, const char *name) {
    for (int index = 0; index < reg->var_count; ++index) {
        if (strcmp(reg->variables[index].name, name) == 0) {
            return &reg->variables[index];
        }
    }
    return NULL;
}

void reg_add(Registry *reg, const Calculation *calc) {
    if (reg->calc_count >= MAX_CALCS) return;
    reg->calculations[reg->calc_count] = *calc;
    reg->calc_count += 1;
    reg->eval_count += 1;
    reg->revision += 1;
}

Calculation *reg_calc(Registry *reg, const char *calc_id) {
    for (int index = 0; index < reg->calc_count; ++index) {
        if (strcmp(reg->calculations[index].calc_id, calc_id) == 0) {
            return &reg->calculations[index];
        }
    }
    return NULL;
}

void reg_export(const Registry *reg, Snapshot *out) {
    *out = *reg;
}

void reg_import(Registry *reg, const Snapshot *state) {
    *reg = *state;
}
