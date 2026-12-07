#include "common.h"

void jrn_record(Journal *journal, const Entry *prior, int existed) {
    if (journal->count >= JOURNAL_CAP) {
        return;
    }
    Change *change = &journal->changes[journal->count];
    change->existed = existed;
    change->prior = *prior;
    journal->count += 1;
}

int jrn_replay(Registry *registry, Journal *journal, int64_t steps) {
    int restored = 0;
    while (restored < steps && journal->count > 0) {
        Change *change = &journal->changes[journal->count - 1];
        if (change->existed) {
            reg_put(registry, &change->prior);
        } else {
            reg_remove(registry, change->prior.path);
        }
        journal->count -= 1;
        restored += 1;
    }
    return restored;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
