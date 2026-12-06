#include "app.hpp"

#include <iostream>

using namespace std;

string dispatch(Store &store, History &history, const vector<string> &tokens) {
    string cmd = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "DEF") {
        return cmdDef(store, history, args);
    }
    if (cmd == "KEY") {
        return cmdKey(store, history, args);
    }
    if (cmd == "DEL") {
        return cmdDel(store, history, args);
    }
    if (cmd == "QUERY") {
        return cmdQuery(store, args);
    }
    if (cmd == "LIST") {
        return cmdList(store, args);
    }
    if (cmd == "RANK") {
        return cmdRank(store, args);
    }
    if (cmd == "STATS") {
        return cmdStats(store, args);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return "ERR ARG";
        }
        return historyUndo(store, history);
    }
    return "ERR CMD";
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        cout << dispatch(store, history, tokens) << "\n";
    }
    return 0;
}
