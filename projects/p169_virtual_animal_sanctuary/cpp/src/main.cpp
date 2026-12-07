#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {
std::string upper_command(const std::string &token) {
    std::string command = token;
    for (std::size_t i = 0; i < command.size(); i += 1) {
        char ch = command[i];
        if (ch >= 'a' && ch <= 'z') {
            command[i] = static_cast<char>(ch - 32);
        }
    }
    return command;
}
}

std::string dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string command = upper_command(tokens[0]);
    if (command == "RESCUE") {
        return rescue(state, tokens);
    }
    if (command == "CARE") {
        return care(state, tokens);
    }
    if (command == "MOVE") {
        return move(state, tokens);
    }
    if (command == "RELEASE") {
        return release(state, tokens);
    }
    if (command == "UNDO") {
        return undo(state);
    }
    if (command == "LIST") {
        return list_animals(state, tokens);
    }
    if (command == "TOP") {
        return top(state, tokens);
    }
    if (command == "STATS") {
        return stats(state, tokens);
    }
    return "ERR UNKNOWN";
}

int main() {
    State state = new_state();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = upper_command(tokens[0]);
        if (command == "QUIT") {
            std::cout << "BYE " << state.steps << "\n";
            return 0;
        }
        if (command == "INIT") {
            if (tokens.size() != 3) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            int capacity = 0;
            int food = 0;
            if (!parse_range(tokens[1], 1, 50, capacity) ||
                !parse_range(tokens[2], 0, 500, food)) {
                std::cout << "ERR RANGE\n";
                continue;
            }
            state = init_state(capacity, food);
            std::cout << "OK INIT " << capacity << " " << food << "\n";
            continue;
        }
        if (!state.initialized) {
            std::cout << "ERR NOT_INIT\n";
            continue;
        }
        std::cout << dispatch(state, tokens) << "\n";
    }
    return 0;
}
