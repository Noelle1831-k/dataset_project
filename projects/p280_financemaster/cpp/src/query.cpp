#include "app.hpp"

using namespace std;

vector<string> doQuery(const vector<string> &tokens, const State &state, const History &history) {
    if (tokens.size() < 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    string sub = upperOf(tokens[1]);
    if (sub == "CASH") {
        if (tokens.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!state.initialized) {
            return vector<string>{"ERR NO_INIT"};
        }
        return vector<string>{"CASH " + to_string(state.cash)};
    }
    if (sub == "STATE") {
        if (tokens.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!state.initialized) {
            return vector<string>{"ERR NO_INIT"};
        }
        return vector<string>{"STATE " + to_string(state.cash) + " " + to_string(state.ticks) + " " + to_string(state.priceBp) + " ACTIVE"};
    }
    if (sub == "DEPT") {
        if (tokens.size() != 3) {
            return vector<string>{"ERR SYNTAX"};
        }
        string dept = upperOf(tokens[2]);
        int code = deptCode(dept);
        if (code < 0) {
            return vector<string>{"ERR ARG"};
        }
        if (!state.initialized) {
            return vector<string>{"ERR NO_INIT"};
        }
        return vector<string>{"DEPT " + dept + " " + to_string(state.levels[code]) + " " + to_string(state.deptInvest[code])};
    }
    if (sub == "HISTORY") {
        if (tokens.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!state.initialized) {
            return vector<string>{"ERR NO_INIT"};
        }
        return vector<string>{"HISTORY " + to_string(historyDepth(history)) + " " + historyLast(history)};
    }
    if (sub == "NET") {
        if (tokens.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!state.initialized) {
            return vector<string>{"ERR NO_INIT"};
        }
        ll net = state.totalRev - state.totalOpex;
        return vector<string>{"NET " + to_string(state.totalRev) + " " + to_string(state.totalOpex) + " " + to_string(net)};
    }
    return vector<string>{"ERR ARG"};
}
