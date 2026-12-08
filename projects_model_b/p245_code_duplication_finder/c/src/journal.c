#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const char *kind, const char *name,
                const int *prev, int nprev) {
    if (journal->count >= MAX_HISTORY) {
        for (int index = 1; index < journal->count; ++index) {
            journal->entries[index - 1] = journal->entries[index];
        }
        journal->count -= 1;
    }
    JrnEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->name, sizeof(entry->name), "%s", name);
    for (int index = 0; index < nprev; ++index) entry->prev[index] = prev[index];
    entry->nprev = nprev;
    journal->count += 1;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, int count, Registry *reg) {
    for (int step = 0; step < count; ++step) {
        const JrnEntry *entry = &journal->entries[journal->count - 1];
        if (strcmp(entry->kind, "REGISTER") == 0) {
            reg_drop(reg, entry->name);
        } else if (strcmp(entry->kind, "UPDATE") == 0) {
            reg_set_tokens(reg, entry->name, entry->prev, entry->nprev);
        } else {
            reg_restore(reg, entry->name, entry->prev, entry->nprev);
        }
        journal->count -= 1;
    }
    return journal->count;
}
