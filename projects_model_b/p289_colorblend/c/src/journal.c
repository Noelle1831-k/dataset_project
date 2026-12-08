#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 0;
}

const char *jrn_record(JournalLog *journal, JournalAction action,
                       const Entity *entity, const Entity *before) {
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return "FULL";
    }
    entry = &journal->entries[journal->count++];
    entry->action = action;
    strcpy(entry->ident, entity->ident);
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    return NULL;
}

int jrn_rollback(JournalLog *journal, Registry *registry, int64_t amount) {
    int64_t applied = 0;
    while (applied < amount && journal->count > 0) {
        JournalEntry entry = journal->entries[--journal->count];
        if (entry.action == JRN_CREATE) {
            reg_drop(registry, entry.ident);
        } else {
            reg_upsert(registry, &entry.before);
        }
        applied++;
    }
    return (int)applied;
}

int jrn_remaining(const JournalLog *journal) {
    return journal->count;
}
