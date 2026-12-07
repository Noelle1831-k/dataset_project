#include "common.h"

void jrn_init(Journal *journal) { journal->count = 0; }

void jrn_push(Journal *journal, Snapshot *snapshot) {
    if (journal->count == MAX_JOURNAL) {
        snap_free(&journal->entries[0]);
        for (int index = 1; index < journal->count; index++) {
            journal->entries[index - 1] = journal->entries[index];
        }
        journal->count--;
    }
    journal->entries[journal->count++] = *snapshot;
    snapshot->items = NULL;
    snapshot->count = 0;
}

int jrn_depth(const Journal *journal) { return journal->count; }

int jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    if (journal->count == 0) return 0;
    if (steps < 1 || steps > journal->count) return 0;
    int index = journal->count - (int)steps;
    reg_restore(registry, &journal->entries[index]);
    for (int cursor = index; cursor < journal->count; cursor++) snap_free(&journal->entries[cursor]);
    journal->count = index;
    return 1;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; index++) snap_free(&journal->entries[index]);
    journal->count = 0;
}
