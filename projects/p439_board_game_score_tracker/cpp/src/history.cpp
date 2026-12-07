#include "app.hpp"

namespace history {

const int MAX_HISTORY = 1024;

Action score_action(int index, const Player &player, int turn) {
    Action action;
    action.kind = ACTION_SCORE;
    action.index = index;
    action.prev_total = player.total;
    action.prev_plays = player.plays;
    action.prev_best = player.best;
    action.prev_last = player.last;
    action.prev_turn = turn;
    return action;
}

Action rule_action(const State &state) {
    Action action;
    action.kind = ACTION_RULE;
    action.prev_enabled = state.rule_enabled;
    action.prev_threshold = state.threshold;
    action.prev_bonus = state.bonus;
    action.prev_turn = state.turn;
    return action;
}

void push_action(State &state, const Action &action) {
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(action);
}

int undo_actions(State &state, int count) {
    int done = 0;
    while (done < count && !state.history.empty()) {
        Action action = state.history.back();
        state.history.pop_back();
        if (action.kind == ACTION_SCORE) {
            Player &player = state.players[action.index];
            player.total = action.prev_total;
            player.plays = action.prev_plays;
            player.best = action.prev_best;
            player.last = action.prev_last;
        } else {
            state.rule_enabled = action.prev_enabled;
            state.threshold = action.prev_threshold;
            state.bonus = action.prev_bonus;
        }
        state.turn = action.prev_turn;
        done += 1;
    }
    return done;
}

}
