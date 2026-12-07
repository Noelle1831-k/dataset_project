#include "common.h"

void frame_free(Frame *frame) {
    free(frame->items);
    frame->items = NULL;
    frame->count = 0;
}

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_clear(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        frame_free(&journal->frames[index]);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    jrn_clear(journal);
}

void jrn_record(Journal *journal, const Frame *frame) {
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 4 : journal->capacity * 2;
        Frame *grown = (Frame *)realloc(journal->frames, (size_t)next * sizeof(Frame));
        if (grown == NULL) return;
        journal->frames = grown;
        journal->capacity = next;
    }
    Frame copy = *frame;
    copy.items = NULL;
    copy.count = 0;
    if (frame->count > 0) {
        copy.items = (Sighting *)malloc((size_t)frame->count * sizeof(Sighting));
        if (copy.items == NULL) return;
        memcpy(copy.items, frame->items, (size_t)frame->count * sizeof(Sighting));
        copy.count = frame->count;
    }
    journal->frames[journal->count++] = copy;
}

StatusCode jrn_take(Journal *journal, int64_t steps, Frame *out) {
    if (steps < 1 || steps > journal->count) return ST_EMPTY;
    int target = journal->count - (int)steps;
    *out = journal->frames[target];
    for (int index = target + 1; index < journal->count; ++index) {
        frame_free(&journal->frames[index]);
    }
    journal->count = target;
    return ST_OK;
}
