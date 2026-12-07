#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record_add(Journal *journal, const char *id) {
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(MAX_JOURNAL - 1) * sizeof(JournalEntry));
        --journal->count;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->add_mode = 1;
    memcpy(entry->id, id, strlen(id) + 1);
    memset(&entry->before, 0, sizeof(entry->before));
    ++journal->count;
}

void jrn_record_before(Journal *journal, const Entity *entity) {
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(MAX_JOURNAL - 1) * sizeof(JournalEntry));
        --journal->count;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->add_mode = 0;
    memcpy(entry->id, entity->id, strlen(entity->id) + 1);
    entry->before = *entity;
    ++journal->count;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int64_t jrn_rollback(Registry *registry, Journal *journal, int64_t steps) {
    int64_t applied = 0;
    while (applied < steps && journal->count > 0) {
        const JournalEntry *entry = &journal->entries[journal->count - 1];
        if (entry->add_mode) {
            reg_discard(registry, entry->id);
        } else {
            reg_put(registry, &entry->before);
        }
        --journal->count;
        ++applied;
    }
    return applied;
}
