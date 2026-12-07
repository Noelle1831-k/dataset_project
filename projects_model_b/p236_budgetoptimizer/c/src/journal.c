#include "common.h"

static bool jrn_reserve(Journal *journal, size_t need) {
    if (need <= journal->cap) {
        return true;
    }
    size_t newcap = journal->cap == 0 ? 16 : journal->cap;
    while (newcap < need) {
        newcap *= 2;
    }
    JournalEntry *entries =
        (JournalEntry *)realloc(journal->entries, newcap * sizeof(JournalEntry));
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->cap = newcap;
    return true;
}

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

size_t jrn_size(const Journal *journal) {
    return journal->len;
}

void jrn_record(Journal *journal, const char *kind, const char *name,
                const Snapshot *before, int64_t income, int64_t income_entries) {
    if (!jrn_reserve(journal, journal->len + 1)) {
        fprintf(stderr, "allocation failure\n");
        exit(1);
    }
    JournalEntry *entry = &journal->entries[journal->len];
    memset(entry, 0, sizeof(JournalEntry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->name, sizeof(entry->name), "%s", name);
    if (before != NULL) {
        entry->has_before = true;
        entry->before = *before;
    }
    entry->income = income;
    entry->income_entries = income_entries;
    journal->len += 1;
}

bool jrn_rollback(Journal *journal, size_t steps, Registry *repo,
                  int64_t *income, int64_t *income_entries) {
    if (steps > journal->len) {
        return false;
    }
    for (size_t step = 0; step < steps; ++step) {
        JournalEntry *entry = &journal->entries[journal->len - 1];
        *income = entry->income;
        *income_entries = entry->income_entries;
        Snapshot before = entry->before;
        bool has_before = entry->has_before;
        char name[P236_MAX_NAME];
        memcpy(name, entry->name, sizeof(name));
        journal->len -= 1;
        if (has_before) {
            reg_restore(repo, &before);
        } else {
            reg_drop(repo, name);
        }
    }
    return true;
}
