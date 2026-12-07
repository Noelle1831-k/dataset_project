#include "app.hpp"
#include <iostream>
#include <string>

namespace {
std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "INIT") {
        if (args.size() != 1) {
            return {"ERR SYNTAX"};
        }
        int cash = 0;
        if (!parseInteger(args[0], 0, 1000000000, cash)) {
            return {"ERR RANGE"};
        }
        clearHistory();
        state = newState(cash);
        return {"OK INIT " + std::to_string(cash)};
    }
    if (command == "HIRE") {
        return {hire(state, args)};
    }
    if (command == "OPEN") {
        return {openClass(state, args)};
    }
    if (command == "BOOK") {
        return {book(state, args)};
    }
    if (command == "RUN") {
        return {runClass(state, args)};
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR SYNTAX"};
        }
        std::string message;
        if (!undo(state, message)) {
            return {"ERR NO_HISTORY"};
        }
        return {message};
    }
    if (command == "QUERY") {
        return handleQuery(state, args);
    }
    return {"ERR UNKNOWN"};
}
}

int main() {
    State state = newState(0);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines;
        try {
            lines = dispatch(state, tokens);
        } catch (...) {
            lines = {"ERR INTERNAL"};
        }
        for (const std::string &output : lines) {
            std::cout << output << '\n';
        }
    }
    return 0;
}
