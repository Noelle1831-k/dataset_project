#include "app.hpp"
#include <iostream>

void dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string command;
    if (!command_of(tokens[0], command)) {
        std::cout << "ERR CMD\n";
        return;
    }
    if (command == "INIT") {
        if (!arity(tokens, 2)) {
            std::cout << "ERR SYNTAX\n";
            return;
        }
        long long capital = 0;
        if (!parse_int(tokens[1], 0, 1000000000, capital)) {
            std::cout << "ERR ARG\n";
            return;
        }
        history_reset();
        state = make_state(capital);
        std::cout << "OK INIT " << capital << "\n";
        return;
    }
    if (!state.initialized) {
        std::cout << "ERR NOINIT\n";
        return;
    }
    if (command == "BUILD") {
        cmd_build(state, tokens);
    } else if (command == "GUEST") {
        cmd_guest(state, tokens);
    } else if (command == "STEP") {
        cmd_step(state, tokens);
    } else if (command == "UNDO") {
        cmd_undo(state, tokens);
    } else if (command == "REPORT") {
        cmd_report(state, tokens);
    } else if (command == "RANK") {
        cmd_rank(state, tokens);
    }
}

int main() {
    State state = make_state(0);
    state.initialized = false;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        try {
            dispatch(state, tokens);
        } catch (const std::exception &) {
            std::cout << "ERR ARG\n";
        }
    }
    return 0;
}
