#include "common.h"

Journal *jrn_create(int capacity) {
    Journal *journal;
    if (capacity < 1) {
        capacity = 1;
    }
    journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) {
        return NULL;
    }
    journal->frames = (RegSnapshot *)calloc((size_t)capacity, sizeof(RegSnapshot));
    if (journal->frames == NULL) {
        free(journal);
        return NULL;
    }
    journal->capacity = capacity;
    journal->count = 0;
    journal->start = 0;
    return journal;
}

void jrn_destroy(Journal *journal) {
    if (journal == NULL) {
        return;
    }
    free(journal->frames);
    free(journal);
}

bool jrn_record(Journal *journal, const RegSnapshot *snapshot) {
    int index;
    if (journal == NULL || journal->frames == NULL) {
        return false;
    }
    if (journal->count < journal->capacity) {
        index = (journal->start + journal->count) % journal->capacity;
        journal->count += 1;
    } else {
        index = journal->start;
        journal->start = (journal->start + 1) % journal->capacity;
    }
    journal->frames[index] = *snapshot;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal == NULL ? 0 : journal->count;
}

int64_t jrn_undo(Journal *journal, Registry *registry, int64_t limit) {
    int64_t applied = 0;
    while (applied < limit && journal != NULL && journal->count > 0) {
        int index = (journal->start + journal->count - 1) % journal->capacity;
        reg_restore(registry, &journal->frames[index]);
        journal->count -= 1;
        applied += 1;
    }
    return applied;
}
