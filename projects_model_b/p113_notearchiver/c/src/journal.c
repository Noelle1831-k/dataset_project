#include "common.h"

Journal *jrn_create(void) {
    return (Journal *)calloc(1, sizeof(Journal));
}

void jrn_destroy(Journal *journal) {
    free(journal);
}

void jrn_record(Journal *journal, const Note *before, const Note *after) {
    if (journal->count >= NA_MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->had_before = before != NULL;
    if (before != NULL) {
        dom_clone(&entry->before, before);
    }
    snprintf(entry->nid, NA_MAX_IDENT + 1, "%s", after->nid);
    journal->count += 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int jrn_undo(Journal *journal, int count, Registry *reg) {
    int undone = 0;
    while (undone < count && journal->count > 0) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        journal->count -= 1;
        if (entry->had_before) {
            reg_put(reg, &entry->before);
        } else {
            reg_drop(reg, entry->nid);
        }
        undone += 1;
    }
    return undone;
}
