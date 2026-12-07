#include "common.h"

static bool jrn_ensure(Journal *journal) {
    if (journal->len < journal->cap) {
        return true;
    }
    size_t capacity = journal->cap == 0 ? 16 : journal->cap * 2;
    Snapshot *grown = realloc(journal->entries, capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->cap = capacity;
    return true;
}

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->len; i += 1) {
        free(journal->entries[i].items);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

bool jrn_record(Journal *journal, Snapshot snapshot) {
    if (!jrn_ensure(journal)) {
        free(snapshot.items);
        return false;
    }
    if (journal->len >= 1000) {
        free(journal->entries[0].items);
        for (size_t i = 1; i < journal->len; i += 1) {
            journal->entries[i - 1] = journal->entries[i];
        }
        journal->len -= 1;
    }
    journal->entries[journal->len] = snapshot;
    journal->len += 1;
    return true;
}

int jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    if (steps < 1 || (size_t)steps > journal->len) {
        return ST_EMPTY;
    }
    size_t offset = journal->len - (size_t)steps;
    Snapshot target = journal->entries[offset];
    reg_restore(registry, &target);
    for (size_t i = offset; i < journal->len; i += 1) {
        free(journal->entries[i].items);
    }
    journal->len = offset;
    return ST_OK;
}

size_t jrn_size(const Journal *journal) {
    return journal->len;
}
