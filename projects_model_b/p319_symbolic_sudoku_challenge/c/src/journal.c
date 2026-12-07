#include "common.h"

void jrn_record(Journal *journal, const Registry *registry, int moves, int hints, int undos) {
    Snapshot *snapshot;
    if (journal->size >= JOURNAL_MAX) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(Snapshot) * (size_t)(JOURNAL_MAX - 1));
        journal->size = JOURNAL_MAX - 1;
    }
    snapshot = &journal->entries[journal->size];
    memcpy(snapshot->grid, registry->grid, sizeof(snapshot->grid));
    snapshot->moves = moves;
    snapshot->hints = hints;
    snapshot->undos = undos;
    ++journal->size;
}

int jrn_pop(Journal *journal, Snapshot *snapshot) {
    if (journal->size <= 0) return 0;
    --journal->size;
    *snapshot = journal->entries[journal->size];
    return 1;
}

void jrn_clear(Journal *journal) {
    journal->size = 0;
}

int jrn_size(const Journal *journal) {
    return journal->size;
}
