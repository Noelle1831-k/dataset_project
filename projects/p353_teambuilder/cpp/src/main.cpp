#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> handleInit(State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int budget = 0;
    if (!parseBounded(args[0], 0, MAX_BUDGET, budget)) {
        return {"ERR RANGE"};
    }
    resetState(state, budget);
    return {"OK INIT budget=" + to_string(budget)};
}

static vector<string> handleTop(State &state, const vector<string> &rest) {
    if (rest.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int limit = 0;
    if (!parseBounded(rest[0], 1, CAPACITY, limit)) {
        return {"ERR RANGE"};
    }
    return rankLines(state, limit);
}

static vector<string> handleState(State &state, const vector<string> &args) {
    if (args.size() < 1) {
        return {"ERR SYNTAX"};
    }
    string sub = args[0];
    vector<string> rest(args.begin() + 1, args.end());
    if (sub == "LIST") {
        return listLines(state, rest);
    }
    if (sub == "SHOW") {
        return showLines(state, rest);
    }
    if (sub == "STATS") {
        if (!rest.empty()) {
            return {"ERR SYNTAX"};
        }
        return {statsLine(state)};
    }
    if (sub == "HISTORY") {
        if (!rest.empty()) {
            return {"ERR SYNTAX"};
        }
        return logLines(state);
    }
    if (sub == "TOP") {
        return handleTop(state, rest);
    }
    return {"ERR SYNTAX"};
}

static vector<string> handleUndo(State &state, const vector<string> &args) {
    if (args.size() != 0) {
        return {"ERR SYNTAX"};
    }
    string cmd;
    string arg;
    if (!historyUndo(state, cmd, arg)) {
        return {"ERR UNDO"};
    }
    return {"OK UNDO " + cmd + " " + arg};
}

vector<string> dispatch(State &state, const vector<string> &tokens) {
    string cmd = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "INIT") {
        return handleInit(state, args);
    }
    if (cmd == "STATE") {
        return handleState(state, args);
    }
    if (cmd == "UNDO") {
        return handleUndo(state, args);
    }
    if (cmd == "SCOUT") {
        return cmdScout(state, args);
    }
    if (cmd == "TRAIN") {
        return cmdTrain(state, args);
    }
    if (cmd == "CUT") {
        return cmdCut(state, args);
    }
    if (cmd == "MATCH") {
        return cmdMatch(state, args);
    }
    return {"ERR SYNTAX"};
}

int main() {
    State state = makeState();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> output = dispatch(state, tokens);
        for (size_t index = 0; index < output.size(); index += 1) {
            cout << output[index] << "\n";
        }
    }
    return 0;
}
