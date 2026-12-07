#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> dispatch(State &state, History &hist,
                              const vector<string> &tokens) {
    string command = tokens[0];
    for (size_t i = 0; i < command.size(); i += 1) {
        command[i] = (char)toupper((unsigned char)command[i]);
    }
    if (command == "INIT") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        state.reset();
        hist.stack.clear();
        return vector<string>{"OK INIT"};
    }
    if (command == "MEMBER") {
        return cmdMember(state, hist, tokens);
    }
    if (command == "QUEST") {
        return cmdQuest(state, hist, tokens);
    }
    if (command == "ASSIGN") {
        return cmdAssign(state, hist, tokens);
    }
    if (command == "TICK") {
        return cmdTick(state, hist, tokens);
    }
    if (command == "EVAL") {
        return cmdEval(state, hist, tokens);
    }
    if (command == "LIST") {
        return cmdList(state, hist, tokens);
    }
    if (command == "RANK") {
        return cmdRank(state, hist, tokens);
    }
    if (command == "STATS") {
        return cmdStats(state, hist, tokens);
    }
    if (command == "UNDO") {
        return cmdUndo(state, hist, tokens);
    }
    return vector<string>{"ERR SYNTAX"};
}

int main(void) {
    State state;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        for (size_t i = 0; i < command.size(); i += 1) {
            command[i] = (char)toupper((unsigned char)command[i]);
        }
        if (command == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(state, hist, tokens);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}
