#include "app.hpp"

#include <iostream>
#include <sstream>

using namespace std;

string doInit(Game &game, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    int capacity = 0;
    string mode;
    if (!bounded(args[0], 1, 64, capacity) || !parseMode(args[1], mode)) {
        return "ERR DOMAIN";
    }
    game.reset(capacity, mode);
    history.clear();
    return "OK INIT " + to_string(capacity) + " " + mode;
}

string doRank(Game &game, const vector<string> &args) {
    if (!game.active) {
        return "ERR NO_INIT";
    }
    if (args.size() != 1 && args.size() != 2) {
        return "ERR ARGS";
    }
    int limit = 0;
    if (!bounded(args[0], 1, 64, limit)) {
        return "ERR DOMAIN";
    }
    string role;
    if (args.size() == 2 && !parseRole(args[1], role)) {
        return "ERR DOMAIN";
    }
    return renderRank(game, limit, role);
}

string dispatch(Game &game, History &history, const vector<string> &parts) {
    string command = parts[0];
    vector<string> args;
    for (size_t index = 1; index < parts.size(); index += 1) {
        args.push_back(parts[index]);
    }
    if (command == "INIT") {
        return doInit(game, history, args);
    }
    if (command == "ADD") {
        return addCommand(game, history, args);
    }
    if (command == "TRAIN") {
        return trainCommand(game, history, args);
    }
    if (command == "SHOOT") {
        return shootCommand(game, history, args);
    }
    if (command == "UNDO") {
        if (!game.active) {
            return "ERR NO_INIT";
        }
        if (!args.empty()) {
            return "ERR ARGS";
        }
        string label = history.undo(game);
        return label.empty() ? "ERR UNDO_EMPTY" : "OK UNDO " + label;
    }
    if (command == "RANK") {
        return doRank(game, args);
    }
    if (command == "STATS") {
        if (!game.active) {
            return "ERR NO_INIT";
        }
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return statsLine(game);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    Game game;
    History history;
    string line;
    while (getline(cin, line)) {
        istringstream stream(line);
        vector<string> parts;
        string token;
        while (stream >> token) {
            parts.push_back(token);
        }
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        cout << dispatch(game, history, parts) << "\n";
    }
    return 0;
}
