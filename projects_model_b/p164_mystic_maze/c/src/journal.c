#include "common.h"

static Frame *frame_at(Journal *journal, size_t index) {
    return &journal->frames[(journal->start + index) % JOURNAL_CAP];
}

bool jrn_init(Journal *journal) {
    journal->frames = (Frame *)malloc(sizeof(Frame) * JOURNAL_CAP);
    journal->start = 0;
    journal->count = 0;
    return journal->frames != NULL;
}

void jrn_free(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
}

void jrn_record(Journal *journal, const char *op, const Registry *reg) {
    Frame *slot;
    if (journal->count == JOURNAL_CAP) {
        journal->start = (journal->start + 1) % JOURNAL_CAP;
        journal->count--;
    }
    slot = frame_at(journal, journal->count);
    strncpy(slot->op, op, sizeof(slot->op) - 1);
    slot->op[sizeof(slot->op) - 1] = '\0';
    for (int i = 0; i < reg->count; i++) {
        slot->heroes[i] = reg->heroes[i];
    }
    slot->count = reg->count;
    journal->count++;
}

bool jrn_rewind(Journal *journal, size_t steps, Registry *reg) {
    Frame *frame;
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    frame = frame_at(journal, journal->count - steps);
    reg_restore(reg, frame);
    journal->count -= steps;
    return true;
}
