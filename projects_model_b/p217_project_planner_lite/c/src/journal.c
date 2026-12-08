#include "common.h"

bool jrn_init(Journal *journal) {
    journal->slots = (Snapshot *)malloc(sizeof(Snapshot) * MAX_JOURNAL);
    journal->start = 0;
    journal->count = 0;
    return journal->slots != NULL;
}

void jrn_free(Journal *journal) {
    free(journal->slots);
    journal->slots = NULL;
    journal->start = 0;
    journal->count = 0;
}

bool jrn_push(Journal *journal, const Registry *reg, int64_t tick) {
    if (journal->slots == NULL) {
        return false;
    }
    int pos;
    if (journal->count < MAX_JOURNAL) {
        pos = (journal->start + journal->count) % MAX_JOURNAL;
        journal->count++;
    } else {
        pos = journal->start;
        journal->start = (journal->start + 1) % MAX_JOURNAL;
    }
    Snapshot *slot = &journal->slots[pos];
    slot->tick = tick;
    memcpy(&slot->registry, reg, sizeof(Registry));
    return true;
}

bool jrn_rollback(Journal *journal, Registry *reg, int64_t want,
                  int64_t *restored, int64_t *tick) {
    int64_t done = 0;
    *tick = 0;
    if (journal->slots == NULL) {
        *restored = 0;
        return false;
    }
    while (done < want && journal->count > 0) {
        int pos = (journal->start + journal->count - 1) % MAX_JOURNAL;
        journal->count--;
        memcpy(reg, &journal->slots[pos].registry, sizeof(Registry));
        *tick = journal->slots[pos].tick;
        done++;
    }
    *restored = done;
    return done > 0;
}
