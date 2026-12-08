#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, JournalKind kind, const Snippet *old) {
    if (journal->count == JOURNAL_LIMIT) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(JOURNAL_LIMIT - 1) * sizeof(JournalEntry));
        journal->count -= 1;
    }
    journal->entries[journal->count].kind = kind;
    journal->entries[journal->count].old = *old;
    journal->count += 1;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        int *applied) {
    if (steps < 1 || steps > journal->count) {
        return ST_EMPTY;
    }
    *applied = steps;
    while (steps > 0) {
        journal->count -= 1;
        JournalEntry entry = journal->entries[journal->count];
        StatusCode status = ST_OK;
        if (entry.kind == JK_REGISTER) {
            Snippet removed;
            status = reg_remove(registry, entry.old.id, &removed);
        } else if (entry.kind == JK_UPDATE) {
            status = reg_replace(registry, &entry.old);
        } else {
            status = reg_restore(registry, &entry.old);
        }
        if (status != ST_OK) {
            return status;
        }
        steps -= 1;
    }
    return ST_OK;
}
