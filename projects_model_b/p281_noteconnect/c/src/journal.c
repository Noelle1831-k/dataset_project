#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->snaps = NULL;
    jrn->count = 0;
    jrn->cap = 0;
}

void jrn_free(Journal *jrn) {
    for (size_t index = 0; index < jrn->count; ++index) {
        free(jrn->snaps[index].items);
    }
    free(jrn->snaps);
    jrn->snaps = NULL;
    jrn->count = 0;
    jrn->cap = 0;
}

StatusCode jrn_record(Journal *jrn, const Registry *reg) {
    if (jrn->count == jrn->cap) {
        size_t next = jrn->cap == 0 ? 8 : jrn->cap * 2;
        NoteVec *grown = (NoteVec *)realloc(jrn->snaps, next * sizeof(NoteVec));
        if (grown == NULL) {
            return ST_BAD_ARG;
        }
        jrn->snaps = grown;
        jrn->cap = next;
    }
    reg_clone(reg, &jrn->snaps[jrn->count]);
    ++jrn->count;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *jrn, size_t steps, Registry *reg) {
    if (steps == 0 || steps > jrn->count) {
        return ST_RANGE;
    }
    size_t target = jrn->count - steps;
    reg_restore(reg, &jrn->snaps[target]);
    for (size_t index = target; index < jrn->count; ++index) {
        free(jrn->snaps[index].items);
        jrn->snaps[index].items = NULL;
    }
    jrn->count = target;
    return ST_OK;
}

size_t jrn_depth(const Journal *jrn) {
    return jrn->count;
}
