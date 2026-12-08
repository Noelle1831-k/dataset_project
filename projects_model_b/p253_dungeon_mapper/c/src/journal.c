#include "common.h"

#define JOURNAL_CAP 64

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_clear(Journal *journal) {
    int index;
    for (index = 0; index < journal->count; ++index) {
        reg_state_free(&journal->states[index]);
    }
    free(journal->states);
    journal->states = NULL;
    journal->count = 0;
    journal->cap = 0;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_push(Journal *journal, const Registry *registry) {
    RegistryState *grown;
    int next_cap;
    if (journal->count >= JOURNAL_CAP) {
        reg_state_free(&journal->states[0]);
        memmove(&journal->states[0], &journal->states[1],
                sizeof(RegistryState) * (size_t)(journal->count - 1));
        journal->count -= 1;
    }
    if (journal->count >= journal->cap) {
        next_cap = journal->cap == 0 ? 8 : journal->cap * 2;
        if (next_cap > JOURNAL_CAP) {
            next_cap = JOURNAL_CAP;
        }
        grown = (RegistryState *)realloc(
            journal->states, sizeof(RegistryState) * (size_t)next_cap);
        if (grown == NULL) {
            return false;
        }
        journal->states = grown;
        journal->cap = next_cap;
    }
    journal->states[journal->count] = reg_snapshot(registry);
    journal->count += 1;
    return true;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int actual = 0;
    while (actual < steps && journal->count > 0) {
        reg_restore(registry, &journal->states[journal->count - 1]);
        journal->count -= 1;
        actual += 1;
    }
    return actual;
}
