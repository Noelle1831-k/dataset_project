#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record_profile(Journal *journal, const Profile *profile, const char *user) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = 0;
    snprintf(entry->user, sizeof(entry->user), "%s", user);
    entry->had_old = profile != NULL;
    if (profile != NULL) {
        dom_clone_profile(&entry->old_profile, profile);
    }
    journal->count += 1;
}

void jrn_record_library(Journal *journal, int count) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = 1;
    entry->library_count = count;
    journal->count += 1;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int restored = 0;
    while (restored < steps && journal->count > 0) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        if (entry->kind == 1) {
            reg_truncate_exercises(registry, entry->library_count);
        } else if (entry->had_old) {
            reg_upsert_profile(registry, &entry->old_profile);
        } else {
            reg_remove_profile(registry, entry->user);
        }
        journal->count -= 1;
        restored += 1;
    }
    return restored;
}
