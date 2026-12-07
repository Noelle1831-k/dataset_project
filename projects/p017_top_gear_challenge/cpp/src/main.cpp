#include "app.hpp"
#include <iostream>

int main() {
    State state = fresh_state();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parse_line(line);
        if (tokens.empty()) {
            continue;
        }
        const std::string &command = tokens[0];
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        if (command == "QUIT") {
            if (!args.empty()) {
                std::cout << "ERR BAD_ARGS\n";
                continue;
            }
            break;
        }
        std::string result;
        if (command == "INIT") {
            result = cmd_init(state, args);
        } else if (command != "ADD" && command != "TUNE" && command != "RETIRE" &&
                   command != "DRIVE" && command != "UNDO" && command != "STATUS" &&
                   command != "RANK" && command != "STATS") {
            result = "ERR UNKNOWN";
        } else if (!state.initialized) {
            result = "ERR NO_INIT";
        } else if (command == "ADD") {
            result = cmd_add(state, args);
        } else if (command == "TUNE") {
            result = cmd_tune(state, args);
        } else if (command == "RETIRE") {
            result = cmd_retire(state, args);
        } else if (command == "DRIVE") {
            result = cmd_drive(state, args);
        } else if (command == "STATUS") {
            result = cmd_status(state, args);
        } else if (command == "RANK") {
            result = cmd_rank(state, args);
        } else if (command == "STATS") {
            result = cmd_stats(state, args);
        } else {
            std::string label;
            if (undo(state, label)) {
                result = "OK UNDO " + label;
            } else {
                result = "ERR EMPTY_HISTORY";
            }
        }
        std::cout << result << "\n";
    }
    return 0;
}
