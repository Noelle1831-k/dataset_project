#include "common.h"

void jrn_init(Journal *journal) {
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, const Registry *registry, Err *err) {
    if (journal->count >= journal->capacity) {
        int capacity = journal->capacity == 0 ? JOURNAL_CAP : journal->capacity * 2;
        Registry *grown = (Registry *)realloc(journal->snapshots,
                                              sizeof(Registry) * (size_t)capacity);
        if (grown == NULL) {
            err_set(err, "JOURNAL_FULL");
            return false;
        }
        journal->snapshots = grown;
        journal->capacity = capacity;
    }
    journal->snapshots[journal->count] = *registry;
    journal->count += 1;
    return true;
}

bool jrn_undo(Journal *journal, Registry *registry) {
    if (journal->count == 0) return false;
    journal->count -= 1;
    *registry = journal->snapshots[journal->count];
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
