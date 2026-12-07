#include <iostream>
#include "app.hpp"

using namespace std;

static string upper_token(const string &token) {
    string upper = token;
    for (size_t index = 0; index < upper.size(); index += 1) {
        char ch = upper[index];
        if (ch >= 'a' && ch <= 'z') {
            upper[index] = static_cast<char>(ch - 32);
        }
    }
    return upper;
}

string cmd_undo(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() > 2) {
        return "ERR ARG";
    }
    int steps = 1;
    if (tokens.size() == 2) {
        long long value = 0;
        if (!parse_int(tokens[1], value)) {
            return "ERR ARG";
        }
        if (value < 1 || value > kMaxHistory) {
            return "ERR ARG";
        }
        steps = static_cast<int>(value);
    }
    if (static_cast<int>(history.entries.size()) < steps) {
        return "ERR UNDO";
    }
    int done = history.undo(steps, store);
    return "OK UNDO " + to_string(done);
}

string dispatch(Store &store, History &history, const vector<string> &tokens) {
    string verb = upper_token(tokens[0]);
    if (verb == "DEFINE") {
        return cmd_define(store, history, tokens);
    } else if (verb == "UPDATE") {
        return cmd_update(store, history, tokens);
    } else if (verb == "DELETE") {
        return cmd_delete(store, history, tokens);
    } else if (verb == "UNDO") {
        return cmd_undo(store, history, tokens);
    } else if (verb == "NOTES") {
        return cmd_notes(store, tokens);
    } else if (verb == "RANK") {
        return cmd_rank(store, tokens);
    } else if (verb == "STATS") {
        return cmd_stats(store, tokens);
    }
    return "ERR CMD";
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_token(tokens[0]) == "QUIT") {
            break;
        }
        cout << dispatch(store, history, tokens) << "\n";
    }
    return 0;
}
