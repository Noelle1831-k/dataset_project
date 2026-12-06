#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> cmd_init(GameState &state, const vector<string> &tokens) {
    vector<int> values;
    if (!parse_args(tokens, 3, values)) {
        return vector<string>{"ERR ARGS"};
    }
    int level = values[0];
    int energy = values[1];
    int stealth = values[2];
    if (!in_range(level, 1, 9)) {
        return vector<string>{"ERR RANGE"};
    }
    if (!in_range(energy, 1, 9999)) {
        return vector<string>{"ERR RANGE"};
    }
    if (!in_range(stealth, 0, 100)) {
        return vector<string>{"ERR RANGE"};
    }
    GameState fresh = new_state();
    fresh.level = level;
    fresh.energy = energy;
    fresh.max_energy = energy;
    fresh.stealth = stealth;
    fresh.enemies = generate_enemies(level);
    state = fresh;
    return vector<string>{"OK INIT enemies=" + to_string(state.enemies.size())};
}

static vector<string> cmd_engage(GameState &state, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>{"ERR ARGS"};
    }
    int enemy_id = 0;
    if (!parse_int(tokens[1], enemy_id)) {
        return vector<string>{"ERR ARGS"};
    }
    record_history(state);
    string message = engage(state, enemy_id, tokens[2]);
    if (message.rfind("ERR", 0) == 0) {
        state.history.pop_back();
    }
    return vector<string>{message};
}

static vector<string> cmd_move(GameState &state, const vector<string> &tokens) {
    vector<int> values;
    if (!parse_args(tokens, 1, values)) {
        return vector<string>{"ERR ARGS"};
    }
    record_history(state);
    string message = move_step(state, values[0]);
    if (message.rfind("ERR", 0) == 0) {
        state.history.pop_back();
    }
    return vector<string>{message};
}

static vector<string> dispatch(GameState &state, const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return vector<string>();
    }
    string verb = tokens[0];
    if (verb == "INIT") {
        return cmd_init(state, tokens);
    }
    if (state.level == 0) {
        return vector<string>{"ERR STATE"};
    }
    if (verb == "ENGAGE") {
        return cmd_engage(state, tokens);
    }
    if (verb == "MOVE") {
        return cmd_move(state, tokens);
    }
    if (verb == "UNDO") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR ARGS"};
        }
        int tick = 0;
        if (!undo_state(state, tick)) {
            return vector<string>{"ERR HISTORY"};
        }
        return vector<string>{"OK UNDO tick=" + to_string(tick)};
    }
    if (verb == "QUERY") {
        return query_dispatch(state, tokens);
    }
    if (verb == "STATS") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR ARGS"};
        }
        return vector<string>{stats_line(state)};
    }
    if (verb == "STATE") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR ARGS"};
        }
        return vector<string>{state_line(state)};
    }
    return vector<string>{"ERR CMD"};
}

int main() {
    GameState state = new_state();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.size() == 1 && tokens[0] == "QUIT") {
            cout << "OK QUIT" << "\n";
            return 0;
        }
        vector<string> outputs = dispatch(state, line);
        for (size_t index = 0; index < outputs.size(); index += 1) {
            cout << outputs[index] << "\n";
        }
    }
    return 0;
}
