// Undo stack storing inverse actions for every state transition.

#include "app.h"

void history_init(History *hist) {
    hist->len = 0;
    hist->undo_count = 0;
}

bool history_can_undo(const History *hist) {
    return hist->len > 0;
}

void history_record_add(History *hist, int tid) {
    if (hist->len >= MAX_RECORDS) {
        return;
    }
    Record *record = &hist->records[hist->len];
    record->op = 0;
    record->tid = tid;
    record->task.tid = tid;
    hist->len += 1;
}

void history_record_restore(History *hist, const Task *task) {
    if (hist->len >= MAX_RECORDS) {
        return;
    }
    Record *record = &hist->records[hist->len];
    record->op = 1;
    record->tid = task->tid;
    record->task = *task;
    hist->len += 1;
}

bool history_undo(History *hist, Store *st) {
    if (hist->len == 0) {
        return false;
    }
    hist->len -= 1;
    Record record = hist->records[hist->len];
    if (record.op == 0) {
        store_remove(st, record.tid, NULL);
    } else {
        store_insert(st, &record.task);
    }
    hist->undo_count += 1;
    return true;
}
