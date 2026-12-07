#include "common.h"

static int grow_journal(Journal *journal, size_t needed) {
    if (needed <= journal->cap) return 1;
    size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
    while (next < needed) next *= 2;
    Snapshot *items = (Snapshot *)realloc(journal->items, next * sizeof(Snapshot));
    if (items == NULL) return 0;
    journal->items = items;
    journal->cap = next;
    return 1;
}

static void snapshot_free(Snapshot *snapshot) {
    free(snapshot->dishes);
    free(snapshot->plans);
    snapshot->dishes = NULL;
    snapshot->plans = NULL;
    snapshot->dish_count = 0;
    snapshot->plan_count = 0;
}

int jrn_record(Journal *journal, Snapshot *snapshot) {
    if (journal == NULL || snapshot == NULL) return 0;
    if (!grow_journal(journal, journal->size + 1)) return 0;
    journal->items[journal->size] = *snapshot;
    ++journal->size;
    snapshot->dishes = NULL;
    snapshot->plans = NULL;
    snapshot->dish_count = 0;
    snapshot->plan_count = 0;
    return 1;
}

size_t jrn_size(const Journal *journal) { return journal->size; }
int64_t jrn_rollbacks(const Journal *journal) { return journal->rollbacks; }

size_t jrn_rollback(Journal *journal, Registry *reg, size_t steps) {
    if (journal->size == 0 || steps == 0) return 0;
    size_t actual = steps < journal->size ? steps : journal->size;
    for (size_t index = 0; index < actual; ++index) {
        Snapshot *state = &journal->items[journal->size - 1];
        reg_restore(reg, state);
        snapshot_free(state);
        --journal->size;
    }
    ++journal->rollbacks;
    return actual;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->size; ++index) {
        snapshot_free(&journal->items[index]);
    }
    free(journal->items);
    journal->items = NULL;
    journal->size = 0;
    journal->cap = 0;
}
