#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

StatusCode jrn_push(Journal *journal, const char *id, const Threat *before) {
    if (journal->count >= TH_JRN_CAP) {
        return ST_BAD_ARG;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    size_t length = strlen(id);
    if (length > 24) {
        return ST_BAD_ARG;
    }
    memcpy(entry->id, id, length + 1);
    entry->existed = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (steps < 1 || steps > journal->count) {
        return ST_EMPTY;
    }
    for (int index = 0; index < steps; ++index) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        if (entry->existed) {
            StatusCode status = reg_put(registry, &entry->before);
            if (status != ST_OK) {
                return status;
            }
        } else {
            StatusCode status = reg_remove(registry, entry->id);
            if (status != ST_OK && status != ST_NOT_FOUND) {
                return status;
            }
        }
        journal->count -= 1;
    }
    return ST_OK;
}
