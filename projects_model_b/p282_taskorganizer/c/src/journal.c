#include "common.h"

StatusCode jrn_init(Journal *journal, const Registry *initial) {
    journal->slots = (Snapshot *)calloc(MAX_SNAPSHOTS, sizeof(Snapshot));
    journal->count = 0;
    journal->capacity = MAX_SNAPSHOTS;
    if (journal->slots == NULL) return ST_BAD_ARG;
    jrn_record(journal, initial, "init");
    return ST_OK;
}

void jrn_record(Journal *journal, const Registry *reg, const char *label) {
    Snapshot *slot;
    if (journal->count >= journal->capacity) return;
    slot = &journal->slots[journal->count++];
    strncpy(slot->label, label, sizeof(slot->label) - 1);
    slot->label[sizeof(slot->label) - 1] = '\0';
    reg_clone(reg, &slot->state);
}

StatusCode jrn_rollback(Journal *journal, int steps, Registry *out, const char **err) {
    int index = journal->count - 1 - steps;
    if (index < 0) { *err = "RANGE"; return ST_BAD_ARG; }
    reg_clone(&journal->slots[index].state, out);
    journal->count = index + 1;
    *err = NULL;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->slots);
    journal->slots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
