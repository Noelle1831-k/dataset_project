#include "app.hpp"

#include <iostream>

namespace tp {

std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens) {
    std::vector<std::string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    if (tokens[0] == "ADD") {
        return cmdAdd(store, args);
    }
    if (tokens[0] == "UPD") {
        return cmdUpdate(store, args);
    }
    if (tokens[0] == "DEL") {
        return cmdDelete(store, args);
    }
    if (tokens[0] == "UNDO") {
        return cmdUndo(store, args);
    }
    if (tokens[0] == "LIST") {
        return cmdList(store, args);
    }
    if (tokens[0] == "PLAN") {
        return cmdPlan(store, args);
    }
    if (tokens[0] == "RANK") {
        return cmdRank(store, args);
    }
    if (tokens[0] == "STATS") {
        return cmdStats(store, args);
    }
    std::vector<std::string> out;
    out.push_back("ERR CMD");
    return out;
}

}  // namespace tp

int main() {
    std::ios::sync_with_stdio(false);
    tp::Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tp::splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = tp::dispatch(store, tokens);
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
