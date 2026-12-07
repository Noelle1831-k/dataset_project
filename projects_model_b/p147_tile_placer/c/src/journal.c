#include "common.h"

bool jrn_init(JournalLog *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
    return true;
}

void jrn_destroy(JournalLog *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(JournalLog *journal, const Registry *reg, const char *action,
                const char *detail) {
    JournalEntry *entry;
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->entries, (size_t)next * sizeof(JournalEntry));
        if (grown == NULL) {
            return false;
        }
        journal->entries = grown;
        journal->capacity = next;
    }
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    snprintf(entry->detail, sizeof(entry->detail), "%s", detail);
    reg_snapshot(reg, &entry->before);
    ++journal->count;
    return true;
}

int jrn_count(const JournalLog *journal) {
    return journal->count;
}

const char *jrn_rollback(JournalLog *journal, Registry *reg, int64_t steps,
                         int64_t *done) {
    int64_t remaining = steps;
    if (steps < 0 || steps > journal->count) {
        return "RANGE";
    }
    while (remaining > 0) {
        --journal->count;
        reg_restore(reg, &journal->entries[journal->count].before);
        --remaining;
    }
    ++reg->rollbacks;
    *done = steps;
    return NULL;
}

void jrn_clear(JournalLog *journal) {
    journal->count = 0;
}

const char *jrn_last_action(const JournalLog *journal) {
    if (journal->count == 0) {
        return "NONE";
    }
    return journal->entries[journal->count - 1].action;
}
