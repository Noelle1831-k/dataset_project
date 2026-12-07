#include "common.h"

bool jrn_init(Journal *journal, Registry *registry, int limit) {
    int capacity = limit > 0 && limit <= P404_HISTORY ? limit : P404_HISTORY;
    Registry *slots = (Registry *)calloc((size_t)capacity, sizeof(Registry));
    if (slots == NULL) {
        return false;
    }
    journal->slots = slots;
    journal->registry = registry;
    journal->capacity = capacity;
    journal->start = 0;
    journal->count = 0;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_capture(Journal *journal) {
    if (journal->count >= journal->capacity) {
        journal->slots[journal->start] = *journal->registry;
        journal->start = (journal->start + 1) % journal->capacity;
        return true;
    }
    int index = (journal->start + journal->count) % journal->capacity;
    journal->slots[index] = *journal->registry;
    journal->count += 1;
    return true;
}

bool jrn_rollback(Journal *journal, int steps) {
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    int target = (journal->start + journal->count - steps) % journal->capacity;
    *journal->registry = journal->slots[target];
    journal->count -= steps;
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->slots);
    journal->slots = NULL;
    journal->registry = NULL;
    journal->capacity = 0;
    journal->start = 0;
    journal->count = 0;
}
