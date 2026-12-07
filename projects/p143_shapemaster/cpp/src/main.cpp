#include "app.hpp"

#include <iostream>

namespace {

const char *COMMAND_NAMES[] = {"ADD", "DEL", "MOVE", "STYLE", "GROUP",
                               "ALIGN", "LIST", "RANK", "STATS", "UNDO"};

std::string classify(const std::string &cmd) {
    size_t idx = 0;
    while (idx < sizeof(COMMAND_NAMES) / sizeof(COMMAND_NAMES[0])) {
        if (cmd == COMMAND_NAMES[idx]) {
            return cmd;
        }
        idx += 1;
    }
    return "";
}

std::string dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string cmd = classify(tokens[0]);
    if (cmd.empty()) {
        return "ERR CMD";
    }
    std::vector<std::string> rest(tokens.begin() + 1, tokens.end());
    if (cmd == "ADD") {
        return opAdd(state, rest);
    }
    if (cmd == "DEL") {
        return opDel(state, rest);
    }
    if (cmd == "MOVE") {
        return opMove(state, rest);
    }
    if (cmd == "STYLE") {
        return opStyle(state, rest);
    }
    if (cmd == "GROUP") {
        return opGroup(state, rest);
    }
    if (cmd == "ALIGN") {
        return opAlign(state, rest);
    }
    if (cmd == "LIST") {
        return cmdList(state, rest);
    }
    if (cmd == "RANK") {
        return cmdRank(state, rest);
    }
    if (cmd == "STATS") {
        return cmdStats(state, rest);
    }
    if (!rest.empty()) {
        return "ERR SYNTAX";
    }
    long long remaining = historyUndo(state);
    if (remaining < 0) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO " + std::to_string(remaining);
}

}  // namespace

int main(void) {
    std::ios::sync_with_stdio(false);
    State state = initState();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::string result = dispatch(state, tokens);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
