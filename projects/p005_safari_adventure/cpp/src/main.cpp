#include "app.hpp"

#include <iostream>

std::string dispatch(Engine &engine, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "INIT") {
        return cmd_init(engine, tokens);
    }
    if (command == "ADD") {
        return cmd_add(engine, tokens);
    }
    if (command == "TRACK") {
        return cmd_track(engine, tokens);
    }
    if (command == "PHOTO") {
        return cmd_photo(engine, tokens);
    }
    if (command == "REMOVE") {
        return cmd_remove(engine, tokens);
    }
    if (command == "UNDO") {
        return cmd_undo(engine, tokens);
    }
    if (command == "QUERY") {
        return cmd_query(engine, tokens);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    Engine engine = new_engine();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::string result = dispatch(engine, tokens);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
