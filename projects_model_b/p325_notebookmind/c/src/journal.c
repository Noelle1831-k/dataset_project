#include "common.h"

void jrn_init(Journal *jrn) {
    memset(jrn, 0, sizeof(*jrn));
}

bool jrn_record(Journal *jrn, const char *verb, const Registry *reg) {
    (void)verb;
    if (jrn->count >= SNAPSHOT_DEPTH) {
        free(jrn->states[0]);
        for (int i = 1; i < jrn->count; i += 1) {
            jrn->states[i - 1] = jrn->states[i];
        }
        jrn->states[jrn->count - 1] = NULL;
        jrn->count -= 1;
    }
    Registry *snapshot = (Registry *)malloc(sizeof(Registry));
    if (snapshot == NULL) {
        return false;
    }
    reg_clone(reg, snapshot);
    jrn->states[jrn->count] = snapshot;
    jrn->count += 1;
    jrn->total_records += 1;
    return true;
}

int jrn_depth(const Journal *jrn) {
    return jrn->count;
}

bool jrn_rollback(Journal *jrn, Registry *restored, int steps) {
    if (steps < 1 || steps > jrn->count) {
        return false;
    }
    int keep = jrn->count - steps;
    reg_clone(jrn->states[keep], restored);
    for (int i = keep; i < jrn->count; i += 1) {
        free(jrn->states[i]);
        jrn->states[i] = NULL;
    }
    jrn->count = keep;
    jrn->total_rollbacks += 1;
    return true;
}

void jrn_free(Journal *jrn) {
    for (int i = 0; i < jrn->count; i += 1) {
        free(jrn->states[i]);
        jrn->states[i] = NULL;
    }
    jrn->count = 0;
}
