#include "app.h"

int score_state(const State *state, int optimal) {
    if (!state->won || optimal < 0) {
        return 0;
    }
    int excess = state->arrow_count - optimal;
    if (excess < 0) {
        excess = 0;
    }
    int penalty = excess * 40 + state->moves * 5;
    int score = 1000 - penalty;
    if (score < 0) {
        return 0;
    }
    return score;
}

void eval_line(const State *state, char *out, int capacity) {
    int reachable = 0;
    int path_length = -1;
    trace_chain(state, &reachable, &path_length);
    int optimal = optimal_distance(state);
    int score = score_state(state, optimal);
    snprintf(out, (size_t)capacity,
             "EVAL reachable=%d path=%d won=%d pos=%d,%d moves=%d arrows=%d optimal=%d score=%d",
             reachable, path_length, state->won ? 1 : 0,
             state->pos_x + 1, state->pos_y + 1, state->moves,
             state->arrow_count, optimal, score);
}

void stats_line(const State *state, char *out, int capacity) {
    int optimal = optimal_distance(state);
    int score = score_state(state, optimal);
    snprintf(out, (size_t)capacity,
             "STATS commands=%d ok=%d err=%d levels=%d places=%d rotates=%d steps=%d undos=%d wins=%d arrows=%d moves=%d walls=%d optimal=%d score=%d",
             state->commands, state->valid, state->errors, state->levels,
             state->places, state->rotates, state->steps, state->undos,
             state->wins, state->arrow_count, state->moves, state->wall_count,
             optimal, score);
}
