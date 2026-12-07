#include "common.h"

void jrn_init(Journal *journal, int limit) {
    journal->length = 0;
    journal->limit = limit > 0 ? limit : 0;
    journal->frames = NULL;
    if (journal->limit > 0) {
        journal->frames = (Frame *)malloc(sizeof(Frame) * (size_t)journal->limit);
        if (journal->frames == NULL) journal->limit = 0;
    }
}

void jrn_free(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->length = 0;
    journal->limit = 0;
}

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->frames == NULL || journal->limit <= 0) return;
    if (journal->length >= journal->limit) {
        memmove(journal->frames, journal->frames + 1, sizeof(Frame) * (size_t)(journal->limit - 1));
        journal->length = journal->limit - 1;
    }
    reg_snapshot(registry, &journal->frames[journal->length]);
    journal->length += 1;
}

int jrn_rollback(Journal *journal, Registry *registry, int64_t requested, int64_t *depth) {
    if (requested <= 0 || journal->length == 0) {
        *depth = journal->length;
        return 0;
    }
    int applied = requested > journal->length ? journal->length : (int)requested;
    int keep = journal->length - applied;
    reg_restore(registry, &journal->frames[keep]);
    journal->length = keep;
    *depth = keep;
    return applied;
}
