#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->limit = 200;
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->count; ++index) {
        free(journal->entries[index].items);
    }
    free(journal->entries);
    jrn_init(journal);
}

static int jrn_grow(Journal *journal) {
    Snapshot *grown;
    size_t capacity;
    if (journal->count < journal->capacity) {
        return 1;
    }
    capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    grown = (Snapshot *)realloc(journal->entries, capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return 0;
    }
    journal->entries = grown;
    journal->capacity = capacity;
    return 1;
}

int jrn_record(Journal *journal, const Registry *registry) {
    Snapshot incoming;
    if (journal->count == journal->limit) {
        free(journal->entries[0].items);
        memmove(journal->entries, journal->entries + 1,
                (journal->count - 1) * sizeof(Snapshot));
        journal->count--;
    }
    if (!jrn_grow(journal)) {
        return 0;
    }
    if (!reg_snapshot(registry, &incoming.items, &incoming.count)) {
        return 0;
    }
    journal->entries[journal->count++] = incoming;
    return 1;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

int jrn_restore(Journal *journal, Registry *registry, int steps) {
    size_t actual = (size_t)steps < journal->count ? (size_t)steps : journal->count;
    size_t index;
    for (index = 0; index < actual; ++index) {
        Snapshot snapshot = journal->entries[journal->count - 1];
        if (!reg_restore(registry, snapshot.items, snapshot.count)) {
            break;
        }
        free(snapshot.items);
        journal->count--;
    }
    return (int)actual;
}
