#include "app.hpp"

#include <iostream>

std::string dispatch(GameState &state, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "INIT") {
        return initGame(state, args);
    }
    if (command == "RECRUIT") {
        return recruit(state, args);
    }
    if (command == "MOVE") {
        return moveUnit(state, args);
    }
    if (command == "ENGAGE") {
        return engage(state, args);
    }
    if (command == "UNDO") {
        if (args.size() > 1) {
            return fail("E_ARGS");
        }
        long long count = 1;
        if (args.size() == 1 && !parseInteger(args[0], 1, 100, count)) {
            return fail("E_ARGS");
        }
        return undo(state, static_cast<int>(count));
    }
    if (command == "QUERY") {
        return runQuery(state, args);
    }
    if (command == "STATS") {
        return runStats(state, args);
    }
    if (command == "TOP") {
        return runTop(state, args);
    }
    return fail("E_CMD");
}

int main(void) {
    GameState state = newState();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() != 1) {
                std::cout << fail("E_ARGS") << "\n";
                continue;
            }
            break;
        }
        std::string result;
        try {
            result = dispatch(state, tokens);
        } catch (...) {
            result = fail("E_ARGS");
        }
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
