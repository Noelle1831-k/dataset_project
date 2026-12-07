#include "app.hpp"

#include <iostream>

string dispatch(State &st, const vector<string> &toks) {
    const string &cmd = toks[0];
    if (cmd == "INIT") {
        return runInit(st, toks);
    }
    if (cmd == "ROLL") {
        return runRoll(st, toks);
    }
    if (cmd == "DROP") {
        return runDrop(st, toks);
    }
    if (cmd == "UNDO") {
        return runUndo(st, toks);
    }
    if (cmd == "RANK") {
        return runRank(st, toks);
    }
    if (cmd == "QUERY") {
        return runQuery(st, toks);
    }
    if (cmd == "STATS") {
        return runStats(st, toks);
    }
    return fail("E_SYNTAX");
}

int main() {
    State st = newState();
    string line;
    while (getline(cin, line)) {
        string text = trim(line);
        if (text.empty()) {
            continue;
        }
        vector<string> toks = tokenize(text);
        if (toks[0] == "QUIT") {
            break;
        }
        string out = dispatch(st, toks);
        if (!out.empty()) {
            cout << out << "\n";
        }
    }
    return 0;
}
