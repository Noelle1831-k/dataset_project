#include "app.h"

static bool history_reserve(UndoLog *log) {
    if (log->count < log->capacity) {
        return true;
    }
    int next = log->capacity == 0 ? 8 : log->capacity * 2;
    if (next > HISTORY_LIMIT) {
        next = HISTORY_LIMIT;
    }
    HistoryFrame *grown = realloc(log->frames, sizeof(HistoryFrame) * (size_t)next);
    if (grown == NULL) {
        return false;
    }
    log->frames = grown;
    log->capacity = next;
    return true;
}

void history_push(UndoLog *log, const Snapshot *snap, const char *verb) {
    if (log->count >= HISTORY_LIMIT) {
        memmove(&log->frames[0], &log->frames[1],
                sizeof(HistoryFrame) * (size_t)(HISTORY_LIMIT - 1));
        log->count = HISTORY_LIMIT - 1;
    }
    if (!history_reserve(log)) {
        return;
    }
    HistoryFrame *frame = &log->frames[log->count];
    frame->snapshot = *snap;
    snprintf(frame->verb, VERB_LEN, "%s", verb);
    log->count += 1;
}

bool history_pop(UndoLog *log, Snapshot *snap, char *verb) {
    if (log->count == 0) {
        return false;
    }
    HistoryFrame *frame = &log->frames[log->count - 1];
    *snap = frame->snapshot;
    snprintf(verb, VERB_LEN, "%s", frame->verb);
    log->count -= 1;
    return true;
}

int history_depth(const UndoLog *log) {
    return log->count;
}

void history_clear(UndoLog *log) {
    log->count = 0;
}

void history_free(UndoLog *log) {
    free(log->frames);
    log->frames = NULL;
    log->count = 0;
    log->capacity = 0;
}
