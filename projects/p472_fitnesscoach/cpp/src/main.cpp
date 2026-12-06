#include "app.hpp"

#include <iostream>
#include <string>

static std::vector<std::string> dispatch(AppState &state, const std::vector<std::string> &tokens) {
    const std::string &name = tokens[0];
    if (name == "EX") {
        return cmdEx(state, tokens);
    }
    if (name == "USR") {
        return cmdUsr(state, tokens);
    }
    if (name == "PLAN") {
        return cmdPlan(state, tokens);
    }
    if (name == "LOG") {
        return cmdLog(state, tokens);
    }
    if (name == "DEL") {
        return cmdDel(state, tokens);
    }
    if (name == "UNDO") {
        return cmdUndo(state, tokens);
    }
    if (name == "FIND") {
        return cmdFind(state, tokens);
    }
    if (name == "STAT") {
        return cmdStat(state, tokens);
    }
    return {"ERR CMD"};
}

int main(void) {
    AppState state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> output = dispatch(state, tokens);
        for (std::size_t i = 0; i < output.size(); ++i) {
            std::cout << output[i] << "\n";
        }
    }
    return 0;
}
