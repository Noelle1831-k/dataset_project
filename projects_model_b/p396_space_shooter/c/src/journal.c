#include "common.h"

void jrn_clear(Journal *jrn) {
    jrn->start = 0;
    jrn->count = 0;
}

void jrn_record(Journal *jrn, const Registry *reg) {
    if (jrn->count >= JOURNAL_CAP) {
        jrn->start = (jrn->start + 1) % JOURNAL_CAP;
        jrn->count -= 1;
    }
    int slot = (jrn->start + jrn->count) % JOURNAL_CAP;
    reg_copy(&jrn->items[slot].state, reg);
    jrn->count += 1;
}

bool jrn_rollback(Journal *jrn, Registry *reg, int64_t steps) {
    if (steps < 1 || steps > jrn->count) {
        return false;
    }
    for (int64_t i = 0; i < steps; ++i) {
        jrn->count -= 1;
    }
    int slot = (jrn->start + jrn->count) % JOURNAL_CAP;
    reg_copy(reg, &jrn->items[slot].state);
    return true;
}
