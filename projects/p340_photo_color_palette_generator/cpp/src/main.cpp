#include "app.hpp"

#include <iostream>

static std::vector<std::string> dispatch(Store &state, const std::string &verb,
                                         const std::vector<std::string> &args) {
    if (verb == "IMG") {
        return cmdImg(state, args);
    }
    if (verb == "SET") {
        return cmdSet(state, args);
    }
    if (verb == "SHADE") {
        return cmdShade(state, args);
    }
    if (verb == "UNDO") {
        return cmdUndo(state, args);
    }
    if (verb == "PALETTE") {
        return cmdPalette(state, args, false);
    }
    if (verb == "COMP") {
        return cmdPalette(state, args, true);
    }
    if (verb == "STATS") {
        return cmdStats(state, args);
    }
    std::vector<std::string> unknown;
    unknown.push_back("ERR SYNTAX");
    return unknown;
}

int main(void) {
    Store state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string verb = toUpperText(tokens[0]);
        if (verb == "QUIT" || verb == "EOF") {
            break;
        }
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        std::vector<std::string> lines = dispatch(state, verb, args);
        for (size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
