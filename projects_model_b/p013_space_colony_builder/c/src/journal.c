#include "common.h"

void jrn_init(Journal *journal) {
    journal->n = 0;
}

void jrn_record(Journal *journal, const Colony *colony) {
    if (journal->n < SNAP_CAP) {
        Snapshot *slot = &journal->snaps[journal->n];
        snprintf(slot->id, ID_CAP, "%s", colony->id);
        slot->colony = *colony;
        journal->n++;
        return;
    }
    memmove(&journal->snaps[0], &journal->snaps[1],
            sizeof(Snapshot) * (size_t)(SNAP_CAP - 1));
    Snapshot *last = &journal->snaps[SNAP_CAP - 1];
    snprintf(last->id, ID_CAP, "%s", colony->id);
    last->colony = *colony;
}

bool jrn_undo(Journal *journal, Registry *reg, const char *id, Colony *restored) {
    for (int i = journal->n - 1; i >= 0; i--) {
        if (strcmp(journal->snaps[i].id, id) != 0) {
            continue;
        }
        *restored = journal->snaps[i].colony;
        for (int j = i; j < journal->n - 1; j++) {
            journal->snaps[j] = journal->snaps[j + 1];
        }
        journal->n--;
        reg_replace(reg, restored);
        return true;
    }
    return false;
}

int jrn_depth(const Journal *journal) {
    return journal->n;
}
