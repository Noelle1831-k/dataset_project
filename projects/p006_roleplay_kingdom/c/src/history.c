#include "app.h"

void capture_state(const State *state, Frame *frame) {
    frame->gold = state->gold;
    frame->food = state->food;
    frame->wood = state->wood;
    frame->stone = state->stone;
    frame->turn = state->turn;
    frame->army = state->army;
    frame->wins = state->wins;
    frame->territories = state->territories;
    frame->count = state->count;
    for (int index = 0; index < state->count; index += 1) {
        frame->rows[index] = state->items[index];
    }
}

void restore_state(State *state, const Frame *frame) {
    state->gold = frame->gold;
    state->food = frame->food;
    state->wood = frame->wood;
    state->stone = frame->stone;
    state->turn = frame->turn;
    state->army = frame->army;
    state->wins = frame->wins;
    state->territories = frame->territories;
    state->count = frame->count;
    for (int index = 0; index < frame->count; index += 1) {
        state->items[index] = frame->rows[index];
    }
}

void history_clear(History *history) {
    history->count = 0;
}

void history_push(History *history, const State *state) {
    if (history->count >= HISTORY_LIMIT) {
        for (int index = 1; index < HISTORY_LIMIT; index += 1) {
            history->frames[index - 1] = history->frames[index];
        }
        history->count = HISTORY_LIMIT - 1;
    }
    capture_state(state, &history->frames[history->count]);
    history->count += 1;
}

bool history_undo(History *history, State *state) {
    if (history->count == 0) {
        return false;
    }
    restore_state(state, &history->frames[history->count - 1]);
    history->count -= 1;
    return true;
}

int history_depth(const History *history) {
    return history->count;
}
