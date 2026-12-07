#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = (Registry *)calloc(MAX_SNAPSHOTS, sizeof(Registry));
    journal->head = 0;
    journal->depth = 0;
    journal->limit = MAX_SNAPSHOTS;
    if (journal->frames == NULL) {
        journal->limit = 0;
    }
}

void jrn_free(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->depth = 0;
    journal->limit = 0;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (journal->frames == NULL || journal->limit == 0) {
        return false;
    }
    size_t slot;
    if (journal->depth < journal->limit) {
        slot = (journal->head + journal->depth) % journal->limit;
        journal->depth++;
    } else {
        slot = journal->head;
        journal->head = (journal->head + 1) % journal->limit;
    }
    journal->frames[slot] = *registry;
    return true;
}

bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                  int64_t *actual, int64_t *remaining) {
    if (journal->frames == NULL || journal->depth == 0) {
        *actual = 0;
        *remaining = 0;
        return false;
    }
    size_t available = journal->depth;
    int64_t take = steps < (int64_t)available ? steps : (int64_t)available;
    size_t target = (journal->head + available - (size_t)take) % journal->limit;
    *registry = journal->frames[target];
    journal->depth = available - (size_t)take;
    *actual = take;
    *remaining = (int64_t)journal->depth;
    return true;
}
