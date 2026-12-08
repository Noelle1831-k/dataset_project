#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->depth = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->depth; index++) {
        free(journal->entries[index].state);
        journal->entries[index].state = NULL;
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->depth = 0;
    journal->cap = 0;
}

static bool jrn_reserve(Journal *journal, int wanted) {
    if (wanted <= journal->cap) {
        return true;
    }
    int next = journal->cap == 0 ? 8 : journal->cap * 2;
    while (next < wanted) {
        next *= 2;
    }
    Snapshot *grown = realloc(journal->entries, sizeof(Snapshot) * (size_t)next);
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->cap = next;
    return true;
}

bool jrn_record(Journal *journal, const char *operation, const Registry *reg) {
    if (!jrn_reserve(journal, journal->depth + 1)) {
        return false;
    }
    Run *copy = NULL;
    if (reg->count > 0) {
        copy = malloc(sizeof(Run) * (size_t)reg->count);
        if (copy == NULL) {
            return false;
        }
        memcpy(copy, reg->runs, sizeof(Run) * (size_t)reg->count);
    }
    Snapshot *entry = &journal->entries[journal->depth];
    snprintf(entry->operation, sizeof(entry->operation), "%s", operation);
    entry->state = copy;
    entry->count = reg->count;
    journal->depth++;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

int jrn_rollback(Journal *journal, Registry *reg, int steps) {
    int applied = 0;
    while (applied < steps && journal->depth > 0) {
        Snapshot *entry = &journal->entries[journal->depth - 1];
        reg_restore(reg, entry->state, entry->count);
        free(entry->state);
        entry->state = NULL;
        journal->depth--;
        applied++;
    }
    return applied;
}
