#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

int jrn_count(const Journal *journal) {
    return journal->count;
}

bool jrn_has_capacity(const Journal *journal) {
    return journal->count < MAX_JOURNAL;
}

bool jrn_record(Journal *journal, const char *operation, const char *id,
                const Condition *before) {
    if (!jrn_has_capacity(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(JournalEntry));
    snprintf(entry->operation, sizeof(entry->operation), "%s", operation);
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    entry->before_valid = before != NULL;
    if (before != NULL) {
        dom_clone(before, &entry->before);
    }
    journal->count += 1;
    return true;
}

StatusCode jrn_rewind(Journal *journal, Registry *registry, int steps) {
    if (steps <= 0) {
        return ST_BAD_ARG;
    }
    if (steps > journal->count) {
        return ST_EMPTY;
    }
    for (int index = 0; index < steps; ++index) {
        journal->count -= 1;
        JournalEntry *entry = &journal->entries[journal->count];
        if (entry->before_valid) {
            reg_replace(registry, &entry->before);
        } else {
            reg_remove(registry, entry->id);
        }
    }
    return ST_OK;
}
