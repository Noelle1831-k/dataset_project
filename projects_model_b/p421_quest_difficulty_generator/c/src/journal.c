#include "common.h"

static bool jrn_reserve(Journal *journal, size_t needed) {
    if (needed <= journal->capacity) {
        return true;
    }
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    JournalEntry *items = (JournalEntry *)realloc(
        journal->items, capacity * sizeof(JournalEntry));
    if (items == NULL) {
        return false;
    }
    journal->items = items;
    journal->capacity = capacity;
    return true;
}

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

size_t jrn_revision(const Journal *journal) {
    return journal->count;
}

static StatusCode jrn_append(Journal *journal, JournalKind kind, const char *id,
                             const Quest *prior) {
    if (!jrn_reserve(journal, journal->count + 1)) {
        return ST_BAD_ARG;
    }
    JournalEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = kind;
    memcpy(entry->id, id, strlen(id) + 1);
    if (prior != NULL) {
        entry->prior = *prior;
    }
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_record_add(Journal *journal, const char *id) {
    return jrn_append(journal, JRN_ADD, id, NULL);
}

StatusCode jrn_record_delete(Journal *journal, const Quest *quest) {
    return jrn_append(journal, JRN_DELETE, quest->id, quest);
}

StatusCode jrn_record_modify(Journal *journal, const Quest *quest) {
    return jrn_append(journal, JRN_MODIFY, quest->id, quest);
}

size_t jrn_rollback(Journal *journal, Registry *registry, size_t steps) {
    size_t restored = 0;
    Quest discarded;
    while (restored < steps && journal->count > 0) {
        JournalEntry *entry = &journal->items[journal->count - 1];
        journal->count -= 1;
        if (entry->kind == JRN_ADD) {
            reg_remove(registry, entry->id, &discarded);
        } else if (entry->kind == JRN_DELETE) {
            reg_add(registry, &entry->prior);
        } else {
            reg_replace(registry, &entry->prior);
        }
        restored += 1;
    }
    return restored;
}
