#include "common.h"

StatusCode jrn_record(Dataset *dataset, const char *operation) {
    int64_t *copy = NULL;
    size_t nrows = 0;
    size_t capacity;
    Snapshot *grown;
    StatusCode status;
    status = dom_copy_cells(dataset, &copy, &nrows);
    if (status != ST_OK) {
        return status;
    }
    if (dataset->nsnapshots == FMT_MAX_SNAPSHOTS) {
        free(dataset->snapshots[0].cells);
        memmove(dataset->snapshots, dataset->snapshots + 1,
                (dataset->nsnapshots - 1) * sizeof(Snapshot));
        dataset->nsnapshots--;
    }
    if (dataset->nsnapshots == dataset->snapcap) {
        capacity = dataset->snapcap == 0 ? 4 : dataset->snapcap * 2;
        grown = (Snapshot *)realloc(dataset->snapshots, capacity * sizeof(Snapshot));
        if (grown == NULL) {
            free(copy);
            return ST_MEMORY;
        }
        dataset->snapshots = grown;
        dataset->snapcap = capacity;
    }
    dataset->snapshots[dataset->nsnapshots].cells = copy;
    dataset->snapshots[dataset->nsnapshots].nrows = nrows;
    dataset->snapshots[dataset->nsnapshots].version = dataset->version;
    memset(dataset->snapshots[dataset->nsnapshots].operation, 0, 8);
    strncpy(dataset->snapshots[dataset->nsnapshots].operation, operation, 7);
    dataset->nsnapshots++;
    return ST_OK;
}

StatusCode jrn_rollback(Dataset *dataset, int64_t steps, int64_t *version) {
    size_t target;
    size_t index;
    Snapshot *snapshot;
    if (steps < 0 || steps > FMT_MAX_SNAPSHOTS) {
        return ST_BAD_ARG;
    }
    if ((size_t)steps > dataset->nsnapshots) {
        return ST_RANGE;
    }
    if (steps == 0) {
        *version = dataset->version;
        return ST_OK;
    }
    target = dataset->nsnapshots - (size_t)steps;
    snapshot = &dataset->snapshots[target];
    free(dataset->cells);
    dataset->cells = snapshot->cells;
    snapshot->cells = NULL;
    dataset->nrows = snapshot->nrows;
    dataset->rowcap = snapshot->nrows;
    dataset->version = snapshot->version;
    for (index = target + 1; index < dataset->nsnapshots; index++) {
        free(dataset->snapshots[index].cells);
    }
    dataset->nsnapshots = target;
    *version = dataset->version;
    return ST_OK;
}
