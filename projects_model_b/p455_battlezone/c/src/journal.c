#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = (ArenaState *)calloc(JOURNAL_CAP, sizeof(ArenaState));
    journal->capacity = journal->frames == NULL ? 0 : JOURNAL_CAP;
    journal->depth = 0;
}

void jrn_free(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_clear(Journal *journal) {
    journal->depth = 0;
}

void jrn_record(Journal *journal, const ArenaState *state) {
    if (journal->frames == NULL || journal->depth >= journal->capacity) return;
    journal->frames[journal->depth] = *state;
    ++journal->depth;
}

int jrn_rewind(Journal *journal, int64_t steps, ArenaState *out) {
    if (steps < 1 || steps > journal->depth) return 0;
    int target = journal->depth - (int)steps;
    *out = journal->frames[target];
    journal->depth = target;
    return 1;
}
