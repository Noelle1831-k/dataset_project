#include "common.h"

void jrn_init(Journal *journal, Registry *registry) {
    memset(journal, 0, sizeof(*journal));
    journal->registry = registry;
}

int jrn_record(Journal *journal, const char *label) {
    (void)label;
    Snapshot *snapshot = snapshot_create(journal->registry);
    if (snapshot == NULL) return -1;
    if (journal->count >= MAX_FRAMES) {
        snapshot_free(journal->frames[0]);
        memmove(&journal->frames[0], &journal->frames[1],
                (size_t)(MAX_FRAMES - 1) * sizeof(Snapshot *));
        journal->count -= 1;
    }
    journal->frames[journal->count] = snapshot;
    journal->count += 1;
    journal->applied_total += 1;
    return journal->count;
}

int jrn_available(const Journal *journal) { return journal->count; }

StatusCode jrn_rollback(Journal *journal, int64_t steps, int *remaining) {
    if (steps < 1 || journal->count == 0 || steps > journal->count) return ST_BAD_ARG;
    int target = journal->count - (int)steps - 1;
    const Snapshot *snapshot = target >= 0 ? journal->frames[target] : NULL;
    reg_restore(journal->registry, snapshot);
    for (int index = target + 1; index < journal->count; ++index) {
        snapshot_free(journal->frames[index]);
    }
    journal->count = target + 1;
    *remaining = journal->count;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        snapshot_free(journal->frames[index]);
    }
    journal->count = 0;
}
