#include "common.h"

void jrn_free_frame(JournalFrame *frame) {
    free(frame->items);
    frame->items = NULL;
    frame->count = 0;
    frame->turn = 0;
}

StatusCode jrn_capture(Journal *journal, const Registry *registry,
                       int64_t turn) {
    JournalFrame frame;
    if (journal->count >= MAX_JOURNAL) {
        jrn_free_frame(&journal->frames[0]);
        memmove(&journal->frames[0], &journal->frames[1],
                sizeof(JournalFrame) * (size_t)(journal->count - 1));
        journal->count -= 1;
    }
    frame.turn = turn;
    frame.count = reg_copy_items(registry, &frame.items);
    if (frame.count < 0) {
        return ST_INTERNAL;
    }
    journal->frames[journal->count] = frame;
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_undo(Journal *journal, int n, JournalFrame *restored) {
    if (n < 1 || n > journal->count) {
        return ST_NO_HISTORY;
    }
    for (int step = 0; step < n; ++step) {
        JournalFrame candidate = journal->frames[journal->count - 1];
        journal->count -= 1;
        if (step + 1 < n) {
            jrn_free_frame(&candidate);
        } else {
            *restored = candidate;
        }
    }
    return ST_OK;
}

void jrn_clear(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        jrn_free_frame(&journal->frames[index]);
    }
    journal->count = 0;
}
