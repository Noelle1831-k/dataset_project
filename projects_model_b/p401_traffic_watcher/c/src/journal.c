#include "common.h"

StatusCode jrn_record(Journal *journal, const char *kind, const Segment *before) {
    if (journal->count >= JOURNAL_CAP) {
        return ST_RANGE;
    }
    Change *change = &journal->entries[journal->count];
    snprintf(change->kind, sizeof(change->kind), "%s", kind);
    change->before = *before;
    journal->count += 1;
    return ST_OK;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_replay(Journal *journal, Registry *reg, int64_t steps,
                      size_t *applied, size_t *remaining) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps < 1 || (size_t)steps > journal->count) {
        return ST_BAD_ARG;
    }
    size_t done = 0;
    while (done < (size_t)steps) {
        Change *change = &journal->entries[journal->count - 1];
        if (strcmp(change->kind, "REGISTER") == 0) {
            Segment discarded;
            StatusCode status = reg_remove(reg, change->before.id, &discarded);
            if (status != ST_OK) {
                return status;
            }
        } else if (strcmp(change->kind, "UPDATE") == 0 ||
                   strcmp(change->kind, "REMOVE") == 0) {
            reg_restore(reg, &change->before);
        } else {
            return ST_SYNTAX;
        }
        journal->count -= 1;
        done += 1;
    }
    *applied = done;
    *remaining = journal->count;
    return ST_OK;
}
