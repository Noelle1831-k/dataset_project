#include "common.h"

void jrn_init(Journal *journal) {
    journal->head = 0;
    journal->count = 0;
}

static void push_record(Journal *journal, const UndoRecord *record) {
    size_t index;
    if (journal->count >= JOURNAL_MAX) {
        journal->head = (journal->head + 1) % JOURNAL_MAX;
        journal->count -= 1;
    }
    index = (journal->head + journal->count) % JOURNAL_MAX;
    journal->items[index] = *record;
    journal->count += 1;
}

void jrn_record_absent(Journal *journal, const char *tid) {
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    snprintf(record.tid, sizeof(record.tid), "%s", tid);
    record.existed = false;
    push_record(journal, &record);
}

void jrn_record_before(Journal *journal, const Trip *trip) {
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    snprintf(record.tid, sizeof(record.tid), "%s", trip->tid);
    record.existed = true;
    record.trip = *trip;
    push_record(journal, &record);
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int64_t restored = 0;
    while (journal->count > 0 && restored < steps) {
        size_t index = (journal->head + journal->count - 1) % JOURNAL_MAX;
        UndoRecord record = journal->items[index];
        journal->count -= 1;
        if (record.existed) {
            reg_put(registry, &record.trip);
        } else {
            reg_remove(registry, record.tid);
        }
        restored += 1;
    }
    return restored;
}
