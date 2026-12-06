#include "app.hpp"

#include <cstddef>
#include <iostream>

namespace {
std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens) {
    std::string command = upperCase(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    std::vector<std::string> lines;
    if (command == "ADD") {
        lines.push_back(cmdAdd(store, args));
        return lines;
    }
    if (command == "UPDATE") {
        lines.push_back(cmdUpdate(store, args));
        return lines;
    }
    if (command == "DEL") {
        lines.push_back(cmdDel(store, args));
        return lines;
    }
    if (command == "BUDGET") {
        lines.push_back(cmdBudget(store, args));
        return lines;
    }
    if (command == "LIST") {
        return cmdList(store, args);
    }
    if (command == "RANK") {
        return cmdRank(store, args);
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            lines.push_back("ERR ARG_COUNT");
            return lines;
        }
        return cmdReport(store);
    }
    if (command == "UNDO") {
        lines.push_back(cmdUndo(store, args));
        return lines;
    }
    lines.push_back("ERR UNKNOWN " + command);
    return lines;
}
}  // namespace

int main() {
    Store store;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (upperCase(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> outputs = dispatch(store, tokens);
        for (std::size_t i = 0; i < outputs.size(); i += 1) {
            std::cout << outputs[i] << "\n";
        }
    }
    return 0;
}
