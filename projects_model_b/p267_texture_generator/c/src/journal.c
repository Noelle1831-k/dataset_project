#include "common.h"

void jrn_init(Journal *j) {
    j->depth = 0;
}

int jrn_depth(const Journal *j) {
    return j->depth;
}

StatusCode jrn_push(Journal *j, const RegState *reg) {
    if (j->depth >= MAX_JOURNAL) {
        return ST_ROLLBACK;
    }
    j->states[j->depth] = *reg;
    j->depth += 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *j, int64_t steps, RegState *out) {
    if (steps < 1 || steps > (int64_t)j->depth) {
        return ST_ROLLBACK;
    }
    for (int64_t i = 0; i < steps; i += 1) {
        j->depth -= 1;
        *out = j->states[j->depth];
    }
    return ST_OK;
}
