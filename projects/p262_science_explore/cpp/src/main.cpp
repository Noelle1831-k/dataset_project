#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch(Store &store, const vector<string> &tokens) {
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return cmd_add(store, args);
    }
    if (command == "SET") {
        return cmd_update(store, args);
    }
    if (command == "DEL") {
        return cmd_delete(store, args);
    }
    if (command == "RUN") {
        return cmd_run(store, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR ARG"};
        }
        return {undo_last(store)};
    }
    if (command == "QUERY") {
        return cmd_query(store, args);
    }
    if (command == "RANK") {
        return cmd_rank(store, args);
    }
    if (command == "STATS") {
        return cmd_stats(store, args);
    }
    return {"ERR CMD"};
}

int main() {
    Store store;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" && tokens.size() == 1) {
            break;
        }
        vector<string> response = dispatch(store, tokens);
        for (size_t i = 0; i < response.size(); ++i) {
            cout << response[i] << "\n";
        }
    }
    return 0;
}
