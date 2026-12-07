#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const char *id, const Photo *before) {
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(MAX_JOURNAL - 1) * sizeof(JournalEntry));
        journal->count = MAX_JOURNAL - 1;
    }
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    strcpy(entry->id, id);
    if (before != NULL) {
        dom_clone(&entry->snapshot, before);
        entry->has_snapshot = true;
    }
    journal->count += 1;
}

int jrn_pending(const Journal *journal, const char *id) {
    int pending = 0;
    for (int i = 0; i < journal->count; ++i) {
        if (strcmp(journal->entries[i].id, id) == 0) pending += 1;
    }
    return pending;
}

StatusCode jrn_rollback(Journal *journal, const char *id, int steps,
                        Registry *reg, int *applied, int *remaining) {
    int done = 0;
    while (done < steps) {
        int index = -1;
        JournalEntry saved;
        for (int cursor = journal->count - 1; cursor >= 0; --cursor) {
            if (strcmp(journal->entries[cursor].id, id) == 0) {
                index = cursor;
                break;
            }
        }
        if (index < 0) break;
        saved = journal->entries[index];
        memmove(&journal->entries[index], &journal->entries[index + 1],
                (size_t)(journal->count - index - 1) * sizeof(JournalEntry));
        journal->count -= 1;
        if (saved.has_snapshot) {
            StatusCode status = reg_put(reg, &saved.snapshot);
            if (status != ST_OK) return status;
        } else {
            reg_remove(reg, id);
        }
        done += 1;
    }
    *applied = done;
    *remaining = jrn_pending(journal, id);
    return ST_OK;
}
