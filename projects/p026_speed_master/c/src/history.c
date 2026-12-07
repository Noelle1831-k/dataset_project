#include "app.h"

void record_action(UndoStack *stack, const Action *action) {
    if (stack->count >= MAX_ACTIONS) {
        for (int i = 1; i < stack->count; i += 1) {
            stack->actions[i - 1] = stack->actions[i];
        }
        stack->count -= 1;
    }
    stack->actions[stack->count] = *action;
    stack->count += 1;
}

static void rewind_lap(Store *store, const Action *action, Reply *reply) {
    Lap lap;
    int popped = pop_lap(store, &lap);
    Car *car = find_car(store, action->cid);
    if (!popped || car == NULL) {
        reply_line(reply, "ERR EMPTY_HISTORY");
        return;
    }
    if (car->laps > 0) {
        car->laps -= 1;
    }
    if (lap.boosted) {
        car->boosts += 1;
    }
    car->best_ms = action->prev_best;
    reply_format(reply, "UNDO RUN %s %s", action->cid, action->tid);
}

void rewind_stack(Store *store, UndoStack *stack, Reply *reply) {
    reply->count = 0;
    if (stack->count == 0) {
        reply_line(reply, "ERR EMPTY_HISTORY");
        return;
    }
    Action action = stack->actions[stack->count - 1];
    stack->count -= 1;
    if (strcmp(action.kind, "CAR") == 0) {
        drop_car(store, action.cid);
        reply_format(reply, "UNDO CAR %s", action.cid);
        return;
    }
    if (strcmp(action.kind, "TRACK") == 0) {
        drop_track(store, action.tid);
        reply_format(reply, "UNDO TRACK %s", action.tid);
        return;
    }
    rewind_lap(store, &action, reply);
}
