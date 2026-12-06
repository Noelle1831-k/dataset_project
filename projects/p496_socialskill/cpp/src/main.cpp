#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(State &st, std::vector<UndoEntry> &stack,
                                  const std::vector<std::string> &tokens) {
    std::string cmd = upper_cmd(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "USER") {
        return cmd_user(st, stack, args);
    }
    if (cmd == "EXERCISE") {
        return cmd_exercise(st, stack, args);
    }
    if (cmd == "LOG") {
        return cmd_log(st, stack, args);
    }
    if (cmd == "GOAL") {
        return cmd_goal(st, stack, args);
    }
    if (cmd == "QUERY") {
        return query_command(st, args);
    }
    if (cmd == "RANK") {
        return rank_command(st, args);
    }
    if (cmd == "UNDO") {
        int kind = undo_last(st, stack);
        if (kind == UNDO_NONE) {
            return std::vector<std::string>{"ERR EMPTY"};
        }
        std::string label = "USER";
        if (kind == UNDO_EXERCISE) {
            label = "EXERCISE";
        } else if (kind == UNDO_LOG) {
            label = "LOG";
        } else if (kind == UNDO_GOAL) {
            label = "GOAL";
        }
        return std::vector<std::string>{"UNDO " + label};
    }
    return std::vector<std::string>{"ERR CMD"};
}

int main() {
    std::ios::sync_with_stdio(false);
    State st;
    init_state(st);
    std::vector<UndoEntry> stack;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.size() == 0) {
            continue;
        }
        if (upper_cmd(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(st, stack, tokens);
        for (size_t i = 0; i < out.size(); i++) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
