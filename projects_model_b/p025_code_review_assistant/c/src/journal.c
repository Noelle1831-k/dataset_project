#include "common.h"

StatusCode jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    journal->capacity = 8;
    journal->snaps = (Registry **)calloc((size_t)journal->capacity, sizeof(Registry *));
    if (journal->snaps == NULL) return ST_FULL;
    Registry *empty = (Registry *)calloc(1, sizeof(Registry));
    if (empty == NULL) return ST_FULL;
    journal->snaps[0] = empty;
    journal->count = 1;
    journal->revision = 0;
    return ST_OK;
}

StatusCode jrn_commit(Journal *journal, const Registry *registry) {
    if (journal->revision >= 1000000) return ST_FULL;
    if (journal->count >= journal->capacity) {
        int next = journal->capacity * 2;
        Registry **grown = (Registry **)realloc(journal->snaps, (size_t)next * sizeof(Registry *));
        if (grown == NULL) return ST_FULL;
        journal->snaps = grown;
        journal->capacity = next;
    }
    Registry *copy = (Registry *)malloc(sizeof(Registry));
    if (copy == NULL) return ST_FULL;
    reg_copy(copy, registry);
    journal->snaps[journal->count++] = copy;
    journal->revision++;
    return ST_OK;
}

bool jrn_available(const Journal *journal, int64_t target) {
    return target >= 0 && target < journal->revision && target < journal->count;
}

StatusCode jrn_restore(Journal *journal, int64_t target, Registry *out) {
    if (!jrn_available(journal, target)) return ST_REVISION;
    reg_copy(out, journal->snaps[target]);
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; i++) free(journal->snaps[i]);
    free(journal->snaps);
    journal->snaps = NULL;
    journal->count = 0;
}
