#include "common.h"

bool jrn_init(Journal *journal) {
    journal->capacity = 8;
    journal->entries = calloc((size_t)journal->capacity, sizeof(Snapshot));
    if (journal->entries == NULL) {
        return false;
    }
    journal->entries[0].items = NULL;
    journal->entries[0].count = 0;
    journal->version = 0;
    return true;
}

int jrn_commit(Journal *journal, const Registry *reg) {
    if (journal->version + 1 >= journal->capacity) {
        int next_capacity = journal->capacity * 2;
        Snapshot *grown = realloc(journal->entries,
                                  (size_t)next_capacity * sizeof(Snapshot));
        if (grown == NULL) {
            return -1;
        }
        journal->entries = grown;
        journal->capacity = next_capacity;
    }
    const int next = journal->version + 1;
    Snapshot *slot = &journal->entries[next];
    slot->count = reg->count;
    slot->items = NULL;
    if (reg->count > 0) {
        slot->items = malloc((size_t)reg->count * sizeof(Shape));
        if (slot->items == NULL) {
            return -1;
        }
        memcpy(slot->items, reg->items, (size_t)reg->count * sizeof(Shape));
    }
    journal->version = next;
    return next;
}

int jrn_version(const Journal *journal) {
    return journal->version;
}

bool jrn_restore(Journal *journal, Registry *reg, int target) {
    if (target < 0 || target > journal->version) {
        return false;
    }
    for (int i = target + 1; i <= journal->version; ++i) {
        free(journal->entries[i].items);
        journal->entries[i].items = NULL;
        journal->entries[i].count = 0;
    }
    reg_restore(reg, journal->entries[target].items,
                journal->entries[target].count);
    journal->version = target;
    return true;
}
