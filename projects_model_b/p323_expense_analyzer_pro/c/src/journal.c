#include "common.h"

void jrn_init(Journal *jrn, Snapshot *slots, int cap) {
    jrn->slots = slots;
    jrn->cap = cap;
    jrn->start = 0;
    jrn->count = 0;
    jrn->dropped = 0;
}

void jrn_push(Journal *jrn, const Snapshot *state) {
    int index;
    if (jrn->count < jrn->cap) {
        index = (jrn->start + jrn->count) % jrn->cap;
        jrn->count += 1;
    } else {
        index = jrn->start;
        jrn->start = (jrn->start + 1) % jrn->cap;
        jrn->dropped += 1;
    }
    jrn->slots[index] = *state;
}

void jrn_pop(Journal *jrn) {
    if (jrn->count > 0) {
        jrn->count -= 1;
    }
}

const Snapshot *jrn_rollback(Journal *jrn, int n) {
    int index;
    if (n < 1 || n > jrn->count) {
        return NULL;
    }
    index = (jrn->start + jrn->count - n) % jrn->cap;
    jrn->count -= n;
    return &jrn->slots[index];
}

int jrn_size(const Journal *jrn) {
    return jrn->count;
}
