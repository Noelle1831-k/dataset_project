#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<string> dispatch(Store &store, const vector<string> &tokens) {
    string command = tokens[0];
    if (command == "QUIT" || command == "EOF") {
        return vector<string>();
    }
    if (command == "ADD") {
        return cmd_add(store, tokens);
    }
    if (command == "PREF") {
        return cmd_pref(store, tokens);
    }
    if (command == "UPDATE") {
        return cmd_update(store, tokens);
    }
    if (command == "DEL") {
        return cmd_del(store, tokens);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return vector<string>(1, "ERR BAD_ARGS");
        }
        return cmd_undo(store);
    }
    if (command == "REC") {
        return cmd_rec(store, tokens);
    }
    if (command == "SEARCH") {
        return cmd_search(store, tokens);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return vector<string>(1, "ERR BAD_ARGS");
        }
        return cmd_stats(store);
    }
    return vector<string>(1, "ERR BAD_CMD");
}

int run(istream &input) {
    Store store = new_store();
    vector<string> output;
    string line;
    while (getline(input, line)) {
        vector<string> tokens;
        if (!tokenize(line, tokens)) {
            continue;
        }
        vector<string> result = dispatch(store, tokens);
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            break;
        }
        for (size_t i = 0; i < result.size(); i += 1) {
            output.push_back(result[i]);
        }
    }
    for (size_t i = 0; i < output.size(); i += 1) {
        cout << output[i] << "\n";
    }
    return 0;
}

int main() {
    return run(cin);
}
