#include "common.h"

bool jrn_init(Journal *journal, int capacity) {
    journal->states = (GameState *)calloc((size_t)capacity, sizeof(GameState));
    journal->count = 0;
    journal->capacity = journal->states == NULL ? 0 : capacity;
    return journal->states != NULL;
}

void jrn_free(Journal *journal) {
    free(journal->states);
    journal->states = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_reset(Journal *journal, const Engine *engine) {
    journal->count = 0;
    jrn_record(journal, engine);
}

bool jrn_record(Journal *journal, const Engine *engine) {
    if (journal->count >= journal->capacity) {
        return false;
    }
    ops_snapshot(engine, &journal->states[journal->count]);
    journal->count++;
    return true;
}

bool jrn_has_baseline(const Journal *journal) {
    return journal->count > 0;
}

StatusCode jrn_rollback(Journal *journal, Engine *engine, int64_t steps) {
    if (steps < 1 || steps >= (int64_t)journal->count) {
        return ST_RANGE;
    }
    int target = journal->count - (int)steps - 1;
    ops_restore(engine, &journal->states[target]);
    journal->count = target + 1;
    return ST_OK;
}
