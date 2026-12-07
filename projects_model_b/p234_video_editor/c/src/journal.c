#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->snapshots = calloc(MAX_HISTORY, sizeof(Registry));
    journal->count = 0;
    if (journal->snapshots == NULL) {
        return ST_FULL;
    }
    reg_init(&journal->snapshots[0]);
    journal->count = 1;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->count = 0;
}

bool jrn_can_record(const Journal *journal) {
    return journal->count < MAX_HISTORY;
}

StatusCode jrn_record(Journal *journal, const Registry *registry) {
    if (!jrn_can_record(journal)) {
        return ST_FULL;
    }
    memcpy(&journal->snapshots[journal->count], registry, sizeof(Registry));
    journal->count++;
    return ST_OK;
}

StatusCode jrn_restore(Journal *journal, int64_t target, Registry *out) {
    if (target < 0 || target >= (int64_t)journal->count) {
        return ST_RANGE;
    }
    memcpy(out, &journal->snapshots[target], sizeof(Registry));
    journal->count = (int)(target + 1);
    return ST_OK;
}
