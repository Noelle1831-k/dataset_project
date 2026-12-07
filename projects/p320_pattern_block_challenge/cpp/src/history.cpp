#include "app.hpp"

using namespace std;

void record_action(AppState &state, int kind, const Piece &before) {
    Action action;
    action.kind = kind;
    action.before = before;
    state.history.push_back(action);
}

bool undo_one(AppState &state) {
    if (state.history.empty()) {
        return false;
    }
    Action action = state.history.back();
    state.history.pop_back();
    if (action.kind == ACTION_ADD) {
        int index = find_index(state, action.before.id);
        if (index < 0) {
            return false;
        }
        Piece piece = state.pieces[static_cast<size_t>(index)];
        clear_piece(state, piece);
        state.pieces.erase(state.pieces.begin() + index);
        return true;
    }
    if (action.kind == ACTION_PLACE) {
        Piece *piece = find_piece(state, action.before.id);
        if (piece == nullptr) {
            return false;
        }
        clear_piece(state, *piece);
        piece->x = action.before.x;
        piece->y = action.before.y;
        piece->rot = action.before.rot;
        piece->placed = action.before.placed;
        if (piece->placed) {
            mark_piece(state, *piece);
        }
        return true;
    }
    if (action.kind == ACTION_REMOVE) {
        state.pieces.push_back(action.before);
        Piece &restored = state.pieces.back();
        if (restored.placed) {
            mark_piece(state, restored);
        }
        return true;
    }
    return false;
}

int undo_many(AppState &state, int count) {
    int done = 0;
    int target = count;
    if (target > static_cast<int>(state.history.size())) {
        target = static_cast<int>(state.history.size());
    }
    while (done < target) {
        if (!undo_one(state)) {
            break;
        }
        done += 1;
    }
    return done;
}
