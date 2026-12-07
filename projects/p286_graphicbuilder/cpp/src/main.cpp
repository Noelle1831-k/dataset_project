#include "app.hpp"
#include <iostream>

std::vector<std::string> execute_line(State &state, const std::string &line) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    std::string command = uppercase(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return {add_shape(state, args)};
    }
    if (command == "SET") {
        return {update_shape(state, args)};
    }
    if (command == "DEL") {
        return {delete_shape(state, args)};
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR SYNTAX"};
        }
        return {undo_state(state)};
    }
    if (command == "LIST") {
        return list_command(state, args);
    }
    if (command == "TOP") {
        return top_command(state, args);
    }
    if (command == "STATS") {
        return {stats_command(state, args)};
    }
    return {"ERR UNKNOWN"};
}

void run(std::istream &input) {
    State state;
    init_state(state);
    std::string line;
    while (std::getline(input, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (uppercase(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> output = execute_line(state, line);
        for (const std::string &row : output) {
            std::cout << row << "\n";
        }
    }
}

int main() {
    run(std::cin);
    return 0;
}
