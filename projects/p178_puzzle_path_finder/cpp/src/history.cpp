#include "app.hpp"

void history_push(State &state, const Action &action) {
    state.history.push_back(action);
    if (state.history.size() > 50000) {
        state.history.erase(state.history.begin());
    }
}

void history_clear(State &state) {
    state.history.clear();
}

char history_undo(State &state) {
    if (state.history.empty()) {
        return '\0';
    }
    Action action = state.history.back();
    state.history.pop_back();
    if (action.kind == 'P') {
        state.set_arrow(action.x, action.y, '\0');
    } else if (action.kind == 'R') {
        state.set_arrow(action.x, action.y, action.direction);
    } else if (action.kind == 'S') {
        state.pos_x = action.x;
        state.pos_y = action.y;
        state.moves = action.moves;
        state.won = action.won == 1;
    }
    return action.kind;
}
