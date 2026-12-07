#include "common.h"

StatusCode jrn_record(JournalLog *journal, Registry *registry) {
    if (journal->count >= MAX_HISTORY) {
        memmove(&journal->states[0], &journal->states[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Registry));
        journal->count = MAX_HISTORY - 1;
    }
    reg_snapshot(registry, &journal->states[journal->count]);
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_rollback(JournalLog *journal, int count, Registry *restored, int *changed) {
    if (count < 0 || count > journal->count) {
        err_set("RANGE");
        return ST_BAD_ARG;
    }
    *changed = 0;
    if (count == 0) {
        return ST_OK;
    }
    int index = journal->count - count;
    *restored = journal->states[index];
    journal->count = index;
    *changed = 1;
    return ST_OK;
}
