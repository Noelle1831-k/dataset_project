#include "common.h"

#define TD_JOURNAL_CAP 1024

void jrn_init(Journal *journal) {
    journal->entries = (Snapshot *)calloc(TD_JOURNAL_CAP, sizeof(Snapshot));
    journal->capacity = journal->entries == NULL ? 0 : TD_JOURNAL_CAP;
    journal->depth = 0;
}

void jrn_destroy(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

bool jrn_capture(Journal *journal, const Registry *reg) {
    if (journal->depth >= journal->capacity) return false;
    Snapshot *shot = &journal->entries[journal->depth];
    shot->count = reg->count;
    for (int i = 0; i < reg->count; ++i) shot->cars[i] = reg->cars[i];
    journal->depth += 1;
    return true;
}

int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t steps, StatusCode *status) {
    if (steps < 1) { *status = ST_BAD_ARG; return 0; }
    if (steps > journal->depth) { *status = ST_EMPTY; return 0; }
    int offset = journal->depth - (int)steps;
    Snapshot *target = &journal->entries[offset];
    reg->count = target->count;
    reg->runs = 0;
    for (int i = 0; i < target->count; ++i) {
        reg->cars[i] = target->cars[i];
        reg->runs += target->cars[i].runs;
    }
    journal->depth = offset;
    *status = ST_OK;
    return steps;
}
