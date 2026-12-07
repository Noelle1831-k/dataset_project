#include "app.hpp"
#include <iostream>

static std::string trimLine(const std::string &line) {
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = line.find_last_not_of(" \t\r\n");
    return line.substr(start, end - start + 1);
}

static std::string dispatch(State &state, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "CREATE") {
        return cmdCreate(state, tokens);
    }
    if (command == "ADD") {
        return cmdAdd(state, tokens);
    }
    if (command == "FILTER") {
        return cmdFilter(state, tokens);
    }
    if (command == "REMOVE") {
        return cmdRemove(state, tokens);
    }
    if (command == "EXPORT") {
        return cmdExport(state, tokens);
    }
    if (command == "QUERY") {
        return runQuery(state, tokens);
    }
    if (command == "UNDO") {
        return undoCommand(state, tokens);
    }
    return "ERR SYNTAX";
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    State state = newState();
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens = splitLine(line);
        if (tokens[0] == "QUIT") {
            if (tokens.size() != 1) {
                std::cout << "ERR SYNTAX\n";
                continue;
            }
            std::cout << "BYE\n";
            break;
        }
        std::cout << dispatch(state, tokens) << "\n";
    }
    return 0;
}
