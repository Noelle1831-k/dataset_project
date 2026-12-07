#include "app.h"

static void snapshot_copy(Store *store, Snapshot *frame) {
    frame->exercise_count = store->exercise_count;
    frame->prescription_count = store->prescription_count;
    if (store->exercise_count > 0) {
        memcpy(frame->exercises, store->exercises,
               sizeof(Exercise) * (size_t)store->exercise_count);
    }
    if (store->prescription_count > 0) {
        memcpy(frame->prescriptions, store->prescriptions,
               sizeof(Prescription) * (size_t)store->prescription_count);
    }
}

void history_capture(Store *store, const char *action) {
    int slot = 0;
    Snapshot *frame = NULL;
    if (store->history_count == MAX_HISTORY) {
        store->history_start = (store->history_start + 1) % MAX_HISTORY;
        store->history_count--;
    }
    slot = (store->history_start + store->history_count) % MAX_HISTORY;
    frame = &store->history[slot];
    memset(frame, 0, sizeof(Snapshot));
    strncpy(frame->action, action, ACTION_SIZE - 1);
    snapshot_copy(store, frame);
    store->history_count++;
}

int history_undo(Store *store, char action[ACTION_SIZE]) {
    int slot = 0;
    Snapshot *frame = NULL;
    if (store->history_count == 0) {
        return 0;
    }
    store->history_count--;
    slot = (store->history_start + store->history_count) % MAX_HISTORY;
    frame = &store->history[slot];
    store->exercise_count = frame->exercise_count;
    store->prescription_count = frame->prescription_count;
    if (frame->exercise_count > 0) {
        memcpy(store->exercises, frame->exercises,
               sizeof(Exercise) * (size_t)frame->exercise_count);
    }
    if (frame->prescription_count > 0) {
        memcpy(store->prescriptions, frame->prescriptions,
               sizeof(Prescription) * (size_t)frame->prescription_count);
    }
    strncpy(action, frame->action, ACTION_SIZE - 1);
    action[ACTION_SIZE - 1] = '\0';
    return 1;
}
