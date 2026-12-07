#include "common.h"

void jrn_clear(Journal *journal) {
    journal->length = 0;
}

void jrn_capture(Journal *journal, const char *operation, const TownState *state,
                 const Registry *registry) {
    if (journal->length >= TOWN_JOURNAL_LIMIT) {
        memmove(&journal->records[0], &journal->records[1],
                (size_t)(TOWN_JOURNAL_LIMIT - 1) * sizeof(Snapshot));
        journal->length = TOWN_JOURNAL_LIMIT - 1;
    }
    Snapshot *record = &journal->records[journal->length];
    snprintf(record->operation, sizeof(record->operation), "%s", operation);
    record->state = *state;
    record->count = registry->count;
    memcpy(record->buildings, registry->items,
           (size_t)registry->count * sizeof(Building));
    journal->length++;
}

bool jrn_undo(Journal *journal, i64 steps, Snapshot *snapshot) {
    if (steps <= 0 || steps > journal->length) {
        return false;
    }
    int index = journal->length - (int)steps;
    *snapshot = journal->records[index];
    journal->length = index;
    return true;
}
