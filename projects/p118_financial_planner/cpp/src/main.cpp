#include "app.hpp"
using namespace std;

namespace planner {
string dispatch(State &state, History &history, const vector<string> &tokens) {
    const string &command = tokens[0];
    vector<string> args;
    for (size_t i = 1; i < tokens.size(); i++) {
        args.push_back(tokens[i]);
    }
    if (command == "ADD") {
        return addTxn(state, history, args);
    }
    if (command == "UPDATE") {
        return updateTxn(state, history, args);
    }
    if (command == "DEL") {
        return deleteTxn(state, history, args);
    }
    if (command == "BUDGET") {
        return setBudget(state, history, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        if (!history.undo(state)) {
            return "ERR NO_UNDO";
        }
        return "OK UNDO " + to_string(history.depth());
    }
    if (command == "QUERY") {
        return queryTxns(state, args);
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        return buildReport(state);
    }
    return "ERR CMD";
}
}

int main(void) {
    using namespace planner;
    State state;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        cout << dispatch(state, history, tokens) << "\n";
    }
    return 0;
}
