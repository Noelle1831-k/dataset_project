#include "app.hpp"

#include <iostream>
#include <string>

using namespace std;

string actionLabel(const string &command, const vector<string> &args) {
    string label = command;
    for (size_t i = 0; i < args.size(); i += 1) {
        label += " " + args[i];
    }
    return label;
}

bool handleLine(World &state, History &history, const string &line) {
    ParsedCommand parsed = splitLine(line);
    string command = parsed.command;
    if (command.empty()) {
        return true;
    }
    if (command == "QUIT") {
        expectArgs(parsed.args, 0);
        return false;
    }
    if (command == "INIT") {
        string message = initArena(state, parsed.args);
        clearHistory(history);
        cout << message << "\n";
        return true;
    }
    if (command == "UNDO") {
        expectArgs(parsed.args, 0);
        requireReady(state);
        string action = "";
        if (!replayHistory(history, state, action)) {
            throw EngineError("EMPTY");
        }
        cout << "OK UNDO " << action << "\n";
        return true;
    }
    if (command == "DEPLOY" || command == "DROP" ||
        command == "MOVE" || command == "FIRE") {
        World snapshot = state;
        string message;
        if (command == "DEPLOY") {
            message = deploy(state, parsed.args);
        } else if (command == "DROP") {
            message = drop(state, parsed.args);
        } else if (command == "MOVE") {
            message = move(state, parsed.args);
        } else {
            message = fire(state, parsed.args);
        }
        recordHistory(history, snapshot, actionLabel(command, parsed.args));
        cout << message << "\n";
        return true;
    }
    if (command == "QUERY") {
        cout << queryTank(state, parsed.args) << "\n";
    } else if (command == "RANK") {
        cout << rankTanks(state, parsed.args) << "\n";
    } else if (command == "STATS") {
        cout << arenaStats(state, parsed.args) << "\n";
    } else {
        throw EngineError("SYNTAX");
    }
    return true;
}

int main() {
    World state = newWorld();
    History history;
    string line;
    while (getline(cin, line)) {
        try {
            if (!handleLine(state, history, line)) {
                break;
            }
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}
