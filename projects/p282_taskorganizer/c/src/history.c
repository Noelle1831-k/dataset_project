#include "app.h"

void push_record(Journal *journal, const char *id, bool existed, const Task *old) {
    if (journal->count >= MAX_RECORDS) {
        int shift = 0;
        while (shift + 1 < journal->count) {
            journal->records[shift] = journal->records[shift + 1];
            shift += 1;
        }
        journal->count -= 1;
    }
    Record *record = &journal->records[journal->count];
    memset(record, 0, sizeof(Record));
    snprintf(record->id, sizeof(record->id), "%s", id);
    record->existed = existed;
    if (old != NULL) {
        record->old = *old;
    }
    journal->count += 1;
}

bool undo_last(Store *store, Journal *journal, char *out_id, int cap) {
    if (journal->count == 0) {
        return false;
    }
    journal->count -= 1;
    Record record = journal->records[journal->count];
    snprintf(out_id, (size_t)cap, "%s", record.id);
    if (!record.existed) {
        remove_task(store, record.id);
        return true;
    }
    if (record.old.id[0] == '\0') {
        return false;
    }
    if (find_task(store, record.id) == NULL) {
        if (!insert_task(store, &record.old)) {
            return false;
        }
    } else {
        replace_task(store, record.id, &record.old);
    }
    return true;
}
