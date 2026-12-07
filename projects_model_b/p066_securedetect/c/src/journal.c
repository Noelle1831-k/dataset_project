#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->snapshots = (Registry *)calloc(MAX_SNAPSHOTS, sizeof(Registry));
    journal->count = 0;
    journal->capacity = journal->snapshots == NULL ? 0 : MAX_SNAPSHOTS;
}

void jrn_free(JournalLog *journal) {
    for (int index = 0; index < journal->count; index += 1) {
        reg_free(&journal->snapshots[index]);
    }
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(JournalLog *journal, const Registry *registry, const char **err) {
    if (journal->count >= journal->capacity) {
        *err = "SYNTAX";
        return ST_INTERNAL;
    }
    if (reg_clone(registry, &journal->snapshots[journal->count], err) != ST_OK) {
        return ST_INTERNAL;
    }
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int64_t steps,
                        const char **err) {
    if (steps > journal->count) {
        *err = "ROLLBACK_RANGE";
        return ST_ROLLBACK_RANGE;
    }
    if (steps == 0) {
        return ST_OK;
    }
    int index = journal->count - (int)steps;
    reg_restore(registry, &journal->snapshots[index]);
    for (int slot = index; slot < journal->count; slot += 1) {
        reg_free(&journal->snapshots[slot]);
    }
    journal->count = index;
    return ST_OK;
}

int64_t jrn_depth(const JournalLog *journal) {
    return journal->count;
}
