#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch_command(const vector<string> &tokens, Store &store,
                                History &history) {
    const string &command = tokens[0];
    if (command == "ADD") {
        return mutate_add(store, history, tokens);
    }
    if (command == "UPD") {
        return mutate_upd(store, history, tokens);
    }
    if (command == "DEL") {
        return mutate_del(store, history, tokens);
    }
    if (command == "OBS") {
        return mutate_obs(store, history, tokens);
    }
    if (command == "TOP") {
        if (tokens.size() != 2 && tokens.size() != 3) {
            return vector<string>{"ERR SYNTAX"};
        }
        int limit = 0;
        string error;
        if (!parse_field(tokens[1], 1, 1000, limit, error)) {
            return vector<string>{error};
        }
        string wanted = tokens.size() == 3 ? tokens[2] : "ANY";
        if (!valid_filter(wanted)) {
            return vector<string>{"ERR SYNTAX"};
        }
        vector<Segment> chosen = top_segments(store, limit, wanted);
        if (chosen.empty()) {
            return vector<string>{"NONE"};
        }
        return build_rank_lines(chosen);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        return vector<string>{format_stats(compute_stats(store.all_segments()))};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        string action;
        if (!history.undo(store, action)) {
            return vector<string>{"ERR EMPTY"};
        }
        return vector<string>{"UNDO " + action};
    }
    if (command == "QUIT") {
        return vector<string>();
    }
    return vector<string>{"ERR UNKNOWN"};
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> output = dispatch_command(tokens, store, history);
        for (const string &item : output) {
            cout << item << '\n';
        }
    }
    return 0;
}
