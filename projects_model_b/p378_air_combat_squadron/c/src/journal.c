#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const Registry *reg, const char *label) {
    if (journal->depth >= MAX_SNAPSHOTS) {
        for (int index = 1; index < MAX_SNAPSHOTS; index++) {
            journal->snaps[index - 1] = journal->snaps[index];
            strcpy(journal->labels[index - 1], journal->labels[index]);
        }
        journal->depth = MAX_SNAPSHOTS - 1;
    }
    reg_clone(&journal->snaps[journal->depth], reg);
    strcpy(journal->labels[journal->depth], label);
    journal->depth += 1;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps) {
    if (steps < 1 || steps > journal->depth) return ST_ROLLBACK;
    for (int64_t index = 0; index < steps; index++) {
        journal->depth -= 1;
        reg_clone(reg, &journal->snaps[journal->depth]);
        reg->rollbacks += 1;
    }
    return ST_OK;
}
