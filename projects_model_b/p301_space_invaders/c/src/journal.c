#include "common.h"

static bool ensure_capacity(Journal *journal, int needed) {
    if (needed <= journal->capacity) return true;
    int capacity = journal->capacity > 0 ? journal->capacity : 8;
    while (capacity < needed) capacity *= 2;
    Frame *frames = (Frame *)realloc(journal->frames,
                                     (size_t)capacity * sizeof(Frame));
    if (frames == NULL) return false;
    journal->frames = frames;
    journal->capacity = capacity;
    return true;
}

void jrn_reset(Journal *journal, const Frame *frame) {
    if (!ensure_capacity(journal, 1)) return;
    journal->frames[0] = *frame;
    journal->count = 1;
}

StatusCode jrn_capture(Journal *journal, const Frame *frame) {
    if (!ensure_capacity(journal, journal->count + 1)) return ST_LIMIT;
    journal->frames[journal->count++] = *frame;
    return ST_OK;
}

bool jrn_rollback(Journal *journal, int steps, Frame *restored) {
    if (steps < 1 || steps >= journal->count) return false;
    journal->count -= steps;
    *restored = journal->frames[journal->count - 1];
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
