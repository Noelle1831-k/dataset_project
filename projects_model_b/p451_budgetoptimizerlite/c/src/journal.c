#include "common.h"

bool jrn_init(JournalLog *journal, size_t capacity) {
    journal->frames = (Snapshot *)malloc(capacity * sizeof(Snapshot));
    if (journal->frames == NULL) {
        journal->capacity = 0;
        journal->count = 0;
        journal->start = 0;
        return false;
    }
    journal->capacity = capacity;
    journal->count = 0;
    journal->start = 0;
    return true;
}

void jrn_free(JournalLog *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->capacity = 0;
    journal->count = 0;
    journal->start = 0;
}

void jrn_record(JournalLog *journal, const Registry *reg, int64_t alerts) {
    size_t slot;
    if (journal->capacity == 0) {
        return;
    }
    if (journal->count == journal->capacity) {
        journal->start = (journal->start + 1) % journal->capacity;
        journal->count -= 1;
    }
    slot = (journal->start + journal->count) % journal->capacity;
    dom_snapshot(reg, alerts, &journal->frames[slot]);
    journal->count += 1;
}

size_t jrn_depth(const JournalLog *journal) {
    return journal->count;
}

void jrn_reset(JournalLog *journal) {
    journal->count = 0;
    journal->start = 0;
}

bool jrn_rollback(JournalLog *journal, int64_t steps, const Snapshot **out) {
    size_t target;
    if (steps < 1 || (size_t)steps > journal->count || journal->capacity == 0) {
        return false;
    }
    target = journal->count - (size_t)steps;
    *out = &journal->frames[(journal->start + target) % journal->capacity];
    journal->count = target;
    return true;
}
