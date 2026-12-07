#include "common.h"

int jrn_record(Journal *journal, const Registry *registry) {
    Piece *copy = NULL;
    if (journal->depth >= MAX_HISTORY) return 0;
    if (registry->count > 0) {
        copy = (Piece *)malloc(sizeof(Piece) * (size_t)registry->count);
        if (copy == NULL) return 0;
        memcpy(copy, registry->pieces, sizeof(Piece) * (size_t)registry->count);
    }
    journal->snaps[journal->depth].items = copy;
    journal->snaps[journal->depth].count = registry->count;
    journal->depth++;
    return 1;
}

int jrn_can_rollback(const Journal *journal, int count) {
    return count >= 1 && count <= journal->depth;
}

int jrn_rollback(Journal *journal, Registry *registry, int count) {
    int i, keep = journal->depth - count;
    Snapshot chosen = journal->snaps[keep];
    registry->count = chosen.count;
    if (chosen.count > 0) memcpy(registry->pieces, chosen.items, sizeof(Piece) * (size_t)chosen.count);
    for (i = keep; i < journal->depth; ++i) free(journal->snaps[i].items);
    journal->depth = keep;
    return journal->depth;
}
