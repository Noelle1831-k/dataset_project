#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = (Snapshot *)calloc((size_t)MAX_SNAPSHOTS, sizeof(Snapshot));
    journal->len = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
}

void jrn_reset(Journal *journal) {
    journal->len = 0;
}

const char *jrn_record(Journal *journal, const Snapshot *state) {
    if (journal->items == NULL || journal->len >= MAX_SNAPSHOTS) {
        return "CAP";
    }
    journal->items[journal->len] = *state;
    journal->len++;
    return NULL;
}

bool jrn_rollback(Journal *journal, int steps, Snapshot *out) {
    if (steps < 1 || steps >= journal->len) {
        return false;
    }
    int index = journal->len - 1 - steps;
    *out = journal->items[index];
    journal->len = index + 1;
    return true;
}
