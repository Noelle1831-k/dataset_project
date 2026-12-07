#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_capture(Journal *journal, const Registry *reg) {
    if (journal->count >= MAX_SNAPSHOTS) return;
    if (journal->count >= journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        if (next > MAX_SNAPSHOTS) next = MAX_SNAPSHOTS;
        Snapshot **items = realloc(journal->items, sizeof(Snapshot *) * (size_t)next);
        if (items == NULL) return;
        journal->items = items;
        journal->capacity = next;
    }
    Snapshot *snapshot = malloc(sizeof(Snapshot));
    if (snapshot == NULL) return;
    reg_export(reg, snapshot);
    journal->items[journal->count++] = snapshot;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, i64 steps, i64 *restored) {
    if (steps <= 0 || steps > journal->count) return ST_RANGE;
    Snapshot *state = NULL;
    for (i64 count = 0; count < steps; ++count) {
        Snapshot *popped = journal->items[--journal->count];
        if (state != NULL) free(state);
        state = popped;
    }
    if (state == NULL) return ST_RANGE;
    reg_import(reg, state);
    free(state);
    journal->total_rollbacks += steps;
    *restored = steps;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) free(journal->items[index]);
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
