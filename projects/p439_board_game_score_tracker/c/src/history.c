#include "app.h"

Action history_score_action(int index, const Player *player, int turn)
{
    Action action;
    action.kind = ACT_SCORE;
    action.index = index;
    action.prev_total = player->total;
    action.prev_plays = player->plays;
    action.prev_best = player->best;
    action.prev_last = player->last;
    action.prev_enabled = false;
    action.prev_threshold = 0;
    action.prev_bonus = 0;
    action.prev_turn = turn;
    return action;
}

Action history_rule_action(const State *state)
{
    Action action;
    action.kind = ACT_RULE;
    action.index = 0;
    action.prev_total = 0;
    action.prev_plays = 0;
    action.prev_best = 0;
    action.prev_last = 0;
    action.prev_enabled = state->rule_enabled;
    action.prev_threshold = state->threshold;
    action.prev_bonus = state->bonus;
    action.prev_turn = state->turn;
    return action;
}

void history_push(State *state, Action action)
{
    if (state->history_count >= MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Action));
        state->history_count = MAX_HISTORY - 1;
    }
    state->history[state->history_count] = action;
    state->history_count += 1;
}

int history_undo(State *state, int count)
{
    int done = 0;
    while (done < count && state->history_count > 0) {
        Action action = state->history[state->history_count - 1];
        state->history_count -= 1;
        if (action.kind == ACT_SCORE) {
            Player *player = &state->players[action.index];
            player->total = action.prev_total;
            player->plays = action.prev_plays;
            player->best = action.prev_best;
            player->last = action.prev_last;
        } else {
            state->rule_enabled = action.prev_enabled;
            state->threshold = action.prev_threshold;
            state->bonus = action.prev_bonus;
        }
        state->turn = action.prev_turn;
        done += 1;
    }
    return done;
}
