#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->entries = NULL;
    jrn->count = 0;
    jrn->capacity = 0;
}

StatusCode jrn_record(Journal *jrn, const Snapshot *snap) {
    if (jrn->count >= jrn->capacity) {
        int next = jrn->capacity == 0 ? 8 : jrn->capacity * 2;
        Snapshot *grown =
            (Snapshot *)realloc(jrn->entries, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return ST_LIMIT;
        }
        jrn->entries = grown;
        jrn->capacity = next;
    }
    jrn->entries[jrn->count] = *snap;
    jrn->count += 1;
    return ST_OK;
}

int jrn_depth(const Journal *jrn) {
    return jrn->count;
}

StatusCode jrn_rollback(Journal *jrn, int steps, Snapshot *out) {
    int i;
    if (steps < 1 || steps > jrn->count) {
        return ST_EMPTY;
    }
    for (i = 0; i < steps; i += 1) {
        *out = jrn->entries[jrn->count - 1];
        jrn->count -= 1;
    }
    return ST_OK;
}

void jrn_free(Journal *jrn) {
    free(jrn->entries);
    jrn->entries = NULL;
    jrn->count = 0;
    jrn->capacity = 0;
}
