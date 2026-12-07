#include "app.hpp"
#include <iostream>
#include <sstream>

vector<string> dispatch(Store &state, History &history, const vector<string> &tokens,
        bool &stop) {
    stop = false;
    const string &command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "NB") {
        return cmd_nb(state, args);
    }
    if (command == "NOTE") {
        return cmd_note(state, history, args);
    }
    if (command == "EDIT") {
        return cmd_edit(state, history, args);
    }
    if (command == "DEL") {
        return cmd_del(state, history, args);
    }
    if (command == "UNDO") {
        return cmd_undo(state, history, args);
    }
    if (command == "SYNC") {
        return cmd_sync(state, args);
    }
    if (command == "LIST") {
        return cmd_list(state, args);
    }
    if (command == "TOP") {
        return cmd_top(state, args);
    }
    if (command == "STATS") {
        return cmd_stats(state, args);
    }
    if (command == "QUIT") {
        if (!args.empty()) {
            return {"ERR SYNTAX"};
        }
        stop = true;
        return {};
    }
    return {"ERR SYNTAX"};
}

int main() {
    Store state;
    History history;
    string raw;
    vector<string> out;
    while (getline(cin, raw)) {
        istringstream stream(raw);
        vector<string> tokens;
        string token;
        while (stream >> token) {
            tokens.push_back(token);
        }
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        vector<string> result = dispatch(state, history, tokens, stop);
        for (size_t i = 0; i < result.size(); i++) {
            out.push_back(result[i]);
        }
        if (stop) {
            break;
        }
    }
    for (size_t i = 0; i < out.size(); i++) {
        cout << out[i] << "\n";
    }
    return 0;
}
