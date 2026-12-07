#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, int turn, const char *action, const char *detail) {
    const size_t slot = journal->event_count % MAX_EVENTS;
    Event *event = &journal->events[slot];
    memset(event, 0, sizeof(*event));
    event->seq = (i64)journal->event_count + 1;
    event->turn = turn;
    snprintf(event->action, sizeof(event->action), "%s", action);
    snprintf(event->detail, sizeof(event->detail), "%s", detail);
    journal->event_count++;
}

void jrn_push(Journal *journal, const Snapshot *snap) {
    if (journal->history_count >= MAX_HISTORY) {
        return;
    }
    journal->history[journal->history_count] = *snap;
    journal->history_count++;
}

bool jrn_rewind(Journal *journal, int steps, Snapshot *out) {
    if (steps < 1 || (size_t)steps > journal->history_count) {
        return false;
    }
    const size_t index = journal->history_count - (size_t)steps;
    *out = journal->history[index];
    journal->history_count = index;
    return true;
}

int jrn_recent(const Journal *journal, Event *out, int limit) {
    size_t available = journal->event_count;
    if (available > MAX_EVENTS) {
        available = MAX_EVENTS;
    }
    int count = (int)available;
    if (limit < count) {
        count = limit;
    }
    if (count <= 0) {
        return 0;
    }
    const size_t start = (journal->event_count - (size_t)count) % MAX_EVENTS;
    for (int index = 0; index < count; index++) {
        out[index] = journal->events[(start + (size_t)index) % MAX_EVENTS];
    }
    return count;
}

i64 jrn_event_count(const Journal *journal) {
    return (i64)journal->event_count;
}
