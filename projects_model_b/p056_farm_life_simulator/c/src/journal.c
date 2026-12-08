#include "common.h"

void jrn_reset(Journal *log, const Registry *reg) {
    log->depth = 0;
    log->slots[0] = reg_snapshot(reg);
    log->depth = 1;
}

int jrn_push(Journal *log, const Registry *reg) {
    if (log->depth >= MAX_DEPTH) {
        for (int slot = 1; slot < MAX_DEPTH; slot += 1) {
            log->slots[slot - 1] = log->slots[slot];
        }
        log->depth = MAX_DEPTH - 1;
    }
    log->slots[log->depth] = reg_snapshot(reg);
    log->depth += 1;
    return log->depth;
}

int jrn_depth(const Journal *log) {
    return log->depth;
}

int jrn_rollback(Journal *log, Registry *reg, int64_t steps) {
    int depth = log->depth;
    if (steps < 1 || steps >= (int64_t)depth) {
        return 0;
    }
    int target = depth - 1 - (int)steps;
    reg_restore(reg, &log->slots[target]);
    log->depth = target + 1;
    return log->depth;
}
