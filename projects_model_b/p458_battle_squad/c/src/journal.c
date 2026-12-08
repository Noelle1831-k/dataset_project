#include "common.h"

static StatusCode journal_store(Journal *journal, const Unit *units, int count,
                                const Battle *battle) {
    Unit *copy = NULL;
    if (count > 0) {
        copy = (Unit *)malloc(sizeof(Unit) * (size_t)count);
        if (copy == NULL) {
            return ST_FULL;
        }
        memcpy(copy, units, sizeof(Unit) * (size_t)count);
    }
    if (journal->count >= MAX_FRAMES) {
        free(journal->frames[0].units);
        for (int i = 0; i + 1 < journal->count; i++) {
            journal->frames[i] = journal->frames[i + 1];
        }
        journal->count--;
    }
    Frame *frame = &journal->frames[journal->count];
    frame->units = copy;
    frame->count = count;
    frame->battle = *battle;
    journal->count++;
    return ST_OK;
}

StatusCode jrn_init(Journal *journal, const Unit *units, int count, const Battle *battle) {
    journal->frames = (Frame *)calloc(MAX_FRAMES, sizeof(Frame));
    journal->count = 0;
    if (journal->frames == NULL) {
        return ST_FULL;
    }
    return journal_store(journal, units, count, battle);
}

StatusCode jrn_commit(Journal *journal, const Unit *units, int count, const Battle *battle) {
    return journal_store(journal, units, count, battle);
}

StatusCode jrn_rollback(Journal *journal, int steps, Unit *out_units, int *out_count,
                        Battle *out_battle) {
    if (steps < 1 || steps >= journal->count) {
        return ST_HISTORY;
    }
    int target = journal->count - 1 - steps;
    Frame *frame = &journal->frames[target];
    if (frame->count > 0) {
        memcpy(out_units, frame->units, sizeof(Unit) * (size_t)frame->count);
    }
    *out_count = frame->count;
    *out_battle = frame->battle;
    for (int i = target + 1; i < journal->count; i++) {
        free(journal->frames[i].units);
    }
    journal->count = target + 1;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    if (journal == NULL) {
        return;
    }
    if (journal->frames != NULL) {
        for (int i = 0; i < journal->count; i++) {
            free(journal->frames[i].units);
        }
        free(journal->frames);
    }
    journal->frames = NULL;
    journal->count = 0;
}
