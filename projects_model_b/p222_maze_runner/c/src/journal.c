#include "common.h"

void jrn_clear(JournalLog *log) {
    log->count = 0;
}

int jrn_size(const JournalLog *log) {
    return log->count;
}

void jrn_record_move(JournalLog *log, int row, int col, int64_t steps,
                     bool finished) {
    if (log->count >= MAX_EVENTS) {
        return;
    }
    log->events[log->count].kind = EVENT_MOVE;
    log->events[log->count].row = row;
    log->events[log->count].col = col;
    log->events[log->count].steps = steps;
    log->events[log->count].stars = 0;
    log->events[log->count].finished = finished;
    log->events[log->count].distance = 0;
    log->count += 1;
}

void jrn_record_collect(JournalLog *log, int row, int col, int64_t stars,
                        int64_t distance) {
    if (log->count >= MAX_EVENTS) {
        return;
    }
    log->events[log->count].kind = EVENT_COLLECT;
    log->events[log->count].row = row;
    log->events[log->count].col = col;
    log->events[log->count].steps = 0;
    log->events[log->count].stars = stars;
    log->events[log->count].finished = false;
    log->events[log->count].distance = distance;
    log->count += 1;
}

bool jrn_pop_last(JournalLog *log, Event *out) {
    if (log->count <= 0) {
        return false;
    }
    log->count -= 1;
    *out = log->events[log->count];
    return true;
}
