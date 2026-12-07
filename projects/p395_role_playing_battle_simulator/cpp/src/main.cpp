#include "app.hpp"

#include <iostream>

using namespace std;

static string dispatch(Battle &battle, History &history,
                       const vector<string> &tokens) {
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return addCharacter(battle, history, args);
    }
    if (command == "UPDATE") {
        return updateCharacter(battle, history, args);
    }
    if (command == "DELETE") {
        return deleteCharacter(battle, history, args);
    }
    if (command == "STEP") {
        return stepBattle(battle, history, args);
    }
    if (command == "QUERY") {
        return runQuery(battle, args);
    }
    if (command == "RANK") {
        return runRank(battle, args);
    }
    if (command == "STATS") {
        return runStats(battle, args);
    }
    if (command == "UNDO") {
        return undoCommand(battle, history, args);
    }
    throw ParseError("ERR_CMD");
}

int main(void) {
    Battle battle;
    battle.turn = 0;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR ARG_COUNT\n";
            continue;
        }
        try {
            string output = dispatch(battle, history, tokens);
            if (!output.empty()) {
                cout << output << "\n";
            }
        } catch (const ParseError &error) {
            cout << error.code << "\n";
        }
    }
    return 0;
}
