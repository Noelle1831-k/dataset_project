#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->revision = 0;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        free(journal->entries[index].items);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(
            journal->entries, sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        journal->entries = grown;
        journal->capacity = next;
    }
    Reaction *copy = NULL;
    int count = 0;
    if (reg_clone(registry, &copy, &count) != 0) {
        return false;
    }
    Snapshot *entry = &journal->entries[journal->count];
    entry->revision = journal->revision;
    entry->items = copy;
    entry->count = count;
    journal->count += 1;
    journal->revision += 1;
    return true;
}

bool jrn_can_rollback(const Journal *journal, int steps) {
    return steps >= 1 && steps <= journal->count;
}

int jrn_rollback(Journal *journal, int steps, Reaction **out_items,
                 int *out_count) {
    if (!jrn_can_rollback(journal, steps)) {
        return 0;
    }
    Reaction *candidate = NULL;
    int candidate_count = 0;
    for (int index = 0; index < steps; ++index) {
        journal->count -= 1;
        Snapshot entry = journal->entries[journal->count];
        free(candidate);
        candidate = entry.items;
        candidate_count = entry.count;
        journal->revision = entry.revision;
    }
    *out_items = candidate;
    *out_count = candidate_count;
    return steps;
}
