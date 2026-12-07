#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, Mission *rows, size_t count) {
    if (journal->depth == journal->capacity) {
        const size_t next = journal->capacity == 0 ? 32 : journal->capacity * 2;
        Frame *frames = (Frame *)realloc(journal->frames, next * sizeof(Frame));
        if (frames == NULL) return false;
        journal->frames = frames;
        journal->capacity = next;
    }
    journal->frames[journal->depth].rows = rows;
    journal->frames[journal->depth].count = count;
    ++journal->depth;
    return true;
}

size_t jrn_depth(const Journal *journal) {
    return journal->depth;
}

bool jrn_can_rollback(const Journal *journal, size_t steps) {
    return steps <= journal->depth;
}

bool jrn_rollback(Journal *journal, Registry *registry, size_t steps) {
    if (!jrn_can_rollback(journal, steps)) return false;
    for (size_t index = 0; index < steps; ++index) {
        Frame *frame = &journal->frames[journal->depth - 1];
        if (!reg_restore(registry, frame->rows, frame->count)) return false;
        free(frame->rows);
        frame->rows = NULL;
        --journal->depth;
    }
    return true;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->depth; ++index) free(journal->frames[index].rows);
    free(journal->frames);
    journal->frames = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}
