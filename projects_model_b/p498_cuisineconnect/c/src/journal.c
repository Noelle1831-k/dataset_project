#include "common.h"

void jrn_init(Journal *journal) { journal->count = 0; }

void jrn_record(Journal *journal, const char *label, const Registry *registry) {
    if (journal->count >= JRN_CAP) {
        memmove(&journal->labels[0], &journal->labels[1],
                sizeof(journal->labels[0]) * (size_t)(JRN_CAP - 1));
        memmove(&journal->states[0], &journal->states[1],
                sizeof(journal->states[0]) * (size_t)(JRN_CAP - 1));
        journal->count = JRN_CAP - 1;
    }
    strcpy(journal->labels[journal->count], label);
    reg_state_save(registry, &journal->states[journal->count]);
    journal->count++;
}

int jrn_rollback(Journal *journal, int64_t steps, RegistryState *state, char err[ERR_CAP]) {
    if (steps < 1 || steps > 9) { strcpy(err, "BAD_RANGE"); return 0; }
    if (journal->count == 0) { strcpy(err, "EMPTY_JOURNAL"); return 0; }
    if (steps > (int64_t)journal->count) { strcpy(err, "ROLLBACK_RANGE"); return 0; }
    int index = journal->count - (int)steps;
    *state = journal->states[index];
    journal->count = index;
    return 1;
}
