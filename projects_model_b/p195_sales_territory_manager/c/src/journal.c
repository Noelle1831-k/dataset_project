#include "common.h"

bool jrn_record(Journal *journal, const char *kind, const char *territory_id,
                const Territory *before) {
    if (journal->count >= MAX_JOURNAL) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->territory_id, sizeof(entry->territory_id), "%s", territory_id);
    if (before != NULL) {
        entry->before = *before;
        entry->has_before = true;
    }
    journal->count++;
    return true;
}

bool jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count == 0) {
        return false;
    }
    journal->count--;
    *out = journal->entries[journal->count];
    return true;
}

size_t jrn_available(const Journal *journal) {
    return journal->count;
}
