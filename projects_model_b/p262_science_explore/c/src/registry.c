#include "common.h"

void reg_init(Registry *reg) {
    memset(&reg->state, 0, sizeof(reg->state));
}

Session *reg_find(Registry *reg, const char *sid) {
    for (int index = 0; index < reg->state.count; ++index) {
        if (strcmp(reg->state.sessions[index].sid, sid) == 0) {
            return &reg->state.sessions[index];
        }
    }
    return NULL;
}

int reg_add(Registry *reg, const Session *session, Ctx *ctx) {
    if (reg_find(reg, session->sid) != NULL) {
        return ctx_fail(ctx, ST_DUPLICATE, "DUPLICATE");
    }
    if (reg->state.count >= MAX_SESSIONS) {
        return ctx_fail(ctx, ST_BAD_ARG, "CAPACITY");
    }
    reg->state.sessions[reg->state.count] = *session;
    reg->state.count += 1;
    return 0;
}

StatusCode reg_remove(Registry *reg, const char *sid) {
    for (int index = 0; index < reg->state.count; ++index) {
        if (strcmp(reg->state.sessions[index].sid, sid) == 0) {
            const int tail = reg->state.count - index - 1;
            if (tail > 0) {
                memmove(&reg->state.sessions[index], &reg->state.sessions[index + 1],
                        sizeof(Session) * (size_t)tail);
            }
            reg->state.count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

int reg_count(const Registry *reg) {
    return reg->state.count;
}

int64_t reg_total_trials(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->state.count; ++index) {
        total += (int64_t)reg->state.sessions[index].trial_count;
    }
    return total;
}

int64_t reg_total_outliers(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->state.count; ++index) {
        total += dom_outliers(&reg->state.sessions[index]);
    }
    return total;
}

void reg_counts(const Registry *reg, int64_t out[DOM_COUNT]) {
    for (int index = 0; index < DOM_COUNT; ++index) {
        out[index] = 0;
    }
    for (int index = 0; index < reg->state.count; ++index) {
        const DomId domain = reg->state.sessions[index].domain;
        if (domain >= 0 && domain < DOM_COUNT) {
            out[domain] += 1;
        }
    }
}

void reg_write_state(const Registry *reg, LabState *out) {
    *out = reg->state;
}

void reg_restore(Registry *reg, const LabState *state) {
    reg->state = *state;
}
