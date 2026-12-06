#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> dispatch(State &state, const string &command,
                               const vector<string> &args) {
    if (command == "ROAD") {
        return commandRoad(state, args);
    }
    if (command == "FLOW") {
        return commandFlow(state, args);
    }
    if (command == "ACCIDENT") {
        return commandAccident(state, args);
    }
    if (command == "QUALITY") {
        return commandQuality(state, args);
    }
    if (command == "DEL") {
        return commandDel(state, args);
    }
    if (command == "ROUTE") {
        return commandRoute(state, args);
    }
    if (command == "TOP") {
        return commandTop(state, args);
    }
    if (command == "LIST") {
        return commandList(state, args);
    }
    if (command == "STATS") {
        return commandStats(state, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return vector<string>{"ERR ARGS"};
        }
        return vector<string>{undoLast(state)};
    }
    return vector<string>{"ERR CMD"};
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    State state = initState();
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> args;
        if (!parseCommand(line, command, args)) {
            continue;
        }
        if (command == "QUIT") {
            break;
        }
        vector<string> output;
        try {
            output = dispatch(state, command, args);
        } catch (...) {
            output = vector<string>{"ERR CMD"};
        }
        for (const string &row : output) {
            cout << row << '\n';
        }
    }
    return 0;
}
