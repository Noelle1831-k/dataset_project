#include "app.h"

void undo_init(UndoLog *log) {
    log->records = (Record *)calloc(LOG_CAPACITY, sizeof(Record));
    log->count = 0;
    log->capacity = log->records == NULL ? 0 : LOG_CAPACITY;
}

void undo_free(UndoLog *log) {
    free(log->records);
    log->records = NULL;
    log->count = 0;
    log->capacity = 0;
}

void undo_push(UndoLog *log, const char *kind, const char *tid, long long prev_a, long long prev_b) {
    if (log->capacity <= 0) {
        return;
    }
    if (log->count >= log->capacity) {
        memmove(&log->records[0], &log->records[1], sizeof(Record) * (size_t)(log->capacity - 1));
        log->count = log->capacity - 1;
    }
    Record *record = &log->records[log->count];
    memset(record, 0, sizeof(Record));
    memcpy(record->kind, kind, strlen(kind) + 1);
    memcpy(record->tid, tid, strlen(tid) + 1);
    record->prev_a = prev_a;
    record->prev_b = prev_b;
    log->count += 1;
}

void undo_apply(UndoLog *log, Store *store) {
    if (log->count == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    Record record = log->records[log->count - 1];
    log->count -= 1;
    Track *track = store_raw(store, record.tid);
    if (track == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (strcmp(record.kind, "load") == 0) {
        track->cue_count = 0;
        track->state = DROPPED;
    } else if (strcmp(record.kind, "cue") == 0) {
        if (track->cue_count == 0) {
            printf("ERR EMPTY\n");
            return;
        }
        track->cue_count -= 1;
    } else if (strcmp(record.kind, "shift") == 0) {
        track->offset = record.prev_a;
    } else if (strcmp(record.kind, "drift") == 0) {
        track->bp = (int)record.prev_b;
    } else if (strcmp(record.kind, "drop") == 0) {
        track->state = ACTIVE;
    } else {
        printf("ERR ARGS\n");
        return;
    }
    printf("OK %d\n", log->count);
}
