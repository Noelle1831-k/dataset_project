#include "common.h"

bool jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static bool jrn_ensure(Journal *journal, int need) {
    if (need <= journal->capacity) {
        return true;
    }
    int capacity = journal->capacity == 0 ? 8 : journal->capacity;
    while (capacity < need) {
        capacity *= 2;
    }
    JournalState *items = realloc(journal->items, sizeof(JournalState) * (size_t)capacity);
    if (items == NULL) {
        return false;
    }
    journal->items = items;
    journal->capacity = capacity;
    return true;
}

bool jrn_reset(Journal *journal, const JournalState *state) {
    if (!jrn_ensure(journal, 1)) {
        return false;
    }
    journal->count = 1;
    journal->items[0] = *state;
    return true;
}

bool jrn_record(Journal *journal, const JournalState *state) {
    if (!jrn_ensure(journal, journal->count + 1)) {
        return false;
    }
    journal->items[journal->count] = *state;
    journal->count++;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count > 0 ? journal->count - 1 : 0;
}

bool jrn_rollback(Journal *journal, int steps, JournalState *out) {
    if (steps < 1 || steps > jrn_depth(journal)) {
        return false;
    }
    int target = journal->count - 1 - steps;
    *out = journal->items[target];
    journal->count = target + 1;
    return true;
}
