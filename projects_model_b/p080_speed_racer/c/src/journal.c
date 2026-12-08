#include "common.h"

#define JOURNAL_LIMIT 64

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; i++) free(journal->frames[i].before);
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_record(Journal *journal, const char *label, Racer *before, int count) {
    if (journal->count == JOURNAL_LIMIT) {
        free(journal->frames[0].before);
        memmove(&journal->frames[0], &journal->frames[1],
                (size_t)(journal->count - 1) * sizeof(Frame));
        journal->count--;
    }
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Frame *grown = (Frame *)realloc(journal->frames, (size_t)next * sizeof(Frame));
        if (grown == NULL) return false;
        journal->frames = grown;
        journal->capacity = next;
    }
    Frame *frame = &journal->frames[journal->count];
    strncpy(frame->label, label, sizeof(frame->label) - 1);
    frame->label[sizeof(frame->label) - 1] = '\0';
    frame->before = before;
    frame->count = count;
    journal->count++;
    return true;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (steps < 1 || steps > journal->count) return -1;
    int total = journal->count;
    Racer *target = journal->frames[total - steps].before;
    int target_count = journal->frames[total - steps].count;
    reg_restore(registry, target, target_count);
    for (int i = 0; i < steps; i++) {
        free(journal->frames[journal->count - 1].before);
        journal->count--;
    }
    return reg_count(registry);
}
