#include "common.h"

void jrn_record(Journal *journal, const Registry *reg) {
    Snapshot capture;
    reg_snapshot(reg, &capture);
    if (journal->count == MAX_SNAPSHOTS) {
        memmove(&journal->snaps[0], &journal->snaps[1],
                sizeof(Snapshot) * (size_t)(MAX_SNAPSHOTS - 1));
        --journal->count;
    }
    journal->snaps[journal->count] = capture;
    ++journal->count;
}

void jrn_drop(Journal *journal) {
    if (journal->count > 0) --journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t count) {
    if (journal->count == 0) {
        printf("ERR EMPTY\n");
        return ST_EMPTY;
    }
    if (count < 1 || count > journal->count) {
        printf("ERR RANGE n=%" PRId64 "\n", count);
        return ST_RANGE;
    }
    int index = journal->count - (int)count;
    reg_restore(reg, &journal->snaps[index]);
    journal->count = index;
    printf("OK ROLLBACK restored=%" PRId64 " total=%d\n", count, reg->count);
    return ST_OK;
}
