#include "app.hpp"

using namespace std;

vector<string> dispatch(const vector<string> &tokens, Store &store, History &history) {
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return {mutationAdd(store, history, args)};
    }
    if (command == "SCAN") {
        return {mutationScan(store, history, args)};
    }
    if (command == "VERIFY") {
        return {mutationVerify(store, history, args)};
    }
    if (command == "UPDATE") {
        return {mutationUpdate(store, history, args)};
    }
    if (command == "DELETE") {
        return {mutationDelete(store, history, args)};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        return {undoCommand(history, store)};
    }
    if (command == "REPORT") {
        if (tokens.size() < 2) {
            return {"ERR ARG"};
        }
        string mode = tokens[1];
        vector<string> reportArgs(tokens.begin() + 2, tokens.end());
        if (mode == "STATS") {
            return reportStats(store, reportArgs);
        }
        if (mode == "TOP") {
            return reportTop(store, reportArgs);
        }
        if (mode == "RANGE") {
            return reportRange(store, reportArgs);
        }
        if (mode == "ALERTS") {
            return reportAlerts(store, reportArgs);
        }
        return {"ERR ARG"};
    }
    return {"ERR CMD"};
}

void runEngine(istream &input, ostream &output) {
    Store store = createStore();
    History history;
    string line;
    while (getline(input, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "EOF" || tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                return;
            }
            output << "ERR ARG\n";
            continue;
        }
        vector<string> result = dispatch(tokens, store, history);
        for (const string &value : result) {
            output << value << "\n";
        }
    }
}

int main() {
    runEngine(cin, cout);
    return 0;
}
