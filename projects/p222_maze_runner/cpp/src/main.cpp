#include "app.hpp"

#include <iostream>

static std::string handle(Game &game, History &history, const std::string &line) {
    Tokens tokens = splitLine(line);
    if (tokens.empty()) {
        return "";
    }
    std::string verb = tokens[0];
    Tokens args(tokens.begin() + 1, tokens.end());
    if (verb == "QUIT") {
        return "QUIT";
    }
    if (verb == "INIT") {
        return cmdInit(game, history, args);
    }
    if (!game.inited) {
        return "ERR STATE";
    }
    if (verb == "SET") {
        return cmdSet(game, args);
    }
    if (verb == "MOVE") {
        return cmdMove(game, history, args);
    }
    if (verb == "NEXT") {
        return cmdNext(game, history, args);
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        std::string out;
        if (!history.undo(game, out)) {
            return "ERR STATE";
        }
        return out;
    }
    if (verb == "STATE") {
        return cmdState(game, args);
    }
    if (verb == "PATH") {
        return cmdPath(game, args);
    }
    if (verb == "NEAREST") {
        return cmdNearest(game, args);
    }
    if (verb == "STATS") {
        return cmdStats(game, args);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    Game game;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string result = handle(game, history, line);
        if (result == "QUIT") {
            return 0;
        }
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
