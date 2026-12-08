#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

StatusCode jrn_record(Journal *journal, const Registry *reg, const char *action) {
    if (journal->count >= JOURNAL_MAX) {
        free(journal->entries[0].image);
        for (int index = 0; index + 1 < journal->count; ++index) {
            journal->entries[index] = journal->entries[index + 1];
        }
        --journal->count;
    }
    Snapshot *image = reg_snapshot(reg);
    if (image == NULL) {
        return ST_NOMEM;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    strncpy(entry->action, action, sizeof(entry->action) - 1);
    entry->action[sizeof(entry->action) - 1] = '\0';
    entry->image = image;
    ++journal->count;
    return ST_OK;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *reg,
                        int64_t *remaining) {
    if (steps < 1 || steps > journal->count) {
        return ST_HISTORY;
    }
    int target = journal->count - (int)steps;
    reg_restore(reg, journal->entries[target].image);
    for (int index = target; index < journal->count; ++index) {
        free(journal->entries[index].image);
        journal->entries[index].image = NULL;
    }
    journal->count = target;
    *remaining = target;
    return ST_OK;
}

void jrn_clear(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        free(journal->entries[index].image);
        journal->entries[index].image = NULL;
    }
    journal->count = 0;
}
