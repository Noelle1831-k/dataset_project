#include "common.h"

static void copy_cap(char *dst, size_t cap, const char *src) {
    if (cap == 0) return;
    strncpy(dst, src, cap - 1);
    dst[cap - 1] = '\0';
}

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

StatusCode jrn_record(Journal *journal, const char *operation, const char *id,
                      const Snippet *before) {
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) return ST_BAD_ARG;
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    copy_cap(entry->operation, sizeof(entry->operation), operation);
    copy_cap(entry->id, sizeof(entry->id), id);
    if (before != NULL) {
        entry->has_before = true;
        entry->before = *before;
    }
    journal->count += 1;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int reverted = 0;
    while (reverted < steps && journal->count > 0) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        if (strcmp(entry->operation, "register") == 0) {
            reg_remove(registry, entry->id, NULL);
        } else if (entry->has_before) {
            reg_put(registry, &entry->before);
        }
        journal->count -= 1;
        reverted += 1;
    }
    return reverted;
}
