#include "common.h"

static bool jrn_reserve(JournalLog *journal, size_t needed) {
    JournalEntry *grown = NULL;
    size_t capacity = 0;
    if (needed <= journal->capacity) return true;
    capacity = journal->capacity == 0 ? 16 : journal->capacity * 2;
    while (capacity < needed) capacity *= 2;
    grown = (JournalEntry *)realloc(journal->entries, capacity * sizeof(JournalEntry));
    if (grown == NULL) return false;
    journal->entries = grown;
    journal->capacity = capacity;
    return true;
}

static StatusCode jrn_append(JournalLog *journal, ActionKind kind,
                             const Sample *current, const Sample *previous) {
    JournalEntry *slot = NULL;
    if (!jrn_reserve(journal, journal->count + 1)) return ST_INTERNAL;
    slot = &journal->entries[journal->count];
    slot->kind = kind;
    slot->current = *current;
    if (previous != NULL) slot->previous = *previous;
    journal->count += 1;
    return ST_OK;
}

void jrn_init(JournalLog *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(JournalLog *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

size_t jrn_length(const JournalLog *journal) {
    return journal->count;
}

StatusCode jrn_record_register(JournalLog *journal, const Sample *sample) {
    return jrn_append(journal, ACT_REGISTER, sample, NULL);
}

StatusCode jrn_record_update(JournalLog *journal, const Sample *previous,
                             const Sample *current) {
    return jrn_append(journal, ACT_UPDATE, current, previous);
}

StatusCode jrn_record_remove(JournalLog *journal, const Sample *sample) {
    return jrn_append(journal, ACT_REMOVE, sample, NULL);
}

size_t jrn_undo(JournalLog *journal, Registry *registry, size_t count) {
    size_t undone = 0;
    while (undone < count && journal->count > 0) {
        JournalEntry entry = journal->entries[journal->count - 1];
        journal->count -= 1;
        if (entry.kind == ACT_REGISTER) {
            reg_remove(registry, entry.current.id);
        } else if (entry.kind == ACT_UPDATE) {
            reg_replace(registry, &entry.previous);
        } else {
            reg_add(registry, &entry.current);
        }
        undone += 1;
    }
    return undone;
}
