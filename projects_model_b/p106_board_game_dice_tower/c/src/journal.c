#include "common.h"

void jrn_clear(Journal *jrn) {
    jrn->depth = 0;
}

int jrn_record(Journal *jrn, const Registry *reg, int64_t sequence, int64_t next_roll) {
    if (jrn->depth >= MAX_ROLLS) {
        return jrn->depth;
    }
    Snapshot *snapshot = &jrn->snaps[jrn->depth];
    memset(snapshot, 0, sizeof(*snapshot));
    snapshot->roll_count = reg->roll_count;
    snapshot->player_count = reg->player_count;
    snapshot->next_player = reg->next_player;
    snapshot->sequence = sequence;
    snapshot->next_roll = next_roll;
    memcpy(snapshot->players, reg->players,
           (size_t)reg->player_count * sizeof(PlayerRef));
    jrn->depth += 1;
    return jrn->depth;
}

Replay jrn_rollback(Journal *jrn, Registry *reg, int64_t count) {
    Replay replay;
    replay.removed = 0;
    replay.sequence = 0;
    replay.next_roll = 1;
    while (replay.removed < count && jrn->depth > 0) {
        jrn->depth -= 1;
        Snapshot *snapshot = &jrn->snaps[jrn->depth];
        replay.sequence = snapshot->sequence;
        replay.next_roll = snapshot->next_roll;
        reg_restore(reg, snapshot);
        replay.removed += 1;
    }
    return replay;
}

int jrn_depth(const Journal *jrn) {
    return jrn->depth;
}
