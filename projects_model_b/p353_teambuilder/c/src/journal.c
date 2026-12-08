#include "common.h"

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count >= TB_JOURNAL_CAP) {
        memmove(&journal->states[0], &journal->states[1],
                sizeof(Registry) * (size_t)(TB_JOURNAL_CAP - 1));
        journal->count = TB_JOURNAL_CAP - 1;
    }
    journal->states[journal->count] = *registry;
    journal->count += 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int restored = 0;
    while ((int64_t)restored < steps && journal->count > 0) {
        journal->count -= 1;
        *registry = journal->states[journal->count];
        restored += 1;
    }
    return restored;
}
