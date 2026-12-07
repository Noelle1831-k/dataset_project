#include "common.h"

StatusCode jrn_record(Journal *journal, const char *id, int present, const Trip *before) {
    JournalEntry *slot = NULL;
    if (journal->count >= JOURNAL_LIMIT) {
        memmove(&journal->items[0], &journal->items[1],
                sizeof(JournalEntry) * (JOURNAL_LIMIT - 1));
        journal->count = JOURNAL_LIMIT - 1;
    }
    slot = &journal->items[journal->count];
    memset(slot, 0, sizeof(JournalEntry));
    snprintf(slot->id, sizeof(slot->id), "%s", id);
    slot->present = present;
    if (before != NULL) {
        slot->before = *before;
    }
    journal->count++;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, int64_t count, Registry *reg) {
    int64_t step = 0;
    if (count <= 0) {
        return ST_RANGE;
    }
    if (count > journal->count) {
        return ST_EMPTY;
    }
    for (step = 0; step < count; step++) {
        JournalEntry entry = journal->items[journal->count - 1];
        journal->count--;
        if (entry.present) {
            reg_put(reg, &entry.before);
        } else {
            reg_remove(reg, entry.id);
        }
    }
    return ST_OK;
}
