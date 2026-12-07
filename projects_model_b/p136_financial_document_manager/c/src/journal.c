#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

int jrn_depth(const JournalLog *journal) {
    return journal->depth;
}

void jrn_record(JournalLog *journal, const Registry *reg) {
    if (journal->depth >= 1000) {
        free(journal->items[0].docs);
        memmove(&journal->items[0], &journal->items[1],
                (size_t)(journal->depth - 1) * sizeof(Snapshot));
        journal->depth -= 1;
    }
    if (journal->depth >= journal->capacity) {
        int next = journal->capacity == 0 ? 32 : journal->capacity * 2;
        Snapshot *grown = realloc(journal->items, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    Snapshot *entry = &journal->items[journal->depth];
    entry->count = reg->count;
    entry->docs = NULL;
    if (reg->count > 0) {
        entry->docs = malloc((size_t)reg->count * sizeof(Document));
        if (entry->docs == NULL) {
            return;
        }
        for (int index = 0; index < reg->count; index++) {
            dom_clone(&reg->docs[index], &entry->docs[index]);
        }
    }
    journal->depth += 1;
}

int jrn_rollback(JournalLog *journal, Registry *reg, int64_t steps) {
    Snapshot target = {NULL, 0};
    bool has_target = false;
    int applied = 0;
    while (applied < (int)steps && journal->depth > 0) {
        Snapshot current = journal->items[journal->depth - 1];
        journal->depth -= 1;
        if (has_target) {
            free(target.docs);
        }
        target = current;
        has_target = true;
        applied += 1;
    }
    if (has_target) {
        reg_restore(reg, target.docs, target.count);
        free(target.docs);
    }
    return applied;
}

void jrn_free(JournalLog *journal) {
    for (int index = 0; index < journal->depth; index++) {
        free(journal->items[index].docs);
    }
    free(journal->items);
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}
