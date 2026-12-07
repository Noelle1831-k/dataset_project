#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const char *action, const char *ticket_id,
                const Ticket *before) {
    JournalEntry *entry;
    if (journal->count >= JOURNAL_CAP) {
        return;
    }
    entry = &journal->items[journal->count++];
    memset(entry, 0, sizeof(JournalEntry));
    strncpy(entry->action, action, sizeof(entry->action) - 1);
    strncpy(entry->ticket_id, ticket_id, sizeof(entry->ticket_id) - 1);
    if (before != NULL) {
        entry->has_before = true;
        entry->before = *before;
    }
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_can_rewind(const Journal *journal, int64_t steps) {
    return steps > 0 && (size_t)steps <= journal->count;
}

bool jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count == 0) {
        return false;
    }
    journal->count -= 1;
    *out = journal->items[journal->count];
    return true;
}

const char *jrn_last_action(const Journal *journal) {
    if (journal->count == 0) {
        return "NONE";
    }
    return journal->items[journal->count - 1].action;
}
