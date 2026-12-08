#include "common.h"

bool jrn_init(JournalLog *journal) {
    journal->frames = (Registry *)calloc(MAX_JOURNAL, sizeof(Registry));
    journal->count = 0;
    journal->capacity = journal->frames == NULL ? 0 : MAX_JOURNAL;
    return journal->frames != NULL;
}

void jrn_free(JournalLog *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_reset(JournalLog *journal, const Registry *state) {
    if (journal->frames == NULL || journal->capacity < 1) return ST_STATE;
    journal->frames[0] = *state;
    journal->count = 1;
    return ST_OK;
}

StatusCode jrn_commit(JournalLog *journal, const Registry *state) {
    if (journal->frames == NULL || journal->count >= journal->capacity) return ST_STATE;
    journal->frames[journal->count] = *state;
    journal->count++;
    return ST_OK;
}

int jrn_depth(const JournalLog *journal) {
    return journal->count > 0 ? journal->count - 1 : 0;
}

StatusCode jrn_rollback(JournalLog *journal, int64_t steps, Registry *out, int *remaining) {
    int history = jrn_depth(journal);
    if (steps < 1 || steps > history) return ST_ROLLBACK;
    int target = journal->count - 1 - (int)steps;
    *out = journal->frames[target];
    journal->count = target + 1;
    *remaining = target;
    return ST_OK;
}
