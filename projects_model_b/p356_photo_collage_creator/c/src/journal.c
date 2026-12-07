#include "common.h"

static ErrorCode jrn_reserve_history(Canvas *canvas) {
    if (canvas->history_count < canvas->history_capacity) {
        return EC_NONE;
    }
    int capacity = canvas->history_capacity > 0 ? canvas->history_capacity * 2 : 4;
    Snapshot *grown = (Snapshot *)realloc(canvas->history,
                                          (size_t)capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return EC_STATE;
    }
    canvas->history = grown;
    canvas->history_capacity = capacity;
    return EC_NONE;
}

ErrorCode jrn_record(Canvas *canvas) {
    ErrorCode status = jrn_reserve_history(canvas);
    if (status != EC_NONE) {
        return status;
    }
    Snapshot snapshot;
    snapshot.count = canvas->count;
    snapshot.items = NULL;
    if (snapshot.count > 0) {
        snapshot.items = (Placement *)malloc((size_t)snapshot.count * sizeof(Placement));
        if (snapshot.items == NULL) {
            return EC_STATE;
        }
        memcpy(snapshot.items, canvas->placements,
               (size_t)snapshot.count * sizeof(Placement));
    }
    canvas->history[canvas->history_count] = snapshot;
    canvas->history_count++;
    return EC_NONE;
}

ErrorCode jrn_rollback(Canvas *canvas, int steps, int *count) {
    if (steps == 0) {
        return EC_ARG;
    }
    if (steps < 0 || steps > canvas->history_count) {
        return EC_STATE;
    }
    int chosen_index = canvas->history_count - steps;
    Snapshot *chosen = &canvas->history[chosen_index];
    for (int index = 0; index < chosen->count; index++) {
        canvas->placements[index] = chosen->items[index];
    }
    canvas->count = chosen->count;
    for (int index = chosen_index; index < canvas->history_count; index++) {
        free(canvas->history[index].items);
        canvas->history[index].items = NULL;
        canvas->history[index].count = 0;
    }
    canvas->history_count = chosen_index;
    *count = canvas->count;
    return EC_NONE;
}
