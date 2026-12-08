#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof *journal);
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; i++) {
        free(journal->slots[i].units);
        journal->slots[i].units = NULL;
    }
    journal->count = 0;
}

int jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count >= WF_HISTORY_LIMIT) {
        free(journal->slots[0].units);
        memmove(&journal->slots[0], &journal->slots[1],
                (size_t)(WF_HISTORY_LIMIT - 1) * sizeof(Snapshot));
        journal->count--;
    }
    Snapshot *slot = &journal->slots[journal->count];
    if (!reg_record_snapshot(reg, slot)) {
        return 0;
    }
    journal->count++;
    return 1;
}

bool jrn_rollback(Journal *journal, Registry *reg) {
    if (journal->count == 0) {
        return false;
    }
    journal->count--;
    Snapshot *snap = &journal->slots[journal->count];
    reg_restore(reg, snap);
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
