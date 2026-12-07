#include "common.h"

void jrn_init(Journal *journal) { journal->count = 0; }

StatusCode jrn_record(Journal *journal, JKind kind, const DomThreat *before, const DomThreat *after) {
    if (journal->count >= JRN_MAX) return ST_RANGE;
    JEntry *entry = &journal->entries[journal->count++];
    memset(entry, 0, sizeof(*entry));
    entry->kind = kind;
    if (before != NULL) {
        entry->has_before = 1;
        entry->before = *before;
    }
    if (after != NULL) {
        entry->has_after = 1;
        entry->after = *after;
    }
    return ST_OK;
}

StatusCode jrn_pop(Journal *journal, JEntry *out) {
    if (journal->count <= 0) return ST_EMPTY;
    *out = journal->entries[--journal->count];
    return ST_OK;
}

int jrn_count(const Journal *journal) { return journal->count; }
