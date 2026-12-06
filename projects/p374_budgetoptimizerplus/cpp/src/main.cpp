#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> dispatchReport(State &state, const vector<string> &args) {
    if (!state.initialized) {
        return {"ERR NOINIT"};
    }
    if (args.empty()) {
        return {"ERR ARGS"};
    }
    string mode = args[0];
    vector<string> rest(args.begin() + 1, args.end());
    if (mode == "LIST") {
        return reportList(state, rest);
    }
    if (mode == "RANK") {
        return reportRank(state, rest);
    }
    if (mode == "STATS") {
        if (!rest.empty()) {
            return {"ERR ARGS"};
        }
        return reportStats(state);
    }
    if (mode == "GOALS") {
        if (!rest.empty()) {
            return {"ERR ARGS"};
        }
        return reportGoals(state);
    }
    if (mode == "REC") {
        if (!rest.empty()) {
            return {"ERR ARGS"};
        }
        return reportRec(state);
    }
    return {"ERR MODE"};
}

static vector<string> dispatch(State &state, History &history, const vector<string> &tokens) {
    string verb = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (verb == "SETUP") {
        return cmdSetup(state, args);
    }
    if (verb == "ADD") {
        return cmdAdd(state, history, args);
    }
    if (verb == "UPD") {
        return cmdUpd(state, history, args);
    }
    if (verb == "DEL") {
        return cmdDel(state, history, args);
    }
    if (verb == "BUDGET") {
        return cmdBudget(state, history, args);
    }
    if (verb == "GOAL") {
        return cmdGoal(state, history, args);
    }
    if (verb == "SAVE") {
        return cmdSave(state, history, args);
    }
    if (verb == "UNDO") {
        return cmdUndo(state, history, args);
    }
    if (verb == "REPORT") {
        return dispatchReport(state, args);
    }
    return {"ERR UNKNOWN"};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    State state;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> output = dispatch(state, history, tokens);
        for (const string &item : output) {
            cout << item << '\n';
        }
    }
    return 0;
}
