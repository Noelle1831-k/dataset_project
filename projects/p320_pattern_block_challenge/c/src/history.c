#include "app.h"

void record_action(AppState *state, int kind, const Piece *before) {
    if (state->history_count >= MAX_HISTORY) {
        return;
    }
    Action *action = &state->history[state->history_count];
    action->kind = kind;
    action->before = *before;
    state->history_count++;
}

static void remove_at(AppState *state, int index) {
    for (int i = index; i + 1 < state->piece_count; i++) {
        state->pieces[i] = state->pieces[i + 1];
    }
    state->piece_count--;
}

bool undo_one(AppState *state) {
    if (state->history_count == 0) {
        return false;
    }
    state->history_count--;
    Action action = state->history[state->history_count];
    if (action.kind == ACTION_ADD) {
        int index = find_index(state, action.before.id);
        if (index < 0) {
            return false;
        }
        clear_piece(state, &state->pieces[index]);
        remove_at(state, index);
        return true;
    }
    if (action.kind == ACTION_PLACE) {
        Piece *piece = find_piece(state, action.before.id);
        if (piece == NULL) {
            return false;
        }
        clear_piece(state, piece);
        piece->x = action.before.x;
        piece->y = action.before.y;
        piece->rot = action.before.rot;
        piece->placed = action.before.placed;
        if (piece->placed) {
            mark_piece(state, piece);
        }
        return true;
    }
    if (action.kind == ACTION_REMOVE) {
        if (state->piece_count >= MAX_PIECES) {
            return false;
        }
        state->pieces[state->piece_count] = action.before;
        state->piece_count++;
        Piece *restored = &state->pieces[state->piece_count - 1];
        if (restored->placed) {
            mark_piece(state, restored);
        }
        return true;
    }
    return false;
}

int undo_many(AppState *state, int count) {
    int done = 0;
    int target = count;
    if (target > state->history_count) {
        target = state->history_count;
    }
    while (done < target) {
        if (!undo_one(state)) {
            break;
        }
        done++;
    }
    return done;
}
