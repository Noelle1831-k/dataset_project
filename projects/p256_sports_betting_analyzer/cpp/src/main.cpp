#include "app.hpp"
#include <iostream>
using namespace std;

string upperCommand(const string &value) {
    string result = value;
    for (char &ch : result) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

string handlePredict(State &state, const vector<string> &tokens) {
    if (!state.initialized) {
        return "ERR STATE";
    }
    if (tokens.size() != 2 || !validId(tokens[1])) {
        return "ERR ARG";
    }
    Match *match = findMatch(state, tokens[1]);
    if (match == nullptr) {
        return "ERR NOTFOUND";
    }
    Prediction values = prediction(*match);
    vector<Candidate> candidates = buildCandidates(values, *match);
    Candidate best;
    if (!bestCandidate(candidates, best)) {
        return "ERR STATE";
    }
    return "PREDICT " + match->mid + " " + to_string(values.pHome) + " " +
           to_string(values.pDraw) + " " + to_string(values.pAway) + " " + best.out + " " +
           to_string(best.odds) + " " + to_string(best.ev);
}

bool execute(State &state, History &history, const vector<string> &tokens, string &message) {
    string command = upperCommand(tokens[0]);
    if (command == "INIT") {
        State snapshot = state;
        if (applyInit(state, tokens, message)) {
            pushHistory(history, command, snapshot);
            return true;
        }
        return false;
    }
    if (command == "MATCH") {
        State snapshot = state;
        if (applyMatch(state, tokens, message)) {
            pushHistory(history, command, snapshot);
            return true;
        }
        return false;
    }
    if (command == "BET") {
        State snapshot = state;
        if (applyBet(state, tokens, message)) {
            pushHistory(history, command, snapshot);
            return true;
        }
        return false;
    }
    if (command == "SETTLE") {
        State snapshot = state;
        if (applySettle(state, tokens, message)) {
            pushHistory(history, command, snapshot);
            return true;
        }
        return false;
    }
    return false;
}

int main(void) {
    State state = newState();
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        string command = upperCommand(tokens[0]);
        if (command == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (command == "INIT" || command == "MATCH" || command == "BET" || command == "SETTLE") {
            string message;
            execute(state, history, tokens, message);
            cout << message << "\n";
            continue;
        }
        if (command == "UNDO") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            string label;
            State snapshot;
            if (!popHistory(history, label, snapshot)) {
                cout << "ERR NO_UNDO\n";
                continue;
            }
            state = snapshot;
            string tail = state.initialized ? to_string(state.bankroll) : "UNINIT";
            cout << "OK UNDO " << label << " " << tail << "\n";
            continue;
        }
        if (command == "PREDICT") {
            cout << handlePredict(state, tokens) << "\n";
            continue;
        }
        if (command == "STATS") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
            } else if (!state.initialized) {
                cout << "ERR STATE\n";
            } else {
                cout << summarize(state) << "\n";
            }
            continue;
        }
        cout << "ERR UNKNOWN\n";
    }
    return 0;
}
