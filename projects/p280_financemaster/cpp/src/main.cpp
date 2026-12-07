#include "app.hpp"

#include <iostream>

using namespace std;

static bool startsWithError(const vector<string> &lines) {
    return lines.empty() || lines[0].compare(0, 3, "ERR") == 0;
}

static vector<string> dispatch(const vector<string> &tokens, State &state, History &history) {
    string command = upperOf(tokens[0]);
    if (command == "INIT") {
        vector<string> lines = doInit(tokens, state);
        if (!startsWithError(lines)) {
            clearHistory(history);
        }
        return lines;
    }
    if (command == "STEP" || command == "INVEST" || command == "PRICE") {
        State saved = snapshot(state);
        vector<string> lines;
        if (command == "STEP") {
            lines = doStep(tokens, state);
        } else if (command == "INVEST") {
            lines = doInvest(tokens, state);
        } else {
            lines = doPrice(tokens, state);
        }
        if (!startsWithError(lines)) {
            recordAction(history, command, saved);
        }
        return lines;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        return vector<string>{undoAction(history, state)};
    }
    if (command == "QUERY") {
        return doQuery(tokens, state, history);
    }
    if (command == "STATS" || command == "EVAL" || command == "RANK") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!state.initialized) {
            return vector<string>{"ERR NO_INIT"};
        }
        if (command == "STATS") {
            return statsLines(state);
        }
        if (command == "EVAL") {
            return evalLines(state);
        }
        return rankLines(state);
    }
    return vector<string>{"ERR UNKNOWN"};
}

int main(void) {
    State state = newState();
    History history = newHistory();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperOf(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> lines;
        try {
            lines = dispatch(tokens, state, history);
        } catch (...) {
            lines = vector<string>{"ERR SYNTAX"};
        }
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}
