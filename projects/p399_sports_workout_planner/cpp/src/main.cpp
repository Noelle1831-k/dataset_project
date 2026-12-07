#include "app.hpp"
#include <iostream>

using namespace std;

vector<string> dispatch(State &state, const vector<string> &tokens) {
    string command = tokens[0];
    if (command == "INIT") {
        return vector<string>{initPlanner(state, tokens)};
    }
    if (command == "ADD") {
        return vector<string>{addExercise(state, tokens)};
    }
    if (command == "UPDATE") {
        return vector<string>{updateExercise(state, tokens)};
    }
    if (command == "REMOVE") {
        return vector<string>{removeExercise(state, tokens)};
    }
    if (command == "LOG") {
        return vector<string>{logSession(state, tokens)};
    }
    if (command == "UNDO") {
        if (!state.ready) {
            return vector<string>{"ERR NO_INIT"};
        }
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        string kind;
        string exId;
        if (!undoAction(state, kind, exId)) {
            return vector<string>{"ERR NO_UNDO"};
        }
        return vector<string>{"OK UNDO " + kind + " " + exId};
    }
    if (command == "QUERY") {
        return executeQuery(state, tokens);
    }
    return vector<string>{"ERR UNKNOWN"};
}

int main(void) {
    State state = blankState();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                return 0;
            }
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> output = dispatch(state, tokens);
        for (size_t index = 0; index < output.size(); index += 1) {
            cout << output[index] << "\n";
        }
    }
    return 0;
}
