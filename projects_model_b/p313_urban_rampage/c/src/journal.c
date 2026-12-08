#include "common.h"

void jrn_init(JournalLog *jrn, int depth) {
    memset(jrn, 0, sizeof(*jrn));
    if (depth < 1) {
        depth = 1;
    }
    if (depth > MAX_DEPTH) {
        depth = MAX_DEPTH;
    }
    jrn->depth = depth;
}

void jrn_capture(JournalLog *jrn, const Registry *reg) {
    int idx;
    if (jrn->count < jrn->depth) {
        idx = (jrn->start + jrn->count) % jrn->depth;
        reg_snapshot(reg, &jrn->entries[idx]);
        jrn->count += 1;
    } else {
        idx = jrn->start;
        reg_snapshot(reg, &jrn->entries[idx]);
        jrn->start = (jrn->start + 1) % jrn->depth;
    }
}

int jrn_size(const JournalLog *jrn) {
    return jrn->count;
}

int64_t jrn_peek_turn(const JournalLog *jrn) {
    int idx;
    if (jrn->count == 0) {
        return -1;
    }
    idx = (jrn->start + jrn->count - 1) % jrn->depth;
    if (!jrn->entries[idx].has_campaign) {
        return -1;
    }
    return jrn->entries[idx].campaign.turn;
}

StatusCode jrn_replay(JournalLog *jrn, Registry *reg, int steps, int64_t *turn, char *code) {
    int idx;
    if (jrn->count == 0) {
        snprintf(code, CODE_MAX, "ERR EMPTY");
        return ST_EMPTY;
    }
    if (steps > jrn->count) {
        snprintf(code, CODE_MAX, "ERR EMPTY depth=%d", jrn->count);
        return ST_EMPTY;
    }
    idx = (jrn->start + jrn->count - steps) % jrn->depth;
    reg_restore(reg, &jrn->entries[idx]);
    jrn->count -= steps;
    *turn = reg->has_campaign ? reg->campaign.turn : 0;
    return ST_OK;
}
