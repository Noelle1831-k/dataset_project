#include "common.h"

static void free_frame(Frame *frame) {
    free(frame->label);
    free(frame->snapshot);
    frame->label = NULL;
    frame->snapshot = NULL;
    frame->count = 0;
}

bool jrn_init(Journal *journal, size_t limit) {
    journal->frames = (Frame *)malloc(sizeof(Frame) * 4);
    journal->count = 0;
    journal->capacity = 4;
    journal->limit = limit;
    return journal->frames != NULL;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; ++index) {
        free_frame(&journal->frames[index]);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static bool ensure_journal_capacity(Journal *journal) {
    if (journal->count < journal->capacity) {
        return true;
    }
    size_t capacity = journal->capacity == 0 ? 4 : journal->capacity * 2;
    Frame *grown = (Frame *)realloc(journal->frames, sizeof(Frame) * capacity);
    if (grown == NULL) {
        return false;
    }
    journal->frames = grown;
    journal->capacity = capacity;
    return true;
}

bool jrn_record(Journal *journal, const char *label, const Color *snapshot, size_t count) {
    if (journal->count == journal->limit) {
        free_frame(&journal->frames[0]);
        for (size_t index = 1; index < journal->count; ++index) {
            journal->frames[index - 1] = journal->frames[index];
        }
        --journal->count;
    }
    if (!ensure_journal_capacity(journal)) {
        return false;
    }
    Frame frame;
    frame.label = (char *)malloc(strlen(label) + 1);
    frame.snapshot = NULL;
    frame.count = count;
    if (frame.label == NULL) {
        return false;
    }
    strcpy(frame.label, label);
    if (count > 0) {
        frame.snapshot = (Color *)malloc(sizeof(Color) * count);
        if (frame.snapshot == NULL) {
            free(frame.label);
            return false;
        }
        memcpy(frame.snapshot, snapshot, sizeof(Color) * count);
    }
    journal->frames[journal->count] = frame;
    ++journal->count;
    return true;
}

size_t jrn_available(const Journal *journal) {
    return journal->count;
}

int jrn_rewind(Journal *journal, int steps, Registry *registry) {
    int actual = 0;
    while (actual < steps && journal->count > 0) {
        Frame *frame = &journal->frames[journal->count - 1];
        reg_restore(registry, frame->snapshot, frame->count);
        free_frame(frame);
        --journal->count;
        ++actual;
    }
    return actual;
}
