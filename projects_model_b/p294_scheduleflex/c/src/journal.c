#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->count; index++) {
        snapshot_free(&journal->items[index]);
    }
    free(journal->items);
    memset(journal, 0, sizeof(*journal));
}

bool jrn_push(Journal *journal, Snapshot snapshot) {
    if (journal->count == journal->capacity) {
        size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(
            journal->items, capacity * sizeof(Snapshot));
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->capacity = capacity;
    }
    journal->items[journal->count++] = snapshot;
    return true;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_rollback(Journal *journal, size_t steps, size_t *applied,
                  Snapshot *restored) {
    size_t index;
    size_t count = steps < journal->count ? steps : journal->count;
    *applied = count;
    if (count == 0) {
        return false;
    }
    for (index = 0; index < count; index++) {
        Snapshot current = journal->items[--journal->count];
        if (index + 1 == count) {
            *restored = current;
        } else {
            snapshot_free(&current);
        }
    }
    return true;
}
