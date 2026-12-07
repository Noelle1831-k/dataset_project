#include "app.hpp"

using namespace std;

App app;

vector<string> initialize(App &state, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return {"ERR BAD_ARGS"};
    }
    vector<int> values;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        int number = 0;
        if (!parse_int(tokens[i], number)) {
            return {"ERR BAD_INT"};
        }
        values.push_back(number);
    }
    int width = values[0];
    int height = values[1];
    int hero_hp = values[2];
    int hero_atk = values[3];
    if (!in_range(width, 1, 50) || !in_range(height, 1, 50)) {
        return {"ERR BAD_VALUE"};
    }
    if (!in_range(hero_hp, 1, 10000) || !in_range(hero_atk, 1, 1000)) {
        return {"ERR BAD_VALUE"};
    }
    reset_game(state.game, width, height, hero_hp, hero_atk);
    state.history.clear();
    return {"OK INIT " + to_string(width) + " " + to_string(height) + " " +
            to_string(hero_hp) + " " + to_string(hero_atk)};
}

vector<string> dispatch(App &state, const string &line) {
    vector<string> tokens = split_line(line);
    if (tokens.empty()) {
        return {};
    }
    const string &command = tokens[0];
    if (command == "INIT") {
        return initialize(state, tokens);
    }
    if (command == "ADD") {
        return add_entity(state, tokens);
    }
    if (command == "MOVE") {
        return move_hero(state, tokens);
    }
    if (command == "ATTACK") {
        return attack_monster(state, tokens);
    }
    if (command == "UNDO") {
        return run_undo(state, tokens);
    }
    if (command == "QUERY") {
        return run_query(state.game, tokens);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return {"ERR BAD_ARGS"};
        }
        return run_stats(state.game);
    }
    return {"ERR UNKNOWN_CMD"};
}

int main(void) {
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (!tokens.empty() && tokens[0] == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(app, line);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << '\n';
        }
    }
    return 0;
}
