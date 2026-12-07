#include "common.h"

void jrn_clear(JournalLog *journal) {
    journal->count = 0;
}

void jrn_record(JournalLog *journal, const CityState *snapshot,
                const char *label) {
    if (journal->count >= CITY_MAX_SNAPSHOTS) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(CITY_MAX_SNAPSHOTS - 1) * sizeof(Snapshot));
        journal->count = CITY_MAX_SNAPSHOTS - 1;
    }
    Snapshot *entry = &journal->entries[journal->count];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    entry->state = *snapshot;
    journal->count += 1;
}

int jrn_count(const JournalLog *journal) {
    return journal->count;
}

bool jrn_can_rollback(const JournalLog *journal, int amount) {
    return amount >= 1 && amount <= journal->count;
}

bool jrn_pop(JournalLog *journal, CityState *output) {
    if (journal->count <= 0) return false;
    journal->count -= 1;
    *output = journal->entries[journal->count].state;
    return true;
}
