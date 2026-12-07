#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->depth = 0;
}

int jrn_depth(const Journal *jrn) {
    return jrn->depth;
}

void jrn_record(Journal *jrn, const Registry *reg) {
    if (jrn->depth >= SC_MAX_JOURNAL) {
        for (int slot = 1; slot < SC_MAX_JOURNAL; slot += 1) {
            memcpy(jrn->snaps[slot - 1], jrn->snaps[slot],
                   sizeof(DomRecord) * (size_t)jrn->counts[slot]);
            jrn->counts[slot - 1] = jrn->counts[slot];
        }
        jrn->depth = SC_MAX_JOURNAL - 1;
    }
    int slot = jrn->depth;
    reg_snapshot(reg, jrn->snaps[slot], &jrn->counts[slot]);
    jrn->depth += 1;
}

bool jrn_rewind(Journal *jrn, int steps, DomRecord *rows, int *count) {
    if (steps < 1 || steps > jrn->depth) {
        return false;
    }
    int target = jrn->depth - steps;
    memcpy(rows, jrn->snaps[target], sizeof(DomRecord) * (size_t)jrn->counts[target]);
    *count = jrn->counts[target];
    jrn->depth = target;
    return true;
}
