#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

bool jrn_push(Journal *journal, const char *photo_id, const Snapshot *snapshot, Status *status) {
    if (journal->count >= MAX_HISTORY) {
        st_set(status, ST_EMPTY, "EMPTY");
        return false;
    }
    HistoryRecord *record = &journal->records[journal->count];
    memset(record, 0, sizeof(*record));
    snprintf(record->photo_id, sizeof(record->photo_id), "%s", photo_id);
    record->snapshot = *snapshot;
    record->active = true;
    journal->count += 1;
    journal->pushes += 1;
    return true;
}

bool jrn_pop(Journal *journal, const char *photo_id, Snapshot *out) {
    for (int index = journal->count - 1; index >= 0; --index) {
        HistoryRecord *record = &journal->records[index];
        if (record->active && strcmp(record->photo_id, photo_id) == 0) {
            *out = record->snapshot;
            record->active = false;
            journal->pops += 1;
            return true;
        }
    }
    return false;
}

int64_t jrn_depth(const Journal *journal, const char *photo_id) {
    int64_t total = 0;
    for (int index = 0; index < journal->count; ++index) {
        if (journal->records[index].active &&
            strcmp(journal->records[index].photo_id, photo_id) == 0) {
            total += 1;
        }
    }
    return total;
}

int64_t jrn_total_depth(const Journal *journal) {
    int64_t total = 0;
    for (int index = 0; index < journal->count; ++index) {
        if (journal->records[index].active) {
            total += 1;
        }
    }
    return total;
}

bool jrn_has_history(const Journal *journal, const char *photo_id) {
    return jrn_depth(journal, photo_id) > 0;
}
