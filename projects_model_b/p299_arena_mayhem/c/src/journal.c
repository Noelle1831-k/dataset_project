#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_push(Journal *journal, const Player *roster, int count,
              int64_t tick, const char *label) {
    JournalFrame *frame;
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        JournalFrame *grown = (JournalFrame *)realloc(journal->frames, next * sizeof(JournalFrame));
        if (grown == NULL) {
            return false;
        }
        journal->frames = grown;
        journal->capacity = next;
    }
    frame = &journal->frames[journal->count];
    memcpy(frame->roster, roster, (size_t)count * sizeof(Player));
    frame->nplayers = count;
    frame->tick = tick;
    snprintf(frame->label, sizeof(frame->label), "%s", label);
    journal->count += 1;
    return true;
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int steps, JournalFrame **frame) {
    size_t index;
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps < 1 || (size_t)steps > journal->count) {
        return ST_BAD_ARG;
    }
    index = journal->count - (size_t)steps;
    *frame = &journal->frames[index];
    journal->count = index;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
