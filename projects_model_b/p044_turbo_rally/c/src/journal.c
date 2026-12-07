#include "common.h"

StatusCode jrn_init(Journal *journal, Registry *registry)
{
    memset(journal, 0, sizeof(*journal));
    journal->registry = registry;
    journal->cap = SNAP_MAX;
    journal->snaps = calloc((size_t)journal->cap, sizeof(Snapshot));
    journal->labels = calloc((size_t)journal->cap, sizeof(*journal->labels));
    if (journal->snaps == NULL || journal->labels == NULL) {
        free(journal->snaps);
        free(journal->labels);
        memset(journal, 0, sizeof(*journal));
        return ST_INTERNAL;
    }
    return ST_OK;
}

StatusCode jrn_capture(Journal *journal, const char *label)
{
    if (journal->depth >= journal->cap) {
        snap_free(&journal->snaps[0]);
        memmove(&journal->snaps[0], &journal->snaps[1],
                (size_t)(journal->depth - 1) * sizeof(Snapshot));
        memmove(journal->labels[0], journal->labels[1],
                (size_t)(journal->depth - 1) * sizeof(journal->labels[0]));
        journal->depth -= 1;
    }
    Snapshot snap;
    StatusCode code = reg_snapshot(journal->registry, &snap);
    if (code != ST_OK) {
        return code;
    }
    journal->snaps[journal->depth] = snap;
    snprintf(journal->labels[journal->depth], sizeof(journal->labels[0]), "%s", label);
    journal->depth += 1;
    return ST_OK;
}

int jrn_rollback(Journal *journal, int steps)
{
    if (steps < 1 || steps > journal->depth) {
        return -1;
    }
    int target = journal->depth - steps;
    if (reg_restore(journal->registry, &journal->snaps[target]) != ST_OK) {
        return -1;
    }
    for (int i = target; i < journal->depth; ++i) {
        snap_free(&journal->snaps[i]);
    }
    journal->depth = target;
    return journal->depth;
}

void jrn_free(Journal *journal)
{
    for (int i = 0; i < journal->depth; ++i) {
        snap_free(&journal->snaps[i]);
    }
    free(journal->snaps);
    free(journal->labels);
    memset(journal, 0, sizeof(*journal));
}
