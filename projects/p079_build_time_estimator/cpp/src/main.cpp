#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

string dispatch(Store &store, History &history, const vector<string> &tokens) {
    string command = tokens[0];
    vector<string> args;
    for (size_t i = 1; i < tokens.size(); ++i) {
        args.push_back(tokens[i]);
    }
    if (command == "ADD") {
        return cmd_add(store, history, args);
    }
    if (command == "SET") {
        return cmd_set(store, history, args);
    }
    if (command == "DEL") {
        return cmd_del(store, history, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR ARG";
        }
        return cmd_undo(store, history);
    }
    if (command == "EST") {
        return cmd_est(store, args);
    }
    if (command == "RANK") {
        ll max_total = 0;
        ll limit = 0;
        if (args.size() != 2 || !parse_nonneg(args[0], max_total) ||
            !parse_nonneg(args[1], limit)) {
            return "ERR ARG";
        }
        RankRow rows[1024];
        int count = filter_by_limit(store, max_total, rows, 1024);
        return cmd_rank(rows, count, limit);
    }
    if (command == "STATS") {
        return cmd_stats(store, args);
    }
    return "ERR COMMAND";
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    Store store = init_store();
    History history = init_history();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        string output = dispatch(store, history, tokens);
        if (!output.empty()) {
            cout << output << "\n";
        }
    }
    return 0;
}
