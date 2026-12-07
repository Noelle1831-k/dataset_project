#include "common.h"

void jrn_init(Journal *jrn, const Frame *frame) {
    jrn->n = 1;
    jrn->seq = 0;
    jrn->seqs[0] = 0;
    jrn->frames[0] = *frame;
}

static int jrn_index(const Journal *jrn, int64_t target) {
    for (int i = 0; i < jrn->n; ++i) {
        if (jrn->seqs[i] == target) {
            return i;
        }
    }
    return -1;
}

int64_t jrn_bump(Journal *jrn, const Frame *frame) {
    jrn->seq += 1;
    int slot = jrn_index(jrn, jrn->seq);
    if (slot >= 0) {
        jrn->frames[slot] = *frame;
        return jrn->seq;
    }
    if (jrn->n >= DOM_MAX_SNAPSHOTS) {
        int drop = 1;
        while (drop < jrn->n && jrn->seqs[drop] == 0) {
            drop += 1;
        }
        if (drop >= jrn->n) {
            drop = 0;
        }
        for (int i = drop; i + 1 < jrn->n; ++i) {
            jrn->seqs[i] = jrn->seqs[i + 1];
            jrn->frames[i] = jrn->frames[i + 1];
        }
        jrn->n -= 1;
    }
    jrn->seqs[jrn->n] = jrn->seq;
    jrn->frames[jrn->n] = *frame;
    jrn->n += 1;
    return jrn->seq;
}

Frame *jrn_find(Journal *jrn, int64_t target) {
    for (int i = 0; i < jrn->n; ++i) {
        if (jrn->seqs[i] == target) {
            jrn->seq = target;
            return &jrn->frames[i];
        }
    }
    return NULL;
}

int jrn_size(const Journal *jrn) {
    return jrn->n;
}
