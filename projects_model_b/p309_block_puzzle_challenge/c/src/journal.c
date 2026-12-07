#include "common.h"

void jrn_init(Journal *journal) {
    journal->depth = 0;
}

void jrn_reset(Journal *journal) {
    journal->depth = 0;
}

void jrn_capture(Journal *journal, const Run *run) {
    Snapshot *snapshot;
    int index;
    if (journal->depth == MAX_SNAPS) {
        for (index = 1; index < MAX_SNAPS; index++) {
            journal->items[index - 1] = journal->items[index];
        }
        journal->depth--;
    }
    snapshot = &journal->items[journal->depth];
    snapshot->run_id = run->id;
    memcpy(snapshot->board, run->board, sizeof(run->board));
    snapshot->score = run->score;
    snapshot->lines = run->lines;
    snapshot->moves = run->moves;
    snapshot->combo = run->combo;
    strcpy(snapshot->status, run->status);
    memcpy(snapshot->hand, run->hand, sizeof(run->hand));
    snapshot->next_index = run->next_index;
    journal->depth++;
}

int jrn_rollback(Journal *journal, Run *run, int count) {
    int applied = 0;
    while (applied < count && journal->depth > 0) {
        Snapshot *snapshot = &journal->items[journal->depth - 1];
        journal->depth--;
        if (snapshot->run_id != run->id) {
            continue;
        }
        memcpy(run->board, snapshot->board, sizeof(run->board));
        run->score = snapshot->score;
        run->lines = snapshot->lines;
        run->moves = snapshot->moves;
        run->combo = snapshot->combo;
        strcpy(run->status, snapshot->status);
        memcpy(run->hand, snapshot->hand, sizeof(run->hand));
        run->next_index = snapshot->next_index;
        applied++;
    }
    return applied;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}
