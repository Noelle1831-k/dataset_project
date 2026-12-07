#include "common.h"

Journal *jrn_create(void) {
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    return journal;
}

void jrn_destroy(Journal *journal) {
    free(journal);
}

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal == NULL) return;
    if (journal->count >= JOURNAL_CAP) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(Snapshot) * (size_t)(JOURNAL_CAP - 1));
        journal->count = JOURNAL_CAP - 1;
    }
    reg_snapshot(registry, &journal->entries[journal->count].registry);
    journal->count++;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (journal == NULL || steps < 1 || steps > journal->count) return -1;
    int target = journal->count - steps;
    reg_restore(registry, &journal->entries[target].registry);
    journal->count = target;
    return steps;
}
