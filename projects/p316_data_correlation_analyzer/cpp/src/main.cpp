#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch(Store &store, History &history,
                        const vector<string> &tokens) {
    string name = normalize_command(tokens[0]);
    vector<string> args;
    for (int pos = 1; pos < static_cast<int>(tokens.size()); pos += 1) {
        args.push_back(tokens[pos]);
    }
    if (name == "VAR") {
        return command_var(store, history, args);
    }
    if (name == "ADD") {
        return command_add(store, history, args);
    }
    if (name == "DEL") {
        return command_del(store, history, args);
    }
    if (name == "UNDO") {
        return command_undo(store, history, args);
    }
    if (name == "LIST") {
        return query_list(store, args);
    }
    if (name == "RANGE") {
        return query_range(store, args);
    }
    if (name == "RANK") {
        return command_rank(store, args);
    }
    if (name == "CORR") {
        return command_corr(store, args);
    }
    if (name == "STATS") {
        if (!args.empty()) {
            vector<string> lines;
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        return command_stats(store);
    }
    if (name == "MATRIX") {
        if (!args.empty()) {
            vector<string> lines;
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        return command_matrix(store);
    }
    vector<string> lines;
    lines.push_back("ERR SYNTAX");
    return lines;
}

int run_stream() {
    Store store;
    History history;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens.size() == 1 && normalize_command(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(store, history, tokens);
        for (int pos = 0; pos < static_cast<int>(lines.size()); pos += 1) {
            cout << lines[pos] << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run_stream();
}
