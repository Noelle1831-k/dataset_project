#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const Registry *registry,
                const char *action, const char *target) {
    int slot;
    if (journal->count < HISTORY_CAP) {
        slot = (journal->head + journal->count) % HISTORY_CAP;
        journal->count++;
    } else {
        slot = journal->head;
        journal->head = (journal->head + 1) % HISTORY_CAP;
    }
    JournalEntry *entry = &journal->entries[slot];
    entry->state = *registry;
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    snprintf(entry->target, sizeof(entry->target), "%s", target);
}

bool jrn_undo(Journal *journal, Registry *registry, int64_t steps) {
    if (journal->count <= 0 || steps <= 0 || steps > journal->count) return false;
    int offset = journal->count - (int)steps;
    int slot = (journal->head + offset) % HISTORY_CAP;
    *registry = journal->entries[slot].state;
    journal->count = offset;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
