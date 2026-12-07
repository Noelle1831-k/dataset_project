#include "common.h"

void jrn_init(Journal *journal) {
    journal->len = 0;
}

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->len >= MAX_HISTORY) return;
    reg_snapshot(registry, &journal->entries[journal->len]);
    journal->len++;
}

int jrn_rollback(Journal *journal, int64_t count, Snapshot *state) {
    if (count < 1 || (size_t)count > journal->len) return 0;
    const size_t keep = journal->len - (size_t)count;
    if (keep == 0) {
        state->count = 0;
    } else {
        *state = journal->entries[keep - 1];
    }
    journal->len = keep;
    return 1;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len;
}
