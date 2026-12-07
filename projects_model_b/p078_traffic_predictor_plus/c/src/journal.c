#include "common.h"

void jrn_init(JournalLog *journal)
{
    journal->count = 0;
}

bool jrn_full(const JournalLog *journal)
{
    return journal->count >= MAX_JOURNAL;
}

void jrn_record(JournalLog *journal, const char *kind, const char *sid,
                const Segment *before, const Segment *after)
{
    JournalEntry *entry;
    if (jrn_full(journal)) {
        return;
    }
    entry = &journal->entries[journal->count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->sid, sizeof(entry->sid), "%s", sid);
    entry->has_before = before != NULL;
    entry->has_after = after != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    if (after != NULL) {
        entry->after = *after;
    }
    journal->count += 1;
}

int jrn_size(const JournalLog *journal)
{
    return journal->count;
}

bool jrn_empty(const JournalLog *journal)
{
    return journal->count == 0;
}

int64_t jrn_rollback(JournalLog *journal, Registry *registry, int64_t count)
{
    int64_t reverted = 0;
    while (reverted < count && journal->count > 0) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        journal->count -= 1;
        if (strcmp(entry->kind, "REGISTER") == 0) {
            if (reg_contains(registry, entry->sid)) {
                reg_drop(registry, entry->sid);
            }
        } else if (entry->has_before) {
            reg_restore(registry, &entry->before);
        }
        reverted += 1;
    }
    return reverted;
}
