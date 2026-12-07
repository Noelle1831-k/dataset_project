#include "common.h"

#include <string.h>

void jrn_init(Journal *journal) {
    journal->start = 0;
    journal->count = 0;
}

void jrn_record(Journal *journal, const char *id, const Snapshot *before) {
    size_t slot = 0;
    if (journal->count < JOURNAL_CAPACITY) {
        slot = (journal->start + journal->count) % JOURNAL_CAPACITY;
        journal->count += 1;
    } else {
        slot = journal->start;
        journal->start = (journal->start + 1) % JOURNAL_CAPACITY;
    }
    memset(&journal->entries[slot], 0, sizeof(journal->entries[slot]));
    memcpy(journal->entries[slot].id, id, strlen(id) + 1);
    journal->entries[slot].before = *before;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

size_t jrn_rollback(Registry *reg, Journal *journal, size_t steps) {
    size_t applied = 0;
    while (applied < steps && journal->count > 0) {
        const size_t slot =
            (journal->start + journal->count - 1) % JOURNAL_CAPACITY;
        journal->count -= 1;
        reg_restore(reg, journal->entries[slot].id,
                    &journal->entries[slot].before);
        applied += 1;
    }
    return applied;
}

void jrn_clear(Journal *journal) {
    journal->start = 0;
    journal->count = 0;
}
