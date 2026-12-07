#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->n = 0;
}

int jrn_depth(const Journal *jrn) {
    return jrn->n;
}

void jrn_record(Journal *jrn, const Registry *reg) {
    if (jrn->n >= P418_JOURNAL_CAP) {
        memmove(&jrn->frames[0], &jrn->frames[1],
                sizeof(Registry) * (size_t)(P418_JOURNAL_CAP - 1));
        jrn->n = P418_JOURNAL_CAP - 1;
    }
    reg_snapshot(reg, &jrn->frames[jrn->n]);
    jrn->n += 1;
}

int jrn_rollback(Journal *jrn, Registry *reg, int steps) {
    int applied;
    if (jrn->n == 0 || steps <= 0) return 0;
    applied = steps < jrn->n ? steps : jrn->n;
    reg_restore(reg, &jrn->frames[jrn->n - applied]);
    jrn->n -= applied;
    return applied;
}

void jrn_clear(Journal *jrn) {
    jrn->n = 0;
}
