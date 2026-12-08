#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->len; ++index) {
        snap_free(&journal->entries[index]);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_record(Journal *journal, const Registry *registry) {
    Snapshot snapshot;
    reg_capture(registry, &snapshot);
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
        Snapshot *entries = (Snapshot *)realloc(journal->entries, next * sizeof(Snapshot));
        if (entries == NULL) {
            snap_free(&snapshot);
            return;
        }
        journal->entries = entries;
        journal->cap = next;
    }
    journal->entries[journal->len] = snapshot;
    journal->len += 1;
}

int jrn_undo(Journal *journal, int steps, Snapshot *restore) {
    if (steps <= 0 || journal->len == 0) {
        restore->items = NULL;
        restore->len = 0;
        return 0;
    }
    int applied = steps;
    if ((size_t)applied > journal->len) {
        applied = (int)journal->len;
    }
    Snapshot oldest = {NULL, 0};
    for (int index = 0; index < applied; ++index) {
        Snapshot current = journal->entries[journal->len - 1];
        journal->len -= 1;
        snap_free(&oldest);
        oldest = current;
    }
    *restore = oldest;
    return applied;
}

int jrn_depth(const Journal *journal) {
    return (int)journal->len;
}
