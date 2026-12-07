#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

StatusCode jrn_record(Journal *journal, JournalKind kind, const char *concept_id,
                      const Concept *before, const char **err) {
    if (journal->count >= JRN_MAX_ENTRIES) {
        lex_set_error(err, "RANGE");
        return ST_BAD_ARG;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = kind;
    strcpy(entry->concept_id, concept_id);
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    journal->count += 1;
    return ST_OK;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

bool jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count == 0) {
        return false;
    }
    journal->count -= 1;
    *out = journal->entries[journal->count];
    return true;
}
