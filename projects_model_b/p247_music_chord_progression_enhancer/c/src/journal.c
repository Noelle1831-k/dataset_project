#include "common.h"

static void jrn_clear(Journal *journal) {
    for (int index = 0; index < journal->count; index += 1) {
        free(journal->history[index].data);
    }
    free(journal->history);
    journal->history = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static StatusCode jrn_push(Journal *journal, ChordList state) {
    if (journal->count >= journal->capacity) {
        int next_capacity = journal->capacity == 0 ? 4 : journal->capacity * 2;
        ChordList *grown = realloc(journal->history, (size_t)next_capacity * sizeof(ChordList));
        if (grown == NULL) {
            free(state.data);
            return ST_BAD_ARG;
        }
        journal->history = grown;
        journal->capacity = next_capacity;
    }
    journal->history[journal->count] = state;
    journal->count += 1;
    return ST_OK;
}

void jrn_init(Journal *journal) {
    journal->history = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    jrn_clear(journal);
}

StatusCode jrn_reset(Journal *journal, const Registry *registry) {
    jrn_clear(journal);
    ChordList state;
    if (reg_snapshot(registry, &state) != ST_OK) {
        return ST_BAD_ARG;
    }
    return jrn_push(journal, state);
}

StatusCode jrn_commit(Journal *journal, const Registry *registry) {
    ChordList state;
    if (reg_snapshot(registry, &state) != ST_OK) {
        return ST_BAD_ARG;
    }
    return jrn_push(journal, state);
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps, int *count_after) {
    int target = journal->count - 1 - steps;
    if (target < 0) {
        return ST_EMPTY;
    }
    if (reg_restore(registry, &journal->history[target]) != ST_OK) {
        return ST_BAD_ARG;
    }
    for (int index = target + 1; index < journal->count; index += 1) {
        free(journal->history[index].data);
    }
    journal->count = target + 1;
    *count_after = registry->count;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->count > 0 ? journal->count - 1 : 0;
}
