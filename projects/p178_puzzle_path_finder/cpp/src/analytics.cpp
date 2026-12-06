#include "app.hpp"

int score_state(const State &state, int optimal) {
    if (!state.won || optimal < 0) {
        return 0;
    }
    int excess = state.arrow_count - optimal;
    if (excess < 0) {
        excess = 0;
    }
    int penalty = excess * 40 + state.moves * 5;
    int score = 1000 - penalty;
    if (score < 0) {
        return 0;
    }
    return score;
}

std::string eval_line(const State &state) {
    int reachable = 0;
    int path_length = -1;
    trace_chain(state, reachable, path_length);
    int optimal = optimal_distance(state);
    int score = score_state(state, optimal);
    return "EVAL reachable=" + std::to_string(reachable) +
        " path=" + std::to_string(path_length) +
        " won=" + std::to_string(state.won ? 1 : 0) +
        " pos=" + std::to_string(state.pos_x + 1) + "," +
        std::to_string(state.pos_y + 1) +
        " moves=" + std::to_string(state.moves) +
        " arrows=" + std::to_string(state.arrow_count) +
        " optimal=" + std::to_string(optimal) +
        " score=" + std::to_string(score);
}

std::string stats_line(const State &state) {
    int optimal = optimal_distance(state);
    int score = score_state(state, optimal);
    return "STATS commands=" + std::to_string(state.commands) +
        " ok=" + std::to_string(state.valid) +
        " err=" + std::to_string(state.errors) +
        " levels=" + std::to_string(state.levels) +
        " places=" + std::to_string(state.places) +
        " rotates=" + std::to_string(state.rotates) +
        " steps=" + std::to_string(state.steps) +
        " undos=" + std::to_string(state.undos) +
        " wins=" + std::to_string(state.wins) +
        " arrows=" + std::to_string(state.arrow_count) +
        " moves=" + std::to_string(state.moves) +
        " walls=" + std::to_string(state.wall_count) +
        " optimal=" + std::to_string(optimal) +
        " score=" + std::to_string(score);
}
