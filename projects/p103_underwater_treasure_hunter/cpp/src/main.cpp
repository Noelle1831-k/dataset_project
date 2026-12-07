#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {
bool isKnown(const std::string &command) {
    return command == "INIT" || command == "DIVE" || command == "SCAN" ||
           command == "COLLECT" || command == "UNDO" || command == "QUERY" ||
           command == "RANK" || command == "STATS" || command == "QUIT";
}

bool execute(State &state, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            std::cout << "ERR ARG\n";
            return true;
        }
        return false;
    }
    if (command == "INIT") {
        if (tokens.size() != 3) {
            std::cout << "ERR ARG\n";
            return true;
        }
        int oxygen = 0;
        int capacity = 0;
        if (!parsePositive(tokens[1], 1000000, oxygen) ||
            !parsePositive(tokens[2], 1000000, capacity)) {
            std::cout << "ERR ARG\n";
            return true;
        }
        state = initCommand(oxygen, capacity);
        return true;
    }
    if (!isKnown(command)) {
        std::cout << "ERR CMD\n";
        return true;
    }
    if (!state.initialized) {
        std::cout << "ERR NO_INIT\n";
        return true;
    }
    if (command == "DIVE") {
        if (tokens.size() != 2) {
            std::cout << "ERR ARG\n";
        } else {
            diveCommand(state, tokens[1]);
        }
    } else if (command == "SCAN") {
        if (tokens.size() != 1) {
            std::cout << "ERR ARG\n";
        } else {
            scanCommand(state);
        }
    } else if (command == "COLLECT") {
        if (tokens.size() != 2) {
            std::cout << "ERR ARG\n";
        } else {
            collectCommand(state, tokens[1]);
        }
    } else if (command == "UNDO") {
        if (tokens.size() != 1) {
            std::cout << "ERR ARG\n";
        } else {
            undoCommand(state);
        }
    } else if (command == "QUERY") {
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        queryCommand(state, args);
    } else if (command == "RANK") {
        int limit = 3;
        if (tokens.size() > 2 || !parseCount(tokens, 1, 3, 100, limit)) {
            std::cout << "ERR ARG\n";
        } else {
            rankCommand(state, limit);
        }
    } else if (command == "STATS") {
        if (tokens.size() != 1) {
            std::cout << "ERR ARG\n";
        } else {
            statsCommand(state);
        }
    }
    return true;
}
}

int main(void) {
    State state{};
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (!execute(state, tokens)) {
            break;
        }
    }
    return 0;
}
