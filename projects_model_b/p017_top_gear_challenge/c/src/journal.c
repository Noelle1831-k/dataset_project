#include "common.h"

void jrn_init(Journal *journal) {
    journal->size = 0;
}

void jrn_clear(Journal *journal) {
    journal->size = 0;
}

void jrn_push(Journal *journal, const Snapshot *snap) {
    if (journal->size >= MAX_JOURNAL) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(Snapshot) * (MAX_JOURNAL - 1));
        journal->size = MAX_JOURNAL - 1;
    }
    journal->entries[journal->size] = *snap;
    journal->size += 1;
}

int jrn_size(const Journal *journal) {
    return journal->size;
}

bool jrn_take_back(Journal *journal, int64_t count, Snapshot *out, int cap,
                   int *out_count) {
    int n;
    int i;
    if (count < 0 || count > journal->size || count > cap) {
        return false;
    }
    n = (int)count;
    for (i = 0; i < n; i += 1) {
        out[i] = journal->entries[journal->size - 1 - i];
    }
    journal->size -= n;
    *out_count = n;
    return true;
}
