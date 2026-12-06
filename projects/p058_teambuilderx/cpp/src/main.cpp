#include "app.hpp"
#include <iostream>

using namespace std;

static string uppercase(string value) {
    for (size_t index = 0; index < value.size(); ++index) {
        char ch = value[index];
        if (ch >= 'a' && ch <= 'z') {
            value[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return value;
}

static string dispatch(State &state, History &history,
                       const vector<string> &tokens) {
    string command = uppercase(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "INIT") {
        return cmd_init(state, history, args);
    }
    if (command == "SIGN") {
        return cmd_sign(state, history, args);
    }
    if (command == "TRAIN") {
        return cmd_train(state, history, args);
    }
    if (command == "RELEASE") {
        return cmd_release(state, history, args);
    }
    if (command == "MATCH") {
        return cmd_match(state, history, args);
    }
    if (command == "QUERY") {
        return cmd_query(state, args);
    }
    if (command == "UNDO") {
        if (args.size() != 1) {
            return "ERR SYNTAX";
        }
        return cmd_undo(state, history, args[0]);
    }
    return "ERR SYNTAX";
}

int main() {
    State state = create_state();
    History history = create_history();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = uppercase(tokens[0]);
        if (command == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR SYNTAX" << '\n';
            continue;
        }
        cout << dispatch(state, history, tokens) << '\n';
    }
    return 0;
}
