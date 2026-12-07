#include "app.hpp"
#include <iostream>

std::string dispatch(Store &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    const std::string &cmd = tokens[0];
    if (cmd == "DS") {
        return cmdDs(state, args);
    }
    if (cmd == "COL") {
        return cmdCol(state, args);
    }
    if (cmd == "ROW") {
        return cmdRow(state, args);
    }
    if (cmd == "SET") {
        return cmdSet(state, args);
    }
    if (cmd == "DELROW") {
        return cmdDelrow(state, args);
    }
    if (cmd == "CONV") {
        return cmdConv(state, args);
    }
    if (cmd == "SORT") {
        return cmdSort(state, args);
    }
    if (cmd == "TOP") {
        return cmdTop(state, args);
    }
    if (cmd == "STAT") {
        return cmdStat(state, args);
    }
    if (cmd == "UNDO") {
        return cmdUndo(state, args);
    }
    return "ERR SYNTAX";
}

int main() {
    Store state = makeStore();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::cout << dispatch(state, tokens) << "\n";
    }
    return 0;
}
