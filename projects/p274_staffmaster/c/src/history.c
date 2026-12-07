#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_make_snapshot(const State *state, const char *label, Snapshot *snapshot) {
    snapshot->capacity = state->capacity;
    snapshot->budget = state->budget;
    snapshot->week = state->week;
    snprintf(snapshot->label, sizeof(snapshot->label), "%s", label);
    snapshot->count = state->count;
    memcpy(snapshot->employees, state->employees,
           (size_t)state->count * sizeof(Employee));
}

void history_push(History *history, const Snapshot *snapshot) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->snapshots[0], &history->snapshots[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Snapshot));
        history->count = MAX_HISTORY - 1;
    }
    history->snapshots[history->count] = *snapshot;
    history->count += 1;
}

bool history_restore(History *history, State *state, char *label, size_t label_size) {
    if (history->count == 0) {
        set_error("EMPTY");
        return false;
    }
    history->count -= 1;
    Snapshot snapshot = history->snapshots[history->count];
    state->capacity = snapshot.capacity;
    state->budget = snapshot.budget;
    state->week = snapshot.week;
    state->ready = true;
    state->count = snapshot.count;
    memcpy(state->employees, snapshot.employees,
           (size_t)snapshot.count * sizeof(Employee));
    snprintf(label, label_size, "%s", snapshot.label);
    return true;
}

void history_reset(History *history) {
    history->count = 0;
}
