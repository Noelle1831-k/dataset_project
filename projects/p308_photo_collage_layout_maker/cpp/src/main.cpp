#include "app.hpp"

#include <iostream>

using namespace std;

static bool handleLine(State &state, const vector<string> &tokens, vector<string> &out) {
    string cmd = commandOf(tokens);
    if (mutationsApply(state, cmd, tokens, out)) {
        return true;
    }
    if (cmd == "UNDO") {
        out = historyHandle(state, tokens);
        return true;
    }
    if (cmd == "LIST") {
        out = queryHandle(state, tokens);
        return true;
    }
    if (cmd == "TOP") {
        out = rankingHandle(state, tokens);
        return true;
    }
    if (cmd == "STATS") {
        out = analyticsStats(state, tokens);
        return true;
    }
    if (cmd == "EXPORT") {
        out = analyticsHandle(state, tokens);
        return true;
    }
    out = {"ERR E_CMD"};
    return true;
}

int main(void) {
    State state = newState();
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (commandOf(tokens) == "QUIT") {
            break;
        }
        vector<string> out;
        handleLine(state, tokens, out);
        for (const string &line : out) {
            cout << line << "\n";
        }
    }
    return 0;
}
