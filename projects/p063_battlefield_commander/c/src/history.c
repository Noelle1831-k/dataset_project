#include "app.h"

static void copy_units(GameState *state, const Unit *units, int count) {
    if (count > MAX_UNITS) {
        count = MAX_UNITS;
    }
    memcpy(state->units, units, sizeof(Unit) * (size_t)count);
    state->unit_count = count;
}

void push_snapshot(GameState *state) {
    if (state->history_count >= MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
            sizeof(Snapshot) * (size_t)(MAX_HISTORY - 1));
        state->history_count = MAX_HISTORY - 1;
    }
    Snapshot *snap = &state->history[state->history_count];
    snap->initialized = state->initialized;
    snap->gold = state->gold;
    snap->supply = state->supply;
    snap->morale = state->morale;
    snap->turn = state->turn;
    snap->battles = state->battles;
    snap->wins = state->wins;
    snap->losses = state->losses;
    memcpy(snap->units, state->units, sizeof(Unit) * (size_t)state->unit_count);
    snap->unit_count = state->unit_count;
    state->history_count += 1;
}

void undo_state(GameState *state, int count, char *out, size_t cap) {
    if (state->history_count == 0) {
        app_fail(out, "E_NOHISTORY");
        return;
    }
    int take = count;
    if (take > state->history_count) {
        take = state->history_count;
    }
    int index = state->history_count - take;
    Snapshot *target = &state->history[index];
    state->initialized = target->initialized;
    state->gold = target->gold;
    state->supply = target->supply;
    state->morale = target->morale;
    state->turn = target->turn;
    state->battles = target->battles;
    state->wins = target->wins;
    state->losses = target->losses;
    copy_units(state, target->units, target->unit_count);
    state->history_count = index;
    size_t used = 0;
    out[0] = '\0';
    append_str(out, cap, &used, "OK UNDO ");
    append_int(out, cap, &used, take);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->turn);
}
