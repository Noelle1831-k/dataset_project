#include "common.h"
int jrn_record(JournalLog *journal, const Registry *reg) {
    Frame *frame;
    if (journal->depth >= FRAME_MAX) return ST_DOMAIN;
    frame = &journal->frames[journal->depth];
    frame->count = reg->count;
    frame->rows = reg->count == 0 ? NULL : malloc((size_t)reg->count * sizeof(Strategy));
    if (reg->count > 0 && frame->rows == NULL) return ST_DOMAIN;
    if (reg->count > 0) memcpy(frame->rows, reg->rows, (size_t)reg->count * sizeof(Strategy));
    journal->depth += 1;
    return ST_OK;
}
int jrn_rollback(JournalLog *journal, Registry *reg, int64_t steps, int64_t *actual) {
    int take, i;
    if (steps < 0) return ST_BAD_ARG;
    take = steps > journal->depth ? journal->depth : (int)steps;
    if (take > 0) {
        Frame *frame = &journal->frames[journal->depth - take];
        reg_restore(reg, frame->rows, frame->count);
        for (i = journal->depth - take; i < journal->depth; ++i) free(journal->frames[i].rows);
        journal->depth -= take;
    }
    *actual = take;
    return ST_OK;
}
void jrn_clear(JournalLog *journal) {
    int i;
    for (i = 0; i < journal->depth; ++i) free(journal->frames[i].rows);
    journal->depth = 0;
}
