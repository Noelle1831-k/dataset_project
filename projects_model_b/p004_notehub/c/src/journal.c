#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    journal->limit = NOTE_JOURNAL;
}

void jrn_free(Journal *journal) {
    int index;
    for (index = 0; index < journal->count; index++) {
        free(journal->frames[index].notes);
        journal->frames[index].notes = NULL;
    }
    journal->count = 0;
}

void jrn_record(Journal *journal, RegistrySnapshot *snapshot) {
    int index;
    journal->sequence++;
    if (journal->count >= journal->limit) {
        free(journal->frames[0].notes);
        for (index = 1; index < journal->count; index++) {
            journal->frames[index - 1] = journal->frames[index];
        }
        journal->count--;
    }
    journal->frames[journal->count] = *snapshot;
    journal->count++;
    snapshot->notes = NULL;
    snapshot->count = 0;
}

int jrn_available(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int steps, Registry *registry,
                        int *history) {
    int start;
    int index;
    RegistrySnapshot target;
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps > journal->count) {
        return ST_RANGE;
    }
    start = journal->count - steps;
    target = journal->frames[start];
    journal->frames[start].notes = NULL;
    for (index = start + 1; index < journal->count; index++) {
        free(journal->frames[index].notes);
        journal->frames[index].notes = NULL;
    }
    journal->count = start;
    reg_restore(registry, &target);
    *history = journal->count;
    return ST_OK;
}
