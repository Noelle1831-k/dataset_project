#include "common.h"

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

void jrn_log(Journal *journal, JournalKind kind, const Player *before, const Player *after) {
    if (journal->count >= MAX_RECORDS) {
        memmove(&journal->items[0], &journal->items[1],
                (size_t)(MAX_RECORDS - 1) * sizeof(JournalRecord));
        journal->count = MAX_RECORDS - 1;
    }
    JournalRecord *record = &journal->items[journal->count];
    memset(record, 0, sizeof(*record));
    record->kind = (int)kind;
    record->has_before = before != NULL;
    record->has_after = after != NULL;
    if (before != NULL) record->before = *before;
    if (after != NULL) record->after = *after;
    journal->count++;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int restored = 0;
    while (restored < steps && journal->count > 0) {
        JournalRecord record = journal->items[journal->count - 1];
        journal->count--;
        if (record.kind == (int)JRN_REGISTER) {
            reg_remove(registry, record.after.id);
        } else {
            reg_put(registry, &record.before);
        }
        restored++;
    }
    return restored;
}
