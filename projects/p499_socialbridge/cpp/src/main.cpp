#include "app.hpp"

using namespace std;

static vector<string> tail_args(const vector<string> &tokens, size_t start) {
    vector<string> args;
    for (size_t i = start; i < tokens.size(); ++i) {
        args.push_back(tokens[i]);
    }
    return args;
}

string dispatch(State &state, History &history,
                const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "PROFILE") {
        if (tokens.size() < 2) {
            return "ERR ARGS";
        }
        if (tokens[1] == "ADD") {
            return cmd_add_profile(state, history, tail_args(tokens, 2));
        }
        if (tokens[1] == "UPDATE") {
            return cmd_update_profile(state, history, tail_args(tokens, 2));
        }
        if (tokens[1] == "DEL") {
            return cmd_delete_profile(state, history, tail_args(tokens, 2));
        }
        return "ERR ARGS";
    }
    if (command == "REQUEST") {
        if (tokens.size() < 2) {
            return "ERR ARGS";
        }
        if (tokens[1] == "NEW") {
            return cmd_new_request(state, history, tail_args(tokens, 2));
        }
        if (tokens[1] == "RESPOND") {
            return cmd_respond_request(state, history, tail_args(tokens, 2));
        }
        return "ERR ARGS";
    }
    if (command == "MSG") {
        if (tokens.size() < 2) {
            return "ERR ARGS";
        }
        if (tokens[1] == "SEND") {
            return cmd_send_message(state, history, tail_args(tokens, 2));
        }
        if (tokens[1] == "INBOX") {
            return run_inbox(state, tail_args(tokens, 2));
        }
        return "ERR ARGS";
    }
    if (command == "SEARCH") {
        return run_search(state, tail_args(tokens, 1));
    }
    if (command == "RANK") {
        return run_rank(state, tail_args(tokens, 1));
    }
    if (command == "STATS") {
        return run_stats(state, tail_args(tokens, 1));
    }
    if (command == "UNDO") {
        if (tokens.size() != 2) {
            return "ERR ARGS";
        }
        int amount = 0;
        if (!in_range(tokens[1], 1, 999, amount)) {
            return "ERR ARGS";
        }
        int actual = undo_history(state, history, amount);
        return "OK UNDO " + to_string(actual);
    }
    return "ERR UNKNOWN";
}

int main_loop() {
    State state;
    History history;
    init_state(state);
    string raw;
    while (getline(cin, raw)) {
        string stripped = trim_copy(raw);
        if (stripped == "EOF" || stripped == "QUIT") {
            break;
        }
        vector<string> tokens = split_line(raw);
        if (tokens.empty()) {
            continue;
        }
        string result = dispatch(state, history, tokens);
        if (!result.empty()) {
            cout << result << "\n";
        }
    }
    return 0;
}

int main() {
    return main_loop();
}
