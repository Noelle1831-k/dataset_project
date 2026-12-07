#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch_command(Store &store, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "INIT") {
        return cmd_init(store, tokens);
    }
    if (command == "ADD") {
        return cmd_add(store, tokens);
    }
    if (command == "PLACE") {
        return cmd_place(store, tokens);
    }
    if (command == "TURN") {
        return cmd_turn(store, tokens);
    }
    if (command == "REMOVE") {
        return cmd_remove(store, tokens);
    }
    if (command == "UNDO") {
        return cmd_undo(store, tokens);
    }
    if (command == "FIT") {
        return cmd_fit(store, tokens);
    }
    if (command == "EVAL") {
        return cmd_eval(store, tokens);
    }
    if (command == "LIST") {
        return cmd_list(store, tokens);
    }
    if (command == "QUERY") {
        return cmd_query(store, tokens);
    }
    if (command == "RANK") {
        return cmd_rank(store, tokens);
    }
    if (command == "STATS") {
        return cmd_stats(store, tokens);
    }
    return vector<string>{"ERR UNKNOWN"};
}

int main() {
    Store store;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> outputs = dispatch_command(store, tokens);
        for (size_t index = 0; index < outputs.size(); index += 1) {
            cout << outputs[index] << "\n";
        }
    }
    return 0;
}
