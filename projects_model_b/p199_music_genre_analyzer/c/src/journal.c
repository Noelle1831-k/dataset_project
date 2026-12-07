#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->depth = 0;
    journal->applied = 0;
}

bool jrn_record(JournalLog *journal, JournalOp op, const char *id, const Track *prior) {
    if (journal->depth >= MAX_JOURNAL) {
        return false;
    }
    Undo *entry = &journal->entries[journal->depth++];
    memset(entry, 0, sizeof(*entry));
    entry->op = op;
    strncpy(entry->id, id, MAX_ID - 1);
    if (prior != NULL) {
        entry->has_prior = true;
        entry->prior = *prior;
    }
    journal->applied++;
    return true;
}

bool jrn_pop(JournalLog *journal, Undo *out) {
    if (journal->depth == 0) {
        return false;
    }
    *out = journal->entries[--journal->depth];
    return true;
}

int jrn_depth(const JournalLog *journal) {
    return journal->depth;
}
