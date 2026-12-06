#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(Store &state, const std::string &line) {
    std::vector<std::string> tokens = parser::splitLine(line);
    if (tokens.empty()) {
        return {};
    }
    std::string command = parser::upperAscii(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        return {};
    }
    if (command == "ADD") {
        return mutations::cmdAdd(state, args);
    }
    if (command == "TASK") {
        return mutations::cmdTask(state, args);
    }
    if (command == "SET") {
        return mutations::cmdSet(state, args);
    }
    if (command == "AUTO") {
        return mutations::cmdAuto(state, args);
    }
    if (command == "DONE") {
        return mutations::cmdDone(state, args);
    }
    if (command == "DELETE") {
        return mutations::cmdDelete(state, args);
    }
    if (command == "LIST") {
        return query::cmdList(state, args);
    }
    if (command == "TOP") {
        return ranking::cmdTop(state, args);
    }
    if (command == "STATS") {
        return analytics::cmdStats(state, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR SYNTAX"};
        }
        return history::undoLast(state);
    }
    return {"ERR UNKNOWN"};
}

int runStream() {
    Store state = store::makeStore();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = parser::upperAscii(tokens[0]);
        if (command == "QUIT") {
            break;
        }
        std::vector<std::string> responses = dispatch(state, line);
        for (std::size_t index = 0; index < responses.size(); index++) {
            std::cout << responses[index] << '\n';
        }
    }
    return 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    return runStream();
}
