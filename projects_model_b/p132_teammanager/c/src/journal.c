#include "common.h"

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

bool jrn_record(Journal *journal, const char *label, const GameState *state) {
    if (journal->count >= TM_MAX_HISTORY) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    strncpy(entry->label, label, sizeof(entry->label) - 1);
    entry->label[sizeof(entry->label) - 1] = '\0';
    dom_clone_state(&entry->state, state);
    journal->count += 1;
    return true;
}

int jrn_length(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rewind(Journal *journal, int64_t steps, GameState *restored) {
    if (steps <= 0 || steps > journal->count) {
        return ST_NO_HISTORY;
    }
    const int target = journal->count - (int)steps;
    dom_clone_state(restored, &journal->entries[target].state);
    journal->count = target;
    return ST_OK;
}
