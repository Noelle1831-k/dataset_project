#include "common.h"

static bool jrn_empty(const Journal *journal) {
    return journal->count <= 0;
}

static void jrn_trim(Journal *journal) {
    while (journal->count > HISTORY_DEPTH) {
        memmove(&journal->items[0], &journal->items[1],
                sizeof(Snapshot) * (size_t)(journal->count - 1));
        journal->count -= 1;
    }
}

StatusCode jrn_push(Journal *journal, const Registry *state, int step) {
    journal->items[journal->count].state = *state;
    journal->items[journal->count].step = step;
    journal->count += 1;
    jrn_trim(journal);
    return ST_OK;
}

StatusCode jrn_pop(Journal *journal, Snapshot *out) {
    if (jrn_empty(journal)) return ST_NO_HISTORY;
    journal->count -= 1;
    *out = journal->items[journal->count];
    return ST_OK;
}
