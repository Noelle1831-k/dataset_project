#include "common.h"

static void jrn_make_room(Journal *jrn) {
    if (jrn->count < MAX_JOURNAL) return;
    memmove(&jrn->snapshots[0], &jrn->snapshots[1],
            sizeof(Registry) * (size_t)(MAX_JOURNAL - 1));
    jrn->count = MAX_JOURNAL - 1;
}

void jrn_init(Journal *jrn) { memset(jrn, 0, sizeof(*jrn)); }

int jrn_depth(const Journal *jrn) { return jrn->count; }

bool jrn_can_rollback(const Journal *jrn, int steps) {
    if (steps < 1) return false;
    if (steps > jrn->count) return false;
    return true;
}

const Registry *jrn_peek(const Journal *jrn, int steps) {
    if (!jrn_can_rollback(jrn, steps)) return NULL;
    return &jrn->snapshots[jrn->count - steps];
}

void jrn_capture(Journal *jrn, const Registry *reg) {
    jrn_make_room(jrn);
    jrn->snapshots[jrn->count] = *reg;
    jrn->count++;
}

StatusCode jrn_rollback(Journal *jrn, Registry *reg, int steps, char out[], size_t cap) {
    const Registry *target;
    if (steps < 1) return ST_BAD_ARG;
    target = jrn_peek(jrn, steps);
    if (target == NULL) return ST_EMPTY;
    *reg = *target;
    jrn->count -= steps;
    snprintf(out, cap, "OK ROLLBACK steps=%d remaining=%d", steps, jrn->count);
    return ST_OK;
}
