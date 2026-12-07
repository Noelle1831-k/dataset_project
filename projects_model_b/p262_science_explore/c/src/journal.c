#include "common.h"

int jrn_init(Journal *jrn) {
    memset(jrn, 0, sizeof(*jrn));
    return 0;
}

void jrn_free(Journal *jrn) {
    for (int index = 0; index < JOURNAL_DEPTH; ++index) {
        free(jrn->slots[index]);
        jrn->slots[index] = NULL;
    }
    jrn->head = 0;
    jrn->depth = 0;
    jrn->seq = 0;
}

int jrn_record(Journal *jrn, const char *action, const char *sid,
               const LabState *state, Ctx *ctx) {
    LabState *copy = (LabState *)malloc(sizeof(LabState));
    if (copy == NULL) {
        return ctx_fail(ctx, ST_BAD_ARG, "MEMORY");
    }
    memcpy(copy, state, sizeof(LabState));
    int slot = 0;
    if (jrn->depth == JOURNAL_DEPTH) {
        slot = jrn->head;
        free(jrn->slots[slot]);
        jrn->slots[slot] = copy;
        jrn->head = (jrn->head + 1) % JOURNAL_DEPTH;
    } else {
        slot = (jrn->head + jrn->depth) % JOURNAL_DEPTH;
        jrn->slots[slot] = copy;
        jrn->depth += 1;
    }
    jrn->seq += 1;
    snprintf(jrn->last_action, sizeof(jrn->last_action), "%s", action);
    snprintf(jrn->last_sid, sizeof(jrn->last_sid), "%s", sid);
    return 0;
}

int jrn_depth(const Journal *jrn) {
    return jrn->depth;
}

int jrn_rollback(Journal *jrn, int steps, LabState *restored) {
    int applied = 0;
    while (applied < steps && jrn->depth > 0) {
        const int slot = (jrn->head + jrn->depth - 1) % JOURNAL_DEPTH;
        memcpy(restored, jrn->slots[slot], sizeof(LabState));
        free(jrn->slots[slot]);
        jrn->slots[slot] = NULL;
        jrn->depth -= 1;
        applied += 1;
    }
    return applied;
}

void jrn_clear(Journal *jrn) {
    jrn_free(jrn);
}
