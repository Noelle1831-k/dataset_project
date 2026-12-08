#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; i++) {
        free(journal->entries[i].items);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count >= journal->capacity) {
        int capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        RegistryState *entries = realloc(
            journal->entries, (size_t)capacity * sizeof(RegistryState));
        if (entries == NULL) {
            return false;
        }
        journal->entries = entries;
        journal->capacity = capacity;
    }
    RegistryState state;
    reg_snapshot(reg, &state);
    if (state.count > 0 && state.items == NULL) {
        return false;
    }
    journal->entries[journal->count++] = state;
    return true;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_rollback(Journal *journal, Registry *reg, long long steps) {
    if (steps < 0 || steps > journal->count) {
        return false;
    }
    if (steps > 0) {
        int amount = (int)steps;
        int target = journal->count - amount;
        reg_restore(reg, &journal->entries[target]);
        for (int i = target; i < journal->count; i++) {
            free(journal->entries[i].items);
            journal->entries[i].items = NULL;
        }
        journal->count = target;
    }
    return true;
}
