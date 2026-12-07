#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool handleUndo(Game &game, const vector<string> &args) {
    if (args.size() > 1) {
        cout << "ERR SYNTAX\n";
        return true;
    }
    int steps = 1;
    if (args.size() == 1 && !parseInteger(args[0], 1, 100, steps)) {
        cout << "ERR ARG\n";
        return true;
    }
    if (historyCanUndo(game, steps)) {
        historyUndo(game, steps);
        cout << "OK UNDO " << steps << "\n";
    } else {
        cout << "ERR NO_HISTORY\n";
    }
    return true;
}

bool dispatch(Game &game, const vector<string> &tokens) {
    if (tokens.empty()) {
        return true;
    }
    string command = commandName(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        cout << addPet(game, args) << "\n";
    } else if (command == "TRAIN") {
        cout << trainPet(game, args) << "\n";
    } else if (command == "CONTEST") {
        cout << runContest(game, args) << "\n";
    } else if (command == "TOURNAMENT") {
        cout << runTournament(game, args) << "\n";
    } else if (command == "QUERY") {
        vector<string> lines = runQuery(game, args);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    } else if (command == "STATS") {
        vector<string> lines = runStats(game, args);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    } else if (command == "UNDO") {
        return handleUndo(game, args);
    } else if (command == "QUIT") {
        return false;
    } else {
        cout << "ERR SYNTAX\n";
    }
    return true;
}

int main(void) {
    Game game;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (!dispatch(game, tokens)) {
            break;
        }
    }
    return 0;
}
