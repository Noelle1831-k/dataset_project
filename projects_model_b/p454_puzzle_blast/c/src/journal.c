#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(Journal));
}

void jrn_clear(Journal *journal) {
    for (int index = 0; index < journal->count; index += 1) {
        dom_free(&journal->entries[index]);
    }
    journal->count = 0;
}

StatusCode jrn_push(Journal *journal, const GameState *snapshot) {
    if (journal->count == JRN_LIMIT) {
        dom_free(&journal->entries[0]);
        for (int index = 1; index < journal->count; index += 1) {
            journal->entries[index - 1] = journal->entries[index];
        }
        journal->count -= 1;
    }
    StatusCode status = dom_clone(&journal->entries[journal->count], snapshot);
    if (status != ST_OK) {
        return status;
    }
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_pop(Journal *journal, GameState *restored) {
    if (journal->count == 0) {
        return ST_NO_HISTORY;
    }
    journal->count -= 1;
    *restored = journal->entries[journal->count];
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
