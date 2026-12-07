#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

bool jrn_record_register(Journal *journal, const char *ident, const char **err) {
    if (journal->count >= JOURNAL_MAX) {
        *err = "HISTORY";
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = 0;
    memcpy(entry->ident, ident, strlen(ident) + 1);
    journal->count++;
    return true;
}

bool jrn_record_snapshot(Journal *journal, int kind, const Project *project,
                         const char **err) {
    if (journal->count >= JOURNAL_MAX) {
        *err = "HISTORY";
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->kind = kind;
    memcpy(entry->ident, project->ident, strlen(project->ident) + 1);
    entry->project = *project;
    entry->has_project = true;
    journal->count++;
    return true;
}

bool jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count <= 0) {
        return false;
    }
    journal->count--;
    *out = journal->entries[journal->count];
    return true;
}

int jrn_remaining(const Journal *journal) {
    return journal->count;
}
