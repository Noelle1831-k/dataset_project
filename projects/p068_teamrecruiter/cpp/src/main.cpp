#include "app.hpp"

using namespace std;

vector<string> dispatch(State &state, const vector<string> &parts) {
    string command = upperCommand(parts[0]);
    if (command == "INIT") {
        return handleInit(state, parts);
    }
    if (command == "ADD") {
        return handleAdd(state, parts);
    }
    if (command == "SIGN") {
        return handleSign(state, parts);
    }
    if (command == "RELEASE") {
        return handleRelease(state, parts);
    }
    if (command == "TRAIN") {
        return handleTrain(state, parts);
    }
    if (command == "UNDO") {
        return handleUndo(state, parts);
    }
    if (command == "QUERY") {
        return handleQuery(state, parts);
    }
    if (command == "RANK") {
        return handleRank(state, parts);
    }
    if (command == "STATS") {
        return handleStats(state, parts);
    }
    return failure("UNKNOWN_CMD");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    State state;
    string line;
    while (getline(cin, line)) {
        vector<string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        string command = upperCommand(parts[0]);
        if (command == "QUIT" || command == "EOF") {
            break;
        }
        vector<string> result = dispatch(state, parts);
        for (const string &output : result) {
            cout << output << '\n';
        }
    }
    return 0;
}
