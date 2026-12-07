#include "common.h"

bool jrn_record_registry(Journal *journal, const Registry *registry,
                         int64_t alerts)
{
    if (journal->depth >= MAX_FRAMES) {
        return false;
    }
    Snapshot *snapshot = (Snapshot *)malloc(sizeof(Snapshot));
    if (snapshot == NULL) {
        return false;
    }
    int count = reg_count(registry);
    snapshot->segments = NULL;
    snapshot->count = count;
    snapshot->alerts = alerts;
    if (count > 0) {
        snapshot->segments = (Segment *)malloc((size_t)count * sizeof(Segment));
        if (snapshot->segments == NULL) {
            free(snapshot);
            return false;
        }
        reg_snapshot(registry, snapshot->segments, count);
    }
    journal->frames[journal->depth] = snapshot;
    journal->depth++;
    return true;
}

int jrn_depth(const Journal *journal)
{
    return journal->depth;
}

int64_t jrn_rollback(Journal *journal, int64_t steps, Snapshot **target)
{
    *target = NULL;
    if (steps <= 0 || journal->depth == 0) {
        return 0;
    }
    int count = (int)(steps < journal->depth ? steps : journal->depth);
    int start = journal->depth - count;
    Snapshot *chosen = journal->frames[start];
    for (int i = start + 1; i < journal->depth; i++) {
        free(journal->frames[i]->segments);
        free(journal->frames[i]);
    }
    journal->depth = start;
    *target = chosen;
    return count;
}

void jrn_clear(Journal *journal)
{
    for (int i = 0; i < journal->depth; i++) {
        free(journal->frames[i]->segments);
        free(journal->frames[i]);
    }
    journal->depth = 0;
}
