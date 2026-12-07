#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

bool isMutating(const std::string &command) {
    if (command == "DEPLOY" || command == "FIRE") {
        return true;
    }
    return command == "ADVANCE";
}

bool dispatch(Game &game, UndoStack &stack, const std::string &line,
              std::string &output) {
    output.clear();
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return true;
    }
    std::string command = commandName(tokens);
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            output = "ERR ARG";
            return true;
        }
        return false;
    }
    if (command == "INIT") {
        output = initialize(game, tokens);
        if (output.rfind("OK ", 0) == 0) {
            stack.clear();
        }
        return true;
    }
    if (!game.initialized) {
        output = "ERR NOINIT";
        return true;
    }
    if (isMutating(command)) {
        Snapshot before = stack.capture(game);
        if (command == "DEPLOY") {
            output = deploy(game, tokens);
        } else if (command == "FIRE") {
            output = fire(game, tokens);
        } else {
            output = advance(game, tokens);
        }
        if (output.rfind("OK ", 0) == 0) {
            stack.push(before);
        }
        return true;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            output = "ERR ARG";
        } else {
            output = undo(game, stack);
        }
        return true;
    }
    if (command == "QUERY") {
        output = query(game, tokens);
        return true;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            output = "ERR ARG";
        } else {
            output = buildStats(game);
        }
        return true;
    }
    output = "ERR CMD";
    return true;
}

}  // namespace

int main() {
    Game game;
    UndoStack stack(32);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string output;
        bool keepGoing = dispatch(game, stack, line, output);
        if (!keepGoing) {
            break;
        }
        if (!output.empty()) {
            std::cout << output << "\n";
        }
    }
    return 0;
}
