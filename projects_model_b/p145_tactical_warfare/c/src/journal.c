#include "common.h"

bool jrn_init(Journal *journal, int capacity) {
    if (capacity < 1) {
        return false;
    }
    journal->entries = calloc((size_t)capacity, sizeof(Registry));
    if (journal->entries == NULL) {
        journal->capacity = 0;
        journal->count = 0;
        return false;
    }
    journal->capacity = capacity;
    journal->count = 0;
    return true;
}

void jrn_reset(Journal *journal) {
    journal->count = 0;
}

int jrn_count(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count >= journal->capacity && journal->count > 0) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(Registry) * (size_t)(journal->count - 1));
        journal->count -= 1;
    }
    if (journal->count < journal->capacity) {
        journal->entries[journal->count] = *reg;
        journal->count += 1;
    }
}

bool jrn_rollback(Journal *journal, Registry *reg, int steps) {
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    int offset = journal->count - steps;
    *reg = journal->entries[offset];
    journal->count = offset;
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
